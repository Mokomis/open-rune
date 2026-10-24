#include "Precomp.h"
#include "USkelModel.h"
#include "Package/ObjectStream.h"
#include "Math/coords.h"
#include "Packages/Engine/Actors/UActor.h"
#include "Engine.h"
#include "Packages/Engine/Resources/Textures/UTexture.h"
#include "Packages/Engine/Resources/Level/ULevel.h"
#include <algorithm>
#include <cmath>

// Format and Euler conversion reference: UE Viewer, UnMeshRune.cpp (MIT),
// copyright 2022 Konstantin Nosov. See Docs/RuneModel-THIRD-PARTY.txt.
// Checked against Rune Classic 1.11 native Serialize and DecodeFrame evidence.
namespace
{
int Count(ObjectStream* s, uint32_t minimumBytes = 1)
{
	int n = s->ReadIndex();
	if (n < 0 || (uint64_t)n * minimumBytes > s->RemainingBytes())
		Exception::Throw("Invalid Rune model array count");
	return n;
}
vec3 Vector(ObjectStream* s) { float x=s->ReadFloat(), y=s->ReadFloat(), z=s->ReadFloat(); return {x,y,z}; }
Rotator Rotation(ObjectStream* s) { int p=s->ReadInt32(), y=s->ReadInt32(), r=s->ReadInt32(); return {p,y,r}; }
BBox Box(ObjectStream* s) { BBox b; b.min=Vector(s); b.max=Vector(s); b.IsValid=s->ReadUInt8()!=0; return b; }
Array<uint8_t> Bytes(ObjectStream* s)
{
	Array<uint8_t> b; b.resize(Count(s)); s->ReadBytes(b.data(), (uint32_t)b.size()); return b;
}
mat4 RuneRotation(const Rotator& r)
{
	constexpr float unit = 3.14159265358979323846f / 65536.0f;
	float sz=std::sin(r.Yaw*unit), cz=std::cos(r.Yaw*unit);
	float sy=std::sin(-r.Pitch*unit), cy=std::cos(-r.Pitch*unit);
	float sx=std::sin(-r.Roll*unit), cx=std::cos(-r.Roll*unit);
	return mat4::transpose(mat4::quaternion(
		cx*sy*sz-sx*cy*cz, -cx*sy*cz-sx*cy*sz,
		sx*sy*cz-cx*cy*sz, cx*cy*cz+sx*sy*sz));
}
}

UMesh* GetRuneDisplayMesh(UActor* actor)
{
	// Rune's execPlayAnim/execLoopAnim resolve an AnimationProxy sequence
	// against its owner's skeleton, while keeping time on the proxy itself.
	if (engine->LaunchInfo.IsRune() && actor->IsA("AnimationProxy"))
	{
		auto* owner=actor->Owner();
		return owner ? UObject::TryCast<USkelModel>(owner->GetUObject("Skeletal")) : nullptr;
	}
	if (engine->LaunchInfo.IsRune() && actor->HasProperty("Skeletal"))
	{
		auto* skeletal=UObject::TryCast<USkelModel>(actor->GetUObject("Skeletal"));
		if (skeletal) return skeletal;
	}
	return actor->Mesh();
}

Array<mat4> USkelModel::ActorJointMatrices(UActor* actor) const
{
	NameString name=actor->AnimSequence().IsNone()?actor->RuneResetSequence:actor->AnimSequence();
	size_t sequence=0;
	for(size_t i=0;i<Sequences.size();i++) if(Sequences[i].Info.Name==name){sequence=i;break;}
	int frame=(int)(std::max(0.0f,actor->AnimFrame())*Sequences[sequence].Info.NumFrames)%Sequences[sequence].Info.NumFrames;
	return JointMatrices(DecodeFrame(sequence,frame,false,actor));
}

mat4 GetRuneActorToWorld(UActor* actor,int depth)
{
	if(depth>16) Exception::Throw("Rune attachment cycle or excessive nesting");
	if(engine->LaunchInfo.IsRune() && actor->bCarriedItem())
	{
		auto* parent=UObject::TryCast<UActor>(actor->GetUObject("AttachParent"));
		auto* model=parent?UObject::TryCast<USkelModel>(GetRuneDisplayMesh(parent)):nullptr;
		int joint=actor->GetByte("AttachParentJoint");
		if(model && joint<(int)model->Joints.size())
			return GetRuneActorToWorld(parent,depth+1)*model->meshToObject*model->ActorJointMatrices(parent)[joint]*mat4::scale(actor->DrawScale());
	}
	return mat4::translate(actor->Location()+actor->PrePivot())*Coords::Rotation(actor->Rotation()).ToMatrix()*mat4::scale(actor->DrawScale());
}

void UpdateRuneAttachments(UActor* actor)
{
	if(!engine->LaunchInfo.IsRune()) return;
	auto* model=UObject::TryCast<USkelModel>(GetRuneDisplayMesh(actor));
	if(!model || actor->IsA("AnimationProxy")) return;
	auto* children=static_cast<UObject**>(actor->GetProperty("JointChild"));
	bool hasChildren=false;
	for(size_t j=0;j<model->Joints.size() && j<50;j++) if(children[j]){hasChildren=true;break;}
	if(!hasChildren) return;
	auto bones=model->ActorJointMatrices(actor);
	mat4 world=GetRuneActorToWorld(actor)*model->meshToObject;
	for(size_t j=0;j<model->Joints.size() && j<50;j++)
	{
		auto* child=UObject::TryCast<UActor>(children[j]);
		if(!child || child->bDeleteMe() || child->GetUObject("AttachParent")!=actor) continue;
		vec3 position=(world*bones[j]*vec4(0,0,0,1)).xyz();
		// TickSkeleton uses FarMoveActor with collision placement checks disabled.
		child->XLevel()->Collision.RemoveFromCollision(child);
		child->Location()=position;
		child->XLevel()->Collision.AddToCollision(child);
	}
}

void USkelModel::Load(ObjectStream* s)
{
	UPrimitive::Load(s);
	int numMeshes=s->ReadInt32(), numJoints=s->ReadInt32(), numFrames=s->ReadInt32(), numSequences=s->ReadInt32();
	NumSkins=s->ReadInt32(); RootJoint=s->ReadInt32();
	if (numMeshes<0 || numJoints<=0 || numFrames<0 || numSequences<=0 || RootJoint<0 || RootJoint>=numJoints)
		Exception::Throw("Invalid Rune model header");
	Meshes.resize(Count(s, 10));
	for (auto& m : Meshes)
	{
		int nv=s->ReadInt32(), nt=s->ReadInt32();
		m.Triangles.resize(Count(s, 13));
		for (auto& t : m.Triangles)
		{
			for (auto& v:t.Index) v=s->ReadUInt16();
			for (auto& uv:t.UV) { uv.x=s->ReadUInt8(); uv.y=s->ReadUInt8(); }
			t.Group=s->ReadUInt8();
			if (t.Group>=16) Exception::Throw("Invalid Rune polygroup");
		}
		m.Vertices.resize(Count(s, 36));
		for (auto& v:m.Vertices)
		{
			v.Point[0]=Vector(s); v.Point[1]=Vector(s);
			v.Joint[0]=s->ReadInt32(); v.Joint[1]=s->ReadInt32(); v.Weight=s->ReadFloat();
			if (v.Joint[0]<0 || v.Joint[0]>=numJoints || !std::isfinite(v.Weight) || v.Weight<0 || v.Weight>1 ||
				(v.Weight!=1 && (v.Joint[1]<0 || v.Joint[1]>=numJoints)))
				Exception::Throw("Invalid Rune vertex influence");
		}
		if (nv!=(int)m.Vertices.size() || nt!=(int)m.Triangles.size()) Exception::Throw("Rune mesh count mismatch");
		for (const auto& t:m.Triangles) for (auto v:t.Index)
			if (v>=m.Vertices.size()) Exception::Throw("Rune triangle index out of range");
		m.DecimationCount=s->ReadInt32(); m.DecimationData=Bytes(s);
		for (int i=0;i<16;i++) { m.GroupFlags[i]=s->ReadInt32(); m.SkinNames[i]=s->ReadName(); }
	}
	Joints.resize(Count(s, 137));
	for (size_t i=0;i<Joints.size();i++)
	{
		auto& j=Joints[i]; j.Parent=s->ReadInt32();
		for (auto& child:j.Children) child=s->ReadInt32();
		j.Name=s->ReadName(); j.Group=s->ReadInt32(); j.Flags=s->ReadInt32(); j.BaseRotation=Rotation(s);
		for (auto& plane:j.CollisionPlanes) { vec3 xyz=Vector(s); plane=vec4(xyz,s->ReadFloat()); }
		if ((i==0 && j.Parent!=-1 && j.Parent!=0) || (i>0 && (j.Parent<0 || j.Parent>=(int)i)))
			Exception::Throw("Invalid Rune joint hierarchy");
	}
	Sequences.resize(Count(s, 16));
	for (auto& seq:Sequences)
	{
		auto& a=seq.Info; a.Name=s->ReadName(); a.Group=s->ReadName();
		a.StartFrame=s->ReadInt32(); a.NumFrames=s->ReadInt32();
		a.Notifys.resize(Count(s, 5));
		for (auto& n:a.Notifys) { n.Time=s->ReadFloat(); n.Function=s->ReadName(); }
		a.Rate=s->ReadFloat(); seq.Data=Bytes(s);
		if (a.NumFrames<=0 || a.StartFrame<0 || (int64_t)a.StartFrame+a.NumFrames>numFrames || !std::isfinite(a.Rate))
			Exception::Throw("Invalid Rune animation sequence");
		AnimSeqs.push_back(a);
	}
	Frames.resize(Count(s, 29));
	for (auto& f:Frames)
	{
		f.Sequence=s->ReadInt16(); f.Event=s->ReadName(); f.Bounds=Box(s);
		f.PreprocessJoints.resize(Count(s, 41));
		for (auto& p:f.PreprocessJoints) { p.Position=Vector(s); p.Rotation=Rotation(s); p.Scale=Vector(s); s->ReadFloat(); s->ReadUInt8(); }
		if (f.Sequence<0 || f.Sequence>=numSequences) Exception::Throw("Rune frame sequence out of range");
	}
	PositionOffset=Vector(s); RotationOffset=Rotation(s);
	SerializedEnd=s->Tell(); s->ThrowIfNotEnd();
	if (numMeshes!=(int)Meshes.size() || numJoints!=(int)Joints.size() || numFrames!=(int)Frames.size() || numSequences!=(int)Sequences.size())
		Exception::Throw("Rune model header/array mismatch");
	if (!Frames.empty()) { BoundingBox=Frames.front().Bounds; MeshBoundingBox=BoundingBox; }
	Origin=PositionOffset; RotOrigin=RotationOffset; Scale=vec3(1.0f);
	meshToObject=Coords::Rotation(RotOrigin).ToMatrix()*mat4::translate(-Origin);
}

void USkelModel::Save(PackageStreamWriter*)
{
	Exception::Throw("Saving Rune SkelModel resources is not implemented");
}

Array<RuneJointPose> USkelModel::DecodeFrame(size_t sequence, int frame, bool validateToEnd, UActor* actor) const
{
	if (sequence>=Sequences.size()) Exception::Throw("Rune sequence out of range");
	const auto& s=Sequences[sequence];
	if (frame<0 || frame>=s.Info.NumFrames) Exception::Throw("Rune frame out of range");
	Array<RuneJointPose> result; result.resize(Joints.size());
	size_t pos=0;
	auto byte=[&]() { if (pos>=s.Data.size()) Exception::Throw("Truncated Rune animation"); return s.Data[pos++]; };
	auto shortValue=[&]() { int lo=byte(), hi=byte(); return (int16_t)(lo|(hi<<8)); };
	int lastFrame=validateToEnd ? s.Info.NumFrames-1 : frame;
	for (int f=0;f<=lastFrame;f++) for (size_t joint=0;joint<Joints.size();joint++)
	{
		uint8_t bits=byte(); RuneJointPose p;
		if (bits&1) p.Position.x=shortValue()/256.0f;
		if (bits&2) p.Position.y=shortValue()/256.0f;
		if (bits&4) p.Position.z=shortValue()/256.0f;
		if (bits&8) { p.Scale.x=shortValue()/256.0f; p.Scale.z=shortValue()/256.0f; }
		if (bits&16) p.Scale.y=shortValue()/256.0f;
		if (bits&32) p.Rotation.Pitch=shortValue();
		if (bits&64) p.Rotation.Yaw=shortValue();
		if (bits&128) p.Rotation.Roll=shortValue();
		if (f==frame) result[joint]=p;
	}
	if (validateToEnd && pos!=s.Data.size()) Exception::Throw("Trailing bytes in Rune animation");
	if (actor)
	{
		// GetSkeleton selects group 0 from the actor and group 1 from AnimProxy.
		// Decode without an actor for the secondary pose to avoid recursion.
		auto* proxy=UObject::TryCast<UActor>(actor->GetUObject("AnimProxy"));
		if (proxy && !proxy->AnimSequence().IsNone())
		{
			for (size_t i=0;i<Sequences.size();i++) if (Sequences[i].Info.Name==proxy->AnimSequence())
			{
				int proxyFrame=(int)(std::max(0.0f,proxy->AnimFrame())*Sequences[i].Info.NumFrames)%Sequences[i].Info.NumFrames;
				auto upper=DecodeFrame(i,proxyFrame);
				for (size_t j=0;j<result.size();j++) if (Joints[j].Group==1) result[j]=upper[j];
				break;
			}
		}
		for (size_t i=0;i<result.size() && i<50;i++) result[i].Rotation+=actor->RuneJointOffsets[i];
	}
	return result;
}

void USkelModel::ValidateAnimations() const
{
	for (size_t i=0;i<Sequences.size();i++) DecodeFrame(i,0,true);
}

Array<mat4> USkelModel::JointMatrices(const Array<RuneJointPose>& pose) const
{
	if (pose.size()!=Joints.size()) Exception::Throw("Rune pose/joint count mismatch");
	Array<mat4> result; result.resize(Joints.size());
	for (size_t i=0;i<Joints.size();i++)
	{
		mat4 rotation=RuneRotation(pose[i].Rotation);
		if (i==0) rotation=mat4::transpose(rotation);
		result[i]=mat4::translate(pose[i].Position)*rotation*mat4::scale(pose[i].Scale);
		if (i>0) result[i]=result[Joints[i].Parent]*result[i];
	}
	return result;
}

Array<vec3> USkelModel::SkinFrame(size_t mesh, size_t sequence, int frame, UActor* actor) const
{
	if (mesh>=Meshes.size()) Exception::Throw("Rune mesh variant out of range");
	auto bones=JointMatrices(DecodeFrame(sequence,frame,false,actor));
	Array<vec3> result; result.reserve(Meshes[mesh].Vertices.size());
	for (const auto& v:Meshes[mesh].Vertices)
	{
		vec3 p=(bones[v.Joint[0]]*vec4(v.Point[0],1.0f)).xyz()*v.Weight;
		if (v.Weight!=1) p+=(bones[v.Joint[1]]*vec4(v.Point[1],1.0f)).xyz()*(1-v.Weight);
		result.push_back(p);
	}
	return result;
}

void USkelModel::PrepareMesh(int variant, NameString sequence, float frame, UActor* actor)
{
	if (Meshes.empty()) return;
	if (variant<0 || variant>=(int)Meshes.size()) variant=0;
	size_t seq=0;
	for (size_t i=0;i<Sequences.size();i++) if (Sequences[i].Info.Name==sequence) { seq=i; break; }
	float f=std::max(0.0f,frame)*Sequences[seq].Info.NumFrames;
	int f0=(int)f%Sequences[seq].Info.NumFrames, f1=(f0+1)%Sequences[seq].Info.NumFrames;
	float alpha=f-std::floor(f);
	Verts=SkinFrame(variant,seq,f0,actor); auto next=SkinFrame(variant,seq,f1,actor);
	for (size_t i=0;i<Verts.size();i++) Verts[i]=mix(Verts[i],next[i],alpha);
	FrameVerts=(int)Verts.size(); AnimFrames=1;
	const auto& m=Meshes[variant]; Tris.clear(); Normals.assign(Verts.size(),vec3(0.0f));
	for (const auto& t:m.Triangles)
	{
		MeshTri tri={}; tri.TextureIndex=t.Group; tri.PolyFlags=m.GroupFlags[t.Group];
		for (int i=0;i<3;i++) { tri.Indices[i]=t.Index[i]; tri.UV[i]=t.UV[i]; }
		Tris.push_back(tri);
		vec3 n=cross(Verts[t.Index[1]]-Verts[t.Index[0]],Verts[t.Index[2]]-Verts[t.Index[0]]);
		for (auto v:t.Index) Normals[v]+=n;
	}
	for (auto& n:Normals) { float len=length(n); n=len>0 ? n/len : vec3(0,0,1); }
	Textures.resize(16);
	for (int i=0;i<16;i++) Textures[i]=m.SkinNames[i].IsNone() ? nullptr : UObject::TryCast<UTexture>(package->GetUObject("Texture",m.SkinNames[i]));
}
