#include "Precomp.h"
#include "RuneFinisher.h"
#include "RunePhysics.h"
#include "RuneBreath.h"
#include "RuneShieldTaunt.h"
#include "RuneLeg.h"
#include "RuneSpider.h"
#include "RuneIK.h"
#include "RuneSlam.h"
#include "RuneBash.h"
#include "USkelModel.h"
#include "RuneDualWield.h"
#include "RuneRushPose.h"
#include "Package/ObjectStream.h"
#include "Math/coords.h"
#include "Packages/Engine/Actors/UActor.h"
#include "Packages/Engine/Actors/Pawn/UPawn.h"
#include "Engine.h"
#include "Render/RenderSubsystem.h"
#include <unordered_map>
#include "Packages/Engine/Resources/Textures/UTexture.h"
#include "Packages/Engine/Resources/Level/ULevel.h"
#include "Packages/Engine/Actors/Info/UZoneInfo.h"
#include "VM/ScriptCall.h"
#include "VM/Frame.h"
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstring>
#include <future>
#include "Utils/CommandLine.h"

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

USkelModel* GetRuneGeometry(UActor* actor)
{
    if(actor && engine->LaunchInfo.IsRune() && actor->HasProperty("SubstituteMesh"))
        if(auto* substitute=UObject::TryCast<USkelModel>(actor->GetUObject("SubstituteMesh")))return substitute;
    return actor?UObject::TryCast<USkelModel>(GetRuneDisplayMesh(actor)):nullptr;
}

Array<mat4> USkelModel::ActorJointMatrices(UActor* actor) const
{
    if(RuneAnimation::Interpolate) return JointMatrices(ActorPose(actor));
	NameString name=actor->AnimSequence().IsNone()?actor->RuneResetSequence:actor->AnimSequence();
	size_t sequence=0;
	for(size_t i=0;i<Sequences.size();i++) if(Sequences[i].Info.Name==name){sequence=i;break;}
	int frame=(int)(std::max(0.0f,actor->AnimFrame())*Sequences[sequence].Info.NumFrames)%Sequences[sequence].Info.NumFrames;
	return JointMatrices(DecodeFrame(sequence,frame,false,actor));
}

BBox USkelModel::PoseBounds(UActor* actor) const
{
    const auto* geometry=GetRuneGeometry(actor);
    if(!geometry || geometry->Meshes.empty())return BoundingBox;
    int variant=actor->GetByte("SkelMesh");if(variant>=int(geometry->Meshes.size()))variant=0;
    auto& cache=geometry->InfluenceBoxes;
    if(cache.size()!=geometry->Meshes.size())cache.resize(geometry->Meshes.size());
    auto& boxes=cache[variant];
    if(boxes.empty()) {
        boxes.resize(Joints.size());for(auto& box:boxes)box.IsValid=false;
        auto include=[&](int joint,vec3 point) {
            if(joint<0 || joint>=int(boxes.size()))return;
            auto& box=boxes[joint];
            if(!box.IsValid){box=BBox(point,point);return;}
            for(int k=0;k<3;++k){box.min[k]=std::min(box.min[k],point[k]);box.max[k]=std::max(box.max[k],point[k]);}
        };
        for(const auto& vertex:geometry->Meshes[variant].Vertices) {
            if(vertex.Weight>0)include(vertex.Joint[0],vertex.Point[0]);
            if(vertex.Weight<1)include(vertex.Joint[1],vertex.Point[1]);
        }
    }
    auto bones=ActorJointMatrices(actor);BBox result;result.IsValid=false;
    for(size_t j=0;j<boxes.size() && j<bones.size();++j)if(boxes[j].IsValid) {
        auto box=boxes[j].transform(bones[j]);
        if(!result.IsValid)result=box;
        else for(int k=0;k<3;++k){result.min[k]=std::min(result.min[k],box.min[k]);result.max[k]=std::max(result.max[k],box.max[k]);}
    }
    return result.IsValid?result:BoundingBox;
}

void USkelModel::InitializeDynamics(UActor* actor) const
{
	auto* flags=static_cast<uint8_t*>(actor->GetProperty("JointFlags"));
	bool needed=false;
	for(size_t j=0;j<Joints.size() && j<50;j++) if(flags[j]&0xe6) { needed=true; break; }
	if(!needed) { actor->RuneDynamics.clear(); actor->RuneDynamicModel=this; return; }
	bool reset=actor->RuneDynamicModel!=this || actor->RuneDynamics.size()!=Joints.size();
	if(reset) { actor->RuneDynamics.clear(); actor->RuneDynamics.resize(Joints.size()); actor->RuneDynamicModel=this; }
	NameString name=actor->AnimSequence().IsNone()?actor->RuneResetSequence:actor->AnimSequence();
	size_t sequence=0;
	for(size_t i=0;i<Sequences.size();i++) if(Sequences[i].Info.Name==name) { sequence=i; break; }
	Array<RuneJointPose> initial;
	for(size_t j=0;j<Joints.size() && j<50;j++)
	{
		auto& state=actor->RuneDynamics[j]; uint8_t kind=flags[j]&0xe6;
		if(!reset && state.Flags==kind) continue;
		state={}; state.Flags=kind;
		if(!kind) continue;
		if(initial.empty()) initial=DecodeFrame(sequence,0);
		if(kind&6) { state.Position=initial[j].Position; state.Rotation=initial[j].Rotation; }
		if(kind&4) state.Target=state.Position;
	}
}

void USkelModel::ApplyDynamicPose(UActor* actor, Array<RuneJointPose>& pose) const
{
	InitializeDynamics(actor);
	if(actor->RuneDynamics.empty()) return;
	// Recovered DynamicPosition/Rotation and ApplyDynamicPose: spring points
	// replace local positions; accelerators bend their parent instead of moving
	// the child endpoint independently. There is no dynamic scale operation.
	for(size_t j=0;j<pose.size() && j<50;j++)
	{
		auto& state=actor->RuneDynamics[j]; uint8_t flags=state.Flags;
		if(flags&0x20) pose[j].Position=state.Position;
		else if(flags&0x80) { state.Target=vec3(0.0f); state.Length=length(pose[j].Position); }
		else if(flags&2)
		{
			state.Length=length(pose[j].Position);
			float magnitude=5000.0f;
			if(auto* function=FindEventFunction(actor,"GetAccelJointMagnitude"))
			{
				Array<ExpressionValue> args={ExpressionValue::IntValue((int)j)};
				magnitude=Frame::Call(function,actor,{args.data(),args.size()}).ToFloat();
			}
			state.Target=state.Length>1e-8f && std::isfinite(magnitude)?pose[j].Position*(magnitude/state.Length):vec3(0.0f);
		}
		else if(flags&4) { state.Target=pose[j].Position; pose[j].Position=state.Position; }
		if(flags&0x40) pose[j].Rotation=state.Rotation;
		else if(!(flags&0x82) && (flags&4)) { state.RotationTarget=pose[j].Rotation; pose[j].Rotation=state.Rotation; }
	}
	for(size_t j=0;j<pose.size();j++) for(int child:Joints[j].Children)
	{
		if(child<0 || child>=50 || child>=(int)actor->RuneDynamics.size()) continue;
		const auto& state=actor->RuneDynamics[child];
		if(!(state.Flags&0x82)) continue;
		Rotator rest=Rotator::FromVector(state.Target), displaced=Rotator::FromVector(state.Position);
		pose[j].Rotation.Pitch+=displaced.Roll-rest.Roll;
		pose[j].Rotation.Yaw+=displaced.Yaw-rest.Yaw;
		int pitch=displaced.Pitch-rest.Pitch;
		pose[j].Rotation.Roll+=rest.Yaw>0?-pitch:pitch;
	}
}

void USkelModel::ApplyJointForce(UActor* actor, int joint, const vec3& force) const
{
	if(joint<0 || joint>=50 || joint>=(int)Joints.size() || !std::isfinite(force.x) || !std::isfinite(force.y) || !std::isfinite(force.z)) return;
	auto* flags=static_cast<uint8_t*>(actor->GetProperty("JointFlags"));
	if(!(flags[joint]&0x86)) return;
	InitializeDynamics(actor);
	mat3 world(GetRuneMeshToWorld(actor)*ActorJointMatrices(actor)[joint]);
	if(std::abs(mat3::determinant(world))<1e-12) return;
	// execApplyJointForce adds the world-to-joint vector to velocity, not to
	// acceleration. The next skeleton tick integrates the impulse.
	vec3 velocity=actor->RuneDynamics[joint].Velocity+mat3::inverse(world)*force;
	if(std::isfinite(velocity.x) && std::isfinite(velocity.y) && std::isfinite(velocity.z)) actor->RuneDynamics[joint].Velocity=velocity;
}

void TickRuneDynamics(UActor* actor, float elapsed)
{
	if(!engine->LaunchInfo.IsRune() || actor->bDeleteMe() || actor->IsA("AnimationProxy")) return;
	if(auto* model=UObject::TryCast<USkelModel>(GetRuneDisplayMesh(actor))) model->TickDynamics(actor,elapsed);
}

void USkelModel::TickDynamics(UActor* actor, float elapsed) const
{
	if(!std::isfinite(elapsed) || elapsed<=0) return;
	InitializeDynamics(actor);
	if(actor->RuneDynamics.empty()) return;
	bool needsUpdate=false;
	for(size_t j=0;j<actor->RuneDynamics.size() && j<50;j++)
	{
		const auto& st=actor->RuneDynamics[j];
		if(st.Flags&0x82){needsUpdate=true;break;}
		if(st.Flags&4)
		{
			if(st.Position!=st.Target || st.Velocity!=vec3(0.0f) || st.Rotation!=st.RotationTarget || st.RotationVelocity!=Rotator(0,0,0))
			{needsUpdate=true;break;}
		}
	}
	if(!needsUpdate) return;
	// Refresh animation targets and the current joint coordinate frames before
	// integrating; this also makes impulses independent of render visibility.
	auto bones=ActorJointMatrices(actor);
	mat4 world=GetRuneMeshToWorld(actor);
	UFunction* accelFn = nullptr;
	UFunction* springFn = nullptr;
	bool lookedUpAccel = false, lookedUpSpring = false;
	const bool lagAccel = actor->GetBool("bApplyLagToAccelerators");
	for(size_t j=0;j<actor->RuneDynamics.size() && j<50;j++)
	{
		auto& state=actor->RuneDynamics[j]; if(!(state.Flags&0x86)) continue;
		mat3 jointWorld(world*bones[j]);
		if(std::abs(mat3::determinant(jointWorld))<1e-12) continue;
		mat3 worldToJoint=mat3::inverse(jointWorld);
		Array<ExpressionValue> parms={ExpressionValue::IntValue((int)j),ExpressionValue::FloatValue(1),ExpressionValue::FloatValue(2000)};
		if(state.Flags&0x82)
		{
			if(!lookedUpAccel) { accelFn = FindEventFunction(actor,"GetAccelJointParms"); lookedUpAccel = true; }
			if(accelFn) Frame::Call(accelFn,actor,{parms.data(),parms.size()});
			float damping=parms[1].ToFloat(), threshold=parms[2].ToFloat();
			if(!std::isfinite(damping) || !std::isfinite(threshold)) continue;
			vec3 previous=state.Position;
			state.Velocity+=state.Target*elapsed;
			state.Position+=state.Velocity*elapsed;
			if(!(state.Flags&0x80) && lagAccel) state.Position+=worldToJoint*(-actor->Velocity())*elapsed;
			float magnitude=length(state.Position);
			if(magnitude>1e-8f) state.Position*=state.Length/magnitude;
			state.Velocity=(state.Position-previous)*((1.0f-damping)/elapsed);
			if(!(state.Flags&0x80))
			{
				float denom=length(state.Position)*length(state.Target);
				if(denom>1e-8f && dot(state.Position,state.Target)/denom<std::cos(threshold*(3.14159265358979323846f/32768.0f))) state.Velocity=vec3(0.0f);
			}
		}
		else if(state.Flags&4)
		{
			parms.push_back(ExpressionValue::VectorValue(vec3(0.0f)));
			if(!lookedUpSpring) { springFn = FindEventFunction(actor,"GetSpringJointParms"); lookedUpSpring = true; }
			if(springFn) Frame::Call(springFn,actor,{parms.data(),parms.size()});
			float damping=parms[1].ToFloat(), spring=parms[2].ToFloat();
			vec3 threshold=worldToJoint*parms[3].ToVector();
			if(!std::isfinite(damping) || !std::isfinite(spring)) continue;
			vec3 previous=state.Position-state.Target;
			state.Velocity-=previous*(spring*elapsed);
			float drag=damping*elapsed;
			state.Velocity=std::abs(drag)<=1.0f?state.Velocity*(1.0f-drag):vec3(0.0f);
			state.Position+=state.Velocity*elapsed;
			state.RotationVelocity+=(state.RotationTarget-state.Rotation)*(spring*elapsed);
			state.Rotation+=state.RotationVelocity*elapsed;
			vec3 offset=state.Position-state.Target;
			for(int axis=0;axis<3;axis++) offset[axis]=std::clamp(offset[axis],-std::abs(threshold[axis]),std::abs(threshold[axis]));
			state.Position=state.Target+offset;
			if(length(offset)<0.1f && dot(state.Velocity,state.Velocity)<0.1f) { state.Position=state.Target; state.Velocity=vec3(0.0f); offset=vec3(0.0f); }
			vec3 changed(0.0f);
			for(int axis=0;axis<3;axis++) if(previous[axis]*offset[axis]<0) changed[axis]=offset[axis];
			if(changed!=vec3(0.0f)) CallEvent(actor,"JointChangedDirection",{ExpressionValue::IntValue((int)j),ExpressionValue::VectorValue(jointWorld*state.Velocity),ExpressionValue::VectorValue(jointWorld*changed)});
		}
	}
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
			return GetRuneMeshToWorld(parent,depth+1)*RuneDualWield::Attachment(*model,parent,actor,model->ActorJointMatrices(parent))*mat4::scale(actor->DrawScale());
	}
	vec3 pivot = actor->PrePivot();
	if (engine->LaunchInfo.IsRune() && !actor->NetworkReplica && pivot.z > 0.0f &&
		actor->HasProperty("bIsCrouching") && actor->GetBool("bIsCrouching"))
	{
		pivot.z = 0.0f;
	}
	return mat4::translate(actor->Location()+pivot+vec3(0,0,actor->NetworkReplica?actor->NetworkStairOffset:0))*Coords::Rotation(actor->Rotation()).ToMatrix()*mat4::scale(actor->DrawScale());
}

mat4 GetRuneMeshToWorld(UActor* actor,int depth)
{
    mat4 legTransform;if(engine->LaunchInfo.IsRune() && RuneLeg::LooseTransform(actor,legTransform))return legTransform;
    if(engine->LaunchInfo.IsRune() && RunePhysics::CustomTransform(actor))return RunePhysics::MeshToWorld(actor);
    if(engine->LaunchInfo.IsRune() && RuneCorpse::CustomTransform(actor))return RuneCorpse::MeshToWorld(actor);
	auto* mesh=GetRuneDisplayMesh(actor);
	mat4 actorToWorld=GetRuneActorToWorld(actor,depth);
	if (!mesh) return actorToWorld;
	if (auto* model=UObject::TryCast<USkelModel>(mesh); model && !actor->bCarriedItem())
	{
		// Original SetAnimFrame adds PositionOffset to Location + PrePivot
		// before either rotation or DrawScale. UEViewer's negated mesh origin
		// is a conversion convention, not the original actor placement.
		return mat4::translate(model->PositionOffset)*actorToWorld*Coords::Rotation(model->RotationOffset).ToMatrix();
	}
	// Carried items use their parent's joint frame; retain their distinct
	// local mesh conversion rather than adding a world-space actor offset.
	return actorToWorld*mesh->meshToObject;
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
	mat4 world=GetRuneMeshToWorld(actor);
	for(size_t j=0;j<model->Joints.size() && j<50;j++)
	{
		auto* child=UObject::TryCast<UActor>(children[j]);
		if(!child || child->bDeleteMe() || child->GetUObject("AttachParent")!=actor) continue;
		vec3 position=(world*RuneDualWield::Attachment(*model,actor,child,bones)*vec4(0,0,0,1)).xyz();
        if(RuneCorpse::CustomTransform(child))position=(RuneCorpse::MeshToWorld(child)*vec4(child->CorpseBody.center,1)).xyz();
		if (child->Location() != position)
		{
			// TickSkeleton uses FarMoveActor with collision placement checks disabled.
			child->XLevel()->Collision.RemoveFromCollision(child);
			child->Location()=position;
			child->XLevel()->Collision.AddToCollision(child);
		}
	}
}

void USkelModel::Load(ObjectStream* s)
{
    LegMirrorBasis.clear();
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
    RuneShieldTaunt::Install(*this);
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
		RuneBreath::IdlePose(*this,actor,sequence,result);
		// GetSkeleton selects group 0 from the actor and group 1 from AnimProxy.
		// Decode without an actor for the secondary pose to avoid recursion.
		auto* proxy=UObject::TryCast<UActor>(actor->GetUObject("AnimProxy"));
		if (proxy && !proxy->AnimSequence().IsNone())
		{
			for (size_t i=0;i<Sequences.size();i++) if (Sequences[i].Info.Name==proxy->AnimSequence())
			{
				int proxyFrame=(int)(std::max(0.0f,proxy->AnimFrame())*Sequences[i].Info.NumFrames)%Sequences[i].Info.NumFrames;
				auto upper=DecodeFrame(i,proxyFrame);
                RuneBreath::IdlePose(*this,proxy,i,upper);
				for (size_t j=0;j<result.size();j++) if (Joints[j].Group==1) result[j]=upper[j];
				break;
			}
		}
		RuneDualWield::ApplyPose(*this,actor,result);
        RuneFinisher::ApplyPose(*this,actor,result);
		ApplyDynamicPose(actor,result);
		for (size_t i=0;i<result.size() && i<50;i++) result[i].Rotation+=actor->RuneJointOffsets[i];
        RuneRushPose::Apply(*this,actor,result);
        RuneSlam::Apply(*this,actor,result);
        RuneCorpse::ApplyPose(*this,actor,result);
        RuneIK::Apply(*this,actor,result);
        RuneLeg::ApplyPose(*this,actor,result);
        RuneSpider::ApplyPose(*this,actor,result);
        RunePhysics::ApplyPose(actor,result);
	}
	return result;
}

Array<RuneJointPose> USkelModel::DecodeFrameCached(size_t sequence, int frame) const
{
    const size_t slot = ((sequence * 31u) + static_cast<size_t>(frame < 0 ? 0 : frame)) & 63u;
    {
        std::lock_guard<std::mutex> lock(FrameCacheMutex);
        const auto& entry = FrameCache[slot];
        if (entry.Sequence == sequence && entry.Frame == frame && !entry.Pose.empty())
            return entry.Pose;
    }
    auto decoded = DecodeFrame(sequence, frame, false, nullptr);
    {
        std::lock_guard<std::mutex> lock(FrameCacheMutex);
        auto& entry = FrameCache[slot];
        entry.Sequence = sequence;
        entry.Frame = frame;
        entry.Pose = decoded;
    }
    return decoded;
}

int USkelModel::ResolveTorsoJoint() const
{
    if (CachedTorsoJoint != -2) return CachedTorsoJoint;
    int found = -1;
    auto eqNoCase = [](const std::string& a, const char* b) {
        size_t n = std::strlen(b);
        if (a.size() != n) return false;
        for (size_t i = 0; i < n; ++i)
            if (std::tolower(static_cast<unsigned char>(a[i])) != b[i]) return false;
        return true;
    };
    for (const char* candidate : { "torso", "chest", "spine" }) {
        for (size_t i = 0; i < Joints.size(); ++i) {
            if (eqNoCase(Joints[i].Name.ToString(), candidate)) {
                found = static_cast<int>(i);
                break;
            }
        }
        if (found >= 0) break;
    }
    CachedTorsoJoint = found;
    return found;
}

Array<RuneJointPose> USkelModel::SampleFrame(size_t sequence,float phase,bool loop) const
{
    if(sequence>=Sequences.size()) Exception::Throw("Rune sequence out of range");
    const int count=Sequences[sequence].Info.NumFrames;
    if(!std::isfinite(phase)) phase=0;
    float f=std::max(0.0f,phase)*count;
    f=loop ? std::fmod(f,(float)count) : std::min(f,(float)(count-1));
    int first=(int)std::floor(f),second=loop?(first+1)%count:std::min(first+1,count-1);
    float alpha=f-first;
    auto pose=DecodeFrameCached(sequence,first);
    if(alpha>0 && second!=first) {
        auto next=DecodeFrameCached(sequence,second);
        if (RuneAnimation::SmoothMotion.load(std::memory_order_relaxed) && count >= 4) {
            int fPrev = loop ? (first + count - 1) % count : std::max(0, first - 1);
            int fNext = loop ? (second + 1) % count : std::min(count - 1, second + 1);
            auto prevPose = DecodeFrameCached(sequence, fPrev);
            auto nextNextPose = DecodeFrameCached(sequence, fNext);
            for(size_t j=0;j<pose.size();j++)
                pose[j]=BlendRunePoseCubic(prevPose[j],pose[j],next[j],nextNextPose[j],alpha);
        } else {
            for(size_t j=0;j<pose.size();j++) pose[j]=BlendRunePose(pose[j],next[j],alpha);
        }
    }
    return pose;
}

Array<RuneJointPose> USkelModel::SampleAnimation(UActor* actor) const
{
    NameString name=actor->AnimSequence().IsNone()?actor->RuneResetSequence:actor->AnimSequence();
    size_t sequence=0;
    for(size_t i=0;i<Sequences.size();i++) if(Sequences[i].Info.Name==name){sequence=i;break;}
    auto pose=SampleFrame(sequence,actor->AnimFrame(),actor->bAnimLoop());
    RuneBreath::IdlePose(*this,actor,sequence,pose);
    if(actor->AnimFrame()<0 && actor->RuneTweenModel==this && actor->RuneTweenTarget==name && actor->RuneTweenPose.size()==pose.size()) {
        float u=std::clamp(1.0f+actor->AnimFrame()*Sequences[sequence].Info.NumFrames,0.0f,1.0f);
        float t=u*u*(3.0f-2.0f*u);
        for(size_t j=0;j<pose.size();j++) pose[j]=BlendRunePose(actor->RuneTweenPose[j],pose[j],t);
    } else if(actor->AnimFrame()>=0 && engine && actor->RuneVisualTweenStart>=0.0 && actor->RuneVisualTweenDuration>0.0f &&
              actor->RuneTweenModel==this && actor->RuneTweenTarget==name && actor->RuneTweenPose.size()==pose.size()) {
        float elapsed=float(engine->TotalTime-actor->RuneVisualTweenStart);
        if(elapsed>=0.0f && elapsed<actor->RuneVisualTweenDuration) {
            float u=elapsed/actor->RuneVisualTweenDuration;
            float t=u*u*(3.0f-2.0f*u);
            for(size_t j=0;j<pose.size();j++) pose[j]=BlendRunePose(actor->RuneTweenPose[j],pose[j],t);
        } else {
            actor->RuneVisualTweenStart=-1.0;
        }
    }
    return pose;
}

void USkelModel::CaptureTween(UActor* actor) const
{
    // Sample before replacing the previous snapshot: nested transitions start
    // from the visible in-between pose, not a stale original keyframe.
    auto source=SampleAnimation(actor);
    actor->RuneTweenPose=std::move(source);
    actor->RuneTweenModel=this;
}

Array<RuneJointPose> USkelModel::ActorPose(UActor* actor) const
{
    auto pose=SampleAnimation(actor);
    auto* proxy=UObject::TryCast<UActor>(actor->GetUObject("AnimProxy"));
    if(proxy && !proxy->bDeleteMe() && !proxy->AnimSequence().IsNone() && GetRuneDisplayMesh(proxy)==this) {
        // Only overlay a sequence present in this skeleton. Actor and proxy
        // have independent phase, loop and transition clocks.
        bool valid=false;
        for(const auto& sequence:Sequences) if(sequence.Info.Name==proxy->AnimSequence()){valid=true;break;}
        if(valid) {
            auto upper=SampleAnimation(proxy);
            if(actor->NetworkReplica && proxy->RuneCombatPreviewModel==this &&
               proxy->RuneCombatPreviewWeight>0 && proxy->RuneCombatPreviewPose.size()==upper.size())
                for(size_t j=0;j<upper.size();++j)upper[j]=BlendRunePose(upper[j],proxy->RuneCombatPreviewPose[j],proxy->RuneCombatPreviewWeight);
            // A standing spin cannot combine hips from the body tween with
            // a torso from the proxy's different tween/attack phase.
            auto* wholeBody=RuneDualWield::FullBodyPoseSource(actor);
            if(wholeBody==proxy)pose=std::move(upper);
            else if(wholeBody!=actor)
                for(size_t j=0;j<pose.size();j++)if(Joints[j].Group==1)pose[j]=upper[j];
        }
    }
    RuneDualWield::ApplyPose(*this,actor,pose);
    RuneFinisher::ApplyPose(*this,actor,pose);
    ApplyDynamicPose(actor,pose);
    for(size_t j=0;j<pose.size() && j<50;j++) pose[j].Rotation+=actor->RuneJointOffsets[j];
    // Subtle procedural torso banking lean, upper-body hit-reaction flinch, and combat head tracking.
    if (RuneAnimation::SmoothMotion.load(std::memory_order_relaxed) && RuneAnimation::TargetDepth == 0 && engine) {
        int torso = ResolveTorsoJoint();
        if (torso >= 0 && torso < static_cast<int>(pose.size())) {
            if (auto* p = UObject::TryCast<UPawn>(actor)) {
                bool alive = !p->bDeleteMe() && p->Health() > 0;
                bool grounded = alive && p->Physics() == PHYS_Walking && !p->bDuck();
                if (grounded) {
                    const NameString st = p->GetStateName();
                    if (st == "EdgeHanging" || st == "GrabEdge" || st == "Dying" ||
                        st == "Unconscious" || st == "FeigningDeath" || st == "Climbing")
                        grounded = false;
                }
                float targetDeg = 0.0f;
                if (grounded) {
                    vec3 right = Coords::Rotation(p->Rotation()).YAxis;
                    float groundSpeed = std::max(100.0f, p->GroundSpeed());
                    float lat = std::clamp(dot(p->Velocity(), right) / groundSpeed, -1.0f, 1.0f);
                    targetDeg = lat * 7.0f;
                }
                const double now = engine->TotalTime;
                const float dt = p->RuneSmoothBankTime < 0.0 ? 0.0f : static_cast<float>(std::clamp(now - p->RuneSmoothBankTime, 0.0, 0.05));
                p->RuneSmoothBankTime = now;
                const float alpha = dt > 0.0f ? (1.0f - std::exp(-dt * 10.0f)) : 0.0f;
                p->RuneSmoothBankAngle += (targetDeg - p->RuneSmoothBankAngle) * alpha;

                // Procedural upper-body hit-reaction flinch + combat head tracking state.
                struct ProceduralState {
                    int lastHealth = -1;
                    float flinchPitch = 0.0f, flinchRoll = 0.0f;
                    float flinchVelP = 0.0f, flinchVelR = 0.0f;
                    float headYaw = 0.0f, headPitch = 0.0f;
                    int flinchSign = 1;
                };
                static std::unordered_map<const UPawn*, ProceduralState> procStates;
                if (procStates.size() > 160) procStates.clear();
                auto& ps = procStates[p];
                if (alive) {
                    if (ps.lastHealth > 0 && p->Health() < ps.lastHealth) {
                        float dmg = static_cast<float>(std::clamp(ps.lastHealth - p->Health(), 1, 40));
                        float strength = std::clamp(0.45f + dmg * 0.025f, 0.45f, 1.25f);
                        ps.flinchSign = -ps.flinchSign;
                        ps.flinchVelP -= 160.0f * strength;
                        ps.flinchVelR += 95.0f * strength * static_cast<float>(ps.flinchSign);
                    }
                    ps.lastHealth = p->Health();
                } else {
                    ps.lastHealth = 0;
                    ps.flinchPitch = ps.flinchRoll = ps.flinchVelP = ps.flinchVelR = 0.0f;
                }
                if (dt > 0.0f && (std::abs(ps.flinchPitch) > 0.01f || std::abs(ps.flinchVelP) > 0.01f || std::abs(ps.flinchRoll) > 0.01f || std::abs(ps.flinchVelR) > 0.01f)) {
                    const float k = 320.0f, damp = 30.0f;
                    ps.flinchVelP += (-k * ps.flinchPitch - damp * ps.flinchVelP) * dt;
                    ps.flinchVelR += (-k * ps.flinchRoll - damp * ps.flinchVelR) * dt;
                    ps.flinchPitch = std::clamp(ps.flinchPitch + ps.flinchVelP * dt, -16.0f, 16.0f);
                    ps.flinchRoll = std::clamp(ps.flinchRoll + ps.flinchVelR * dt, -10.0f, 10.0f);
                }

                auto extractRot = [](const mat4& m) {
                    mat4 r = mat4::identity();
                    for (int c = 0; c < 3; ++c) {
                        vec3 col(m[c * 4], m[c * 4 + 1], m[c * 4 + 2]);
                        float len = length(col);
                        if (len > 1e-4f) col /= len;
                        r[c * 4] = col.x; r[c * 4 + 1] = col.y; r[c * 4 + 2] = col.z;
                    }
                    return r;
                };
                mat4 toMesh = mat4::transpose(Coords::Rotation(RotationOffset).ToMatrix());
                const float totalBankDeg = p->RuneSmoothBankAngle + ps.flinchRoll;
                const float totalPitchDeg = ps.flinchPitch;
                if (std::abs(totalBankDeg) > 0.05f || std::abs(totalPitchDeg) > 0.05f) {
                    const auto bones = JointMatrices(pose);
                    vec3 fwd = (toMesh * vec4(1.0f, 0.0f, 0.0f, 0.0f)).xyz();
                    vec3 right = (toMesh * vec4(0.0f, 1.0f, 0.0f, 0.0f)).xyz();
                    float fwdLen = length(fwd), rightLen = length(right);
                    if (fwdLen > 1e-4f && rightLen > 1e-4f) {
                        fwd /= fwdLen; right /= rightLen;
                        constexpr float kDegToRad = 3.14159265358979323846f / 180.0f;
                        quaternion qBank(totalBankDeg * kDegToRad, fwd);
                        quaternion qPitch(totalPitchDeg * kDegToRad, right);
                        quaternion qTotal = qPitch * qBank;
                        mat4 delta = mat4::quaternion(qTotal.x, qTotal.y, qTotal.z, qTotal.w);
                        int parent = Joints[torso].Parent;
                        mat4 parentR = parent >= 0 ? extractRot(bones[parent]) : mat4::identity();
                        mat4 torsoR = extractRot(bones[torso]);
                        mat4 localR = mat4::transpose(parentR) * delta * torsoR;
                        pose[torso].Rotation = RunePoseEuler(localR);
                    }
                }

                // Subtle combat head tracking toward active enemy / look target.
                int headJoint = -1;
                for (int j = 0; j < static_cast<int>(Joints.size()) && j < static_cast<int>(pose.size()); ++j) {
                    if (Joints[j].Name == "head") { headJoint = j; break; }
                }
                if (headJoint >= 0) {
                    float targetYaw = 0.0f, targetPitch = 0.0f;
                    if (alive) {
                        UActor* target = p->Enemy();
                        if (!target) target = UObject::TryCast<UActor>(p->GetUObject("LookTarget"));
                        if (target && target != p && !target->bDeleteMe()) {
                            vec3 delta = (target->Location() + vec3(0.0f, 0.0f, target->CollisionHeight() * 0.45f)) -
                                         (p->Location() + vec3(0.0f, 0.0f, p->CollisionHeight() * 0.55f));
                            float dist = length(delta);
                            if (dist > 28.0f && dist < 650.0f) {
                                Coords c = Coords::Rotation(p->Rotation());
                                float fwdDot = dot(delta, c.XAxis);
                                if (fwdDot > 0.25f * dist) {
                                    float rightDot = dot(delta, c.YAxis);
                                    float upDot = dot(delta, c.ZAxis);
                                    constexpr float kRadToDeg = 180.0f / 3.14159265358979323846f;
                                    targetYaw = std::clamp(std::atan2(rightDot, fwdDot) * kRadToDeg * 0.65f, -28.0f, 28.0f);
                                    targetPitch = std::clamp(std::atan2(upDot, std::sqrt(fwdDot * fwdDot + rightDot * rightDot)) * kRadToDeg * 0.55f, -16.0f, 16.0f);
                                }
                            }
                        }
                    }
                    const float headAlpha = dt > 0.0f ? (1.0f - std::exp(-dt * 8.0f)) : 0.0f;
                    ps.headYaw += (targetYaw - ps.headYaw) * headAlpha;
                    ps.headPitch += (targetPitch - ps.headPitch) * headAlpha;
                    if (std::abs(ps.headYaw) > 0.1f || std::abs(ps.headPitch) > 0.1f) {
                        const auto bones = JointMatrices(pose);
                        vec3 up = (toMesh * vec4(0.0f, 0.0f, 1.0f, 0.0f)).xyz();
                        vec3 right = (toMesh * vec4(0.0f, 1.0f, 0.0f, 0.0f)).xyz();
                        float upLen = length(up), rightLen = length(right);
                        if (upLen > 1e-4f && rightLen > 1e-4f) {
                            up /= upLen; right /= rightLen;
                            constexpr float kDegToRad = 3.14159265358979323846f / 180.0f;
                            quaternion qYaw(ps.headYaw * kDegToRad, up);
                            quaternion qPitch(-ps.headPitch * kDegToRad, right);
                            quaternion qHead = qYaw * qPitch;
                            mat4 delta = mat4::quaternion(qHead.x, qHead.y, qHead.z, qHead.w);
                            int parent = Joints[headJoint].Parent;
                            mat4 parentR = parent >= 0 ? extractRot(bones[parent]) : mat4::identity();
                            mat4 headR = extractRot(bones[headJoint]);
                            mat4 localR = mat4::transpose(parentR) * delta * headR;
                            pose[headJoint].Rotation = RunePoseEuler(localR);
                        }
                    }
                }
            }
        }
    }
    RuneRushPose::Apply(*this,actor,pose);
    RuneSlam::Apply(*this,actor,pose);
    RuneBash::ApplyPose(*this,actor,pose);
    RuneCorpse::ApplyPose(*this,actor,pose);
    RuneIK::Apply(*this,actor,pose);
    RuneLeg::ApplyPose(*this,actor,pose);
        RuneSpider::ApplyPose(*this,actor,pose);
    RunePhysics::ApplyPose(actor,pose);
    return pose;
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
		mat4 rotation=RunePoseRotation(pose[i].Rotation);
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

static bool SameRuneJointPose(const Array<RuneJointPose>& a, const Array<RuneJointPose>& b)
{
    if (a.size() != b.size()) return false;
    for (size_t i = 0; i < a.size(); ++i)
    {
        if (a[i].Position != b[i].Position || a[i].Scale != b[i].Scale ||
            a[i].Rotation.Pitch != b[i].Rotation.Pitch ||
            a[i].Rotation.Yaw != b[i].Rotation.Yaw ||
            a[i].Rotation.Roll != b[i].Rotation.Roll)
            return false;
    }
    return true;
}

namespace
{
struct SkelTopoKey {
    const USkelModel* geometry;
    int variant;
    bool operator==(const SkelTopoKey& o) const { return geometry == o.geometry && variant == o.variant; }
};
struct SkelTopoHash {
    size_t operator()(const SkelTopoKey& k) const { return std::hash<const void*>{}(k.geometry) ^ (size_t(k.variant) * 2654435761u); }
};
struct SkelTopoCache {
    Array<MeshTri> tris;
    Array<UTexture*> textures;
};
struct SkelActorCache {
    const USkelModel* model = nullptr;
    const USkelModel* geometry = nullptr;
    int variant = -1;
    NameString sequence;
    float frame = -1.0f;
    int lastFrameId = -1;
    bool hasInterpolatedPose = false;
    Array<RuneJointPose> pose;
    Array<vec3> verts, normals;
    USkelModel::SkelPreparedView view;
};

ULevel* gSkelCachedLevel = nullptr;
int gSkelLastPruneFrame = -1;
std::unordered_map<SkelTopoKey, SkelTopoCache, SkelTopoHash> gSkelTopoCache;
std::unordered_map<UActor*, SkelActorCache> gSkelActorCache;
SkelActorCache gSkelScratchCache;

void SyncSkelCaches(int curFrameId)
{
    ULevel* curLevel = engine ? engine->Level : nullptr;
    if (curLevel != gSkelCachedLevel)
    {
        gSkelCachedLevel = curLevel;
        gSkelTopoCache.clear();
        gSkelActorCache.clear();
        gSkelLastPruneFrame = -1;
    }
    if (curFrameId >= 0 && gSkelLastPruneFrame != curFrameId && gSkelActorCache.size() > 1024 && (gSkelLastPruneFrame < 0 || curFrameId - gSkelLastPruneFrame >= 120))
    {
        gSkelLastPruneFrame = curFrameId;
        for (auto it = gSkelActorCache.begin(); it != gSkelActorCache.end(); )
        {
            if (curFrameId - it->second.lastFrameId > 120) it = gSkelActorCache.erase(it);
            else ++it;
        }
    }
}

const SkelTopoCache& GetOrBuildSkelTopo(const USkelModel* geometry, int variant)
{
    SkelTopoKey tkey{ geometry, variant };
    auto tit = gSkelTopoCache.find(tkey);
    if (tit != gSkelTopoCache.end()) return tit->second;
    const auto& m = geometry->Meshes[variant];
    SkelTopoCache tc;
    tc.tris.reserve(m.Triangles.size());
    for (const auto& t : m.Triangles)
    {
        MeshTri tri = {};
        tri.TextureIndex = t.Group;
        tri.PolyFlags = m.GroupFlags[t.Group];
        for (int i = 0; i < 3; i++) { tri.Indices[i] = t.Index[i]; tri.UV[i] = t.UV[i]; }
        tc.tris.push_back(tri);
    }
    tc.textures.resize(16);
    for (int i = 0; i < 16; i++)
        tc.textures[i] = m.SkinNames[i].IsNone() ? nullptr : UObject::TryCast<UTexture>(geometry->package->GetUObject("Texture", m.SkinNames[i]));
    return gSkelTopoCache.emplace(tkey, std::move(tc)).first->second;
}

void SkinSkelVerticesAndNormals(const RuneMesh& m, const Array<mat4>& bones, Array<vec3>& verts, Array<vec3>& normals)
{
    verts.clear();
    verts.reserve(m.Vertices.size());
    for (const auto& v : m.Vertices)
    {
        if (v.Joint[0] < 0 || size_t(v.Joint[0]) >= bones.size() || (v.Weight != 1 && (v.Joint[1] < 0 || size_t(v.Joint[1]) >= bones.size())))
            Exception::Throw("Rune substitute mesh has incompatible joints");
        vec3 point = (bones[v.Joint[0]] * vec4(v.Point[0], 1.0f)).xyz() * v.Weight;
        if (v.Weight != 1) point += (bones[v.Joint[1]] * vec4(v.Point[1], 1.0f)).xyz() * (1 - v.Weight);
        verts.push_back(point);
    }
    normals.assign(verts.size(), vec3(0.0f));
    for (const auto& t : m.Triangles)
    {
        vec3 n = cross(verts[t.Index[1]] - verts[t.Index[0]], verts[t.Index[2]] - verts[t.Index[0]]);
        for (auto v : t.Index) normals[v] += n;
    }
    for (auto& n : normals) { float len = length(n); n = len > 0 ? n / len : vec3(0, 0, 1); }
}
}

void USkelModel::PreSkinActors(const Array<UActor*>& actors)
{
    static const bool parallelSkinning = commandline->GetArgInt("", "--render-parallel-skinning", 1) != 0;
    if (!parallelSkinning || !RuneAnimation::Interpolate || !engine || !engine->render)
        return;
    const int curFrameId = engine->render->TextureFrameCounter;
    if (curFrameId < 0) return;
    SyncSkelCaches(curFrameId);

    struct SkinJob {
        const RuneMesh* mesh;
        Array<mat4> bones;
        SkelActorCache* entry;
        const SkelTopoCache* topo;
        const USkelModel* model;
        const USkelModel* geometry;
        int variant;
        NameString sequence;
        float frame;
    };
    std::vector<SkinJob> jobs;
    jobs.reserve(actors.size());

    for (UActor* actor : actors)
    {
        if (!actor || actor->bDeleteMe() || actor->bHidden()) continue;
        auto* model = UObject::TryCast<USkelModel>(GetRuneDisplayMesh(actor));
        if (!model || model->Sequences.empty()) continue;
        const auto* geometry = GetRuneGeometry(actor);
        if (!geometry || geometry->Meshes.empty()) continue;
        int variant = actor->GetByte("SkelMesh");
        if (variant < 0 || variant >= int(geometry->Meshes.size())) variant = 0;
        NameString sequence = actor->AnimSequence().IsNone() ? actor->RuneResetSequence : actor->AnimSequence();
        float frame = actor->AnimFrame();

        auto& entry = gSkelActorCache[actor];
        if (entry.lastFrameId == curFrameId && entry.model == model && entry.geometry == geometry &&
            entry.variant == variant && entry.sequence == sequence && entry.frame == frame && entry.view.Verts != nullptr)
            continue;

        const SkelTopoCache& topo = GetOrBuildSkelTopo(geometry, variant);
        const auto& m = geometry->Meshes[variant];
        auto pose = model->ActorPose(actor);
        if (entry.hasInterpolatedPose && entry.model == model && entry.geometry == geometry &&
            entry.variant == variant && entry.verts.size() == m.Vertices.size() && entry.view.Verts != nullptr &&
            SameRuneJointPose(entry.pose, pose))
        {
            entry.lastFrameId = curFrameId;
            entry.sequence = sequence;
            entry.frame = frame;
            entry.view.Tris = &topo.tris;
            entry.view.Textures = &topo.textures;
            continue;
        }
        auto bones = model->JointMatrices(pose);
        entry.pose = std::move(pose);
        entry.hasInterpolatedPose = true;
        jobs.push_back({ &m, std::move(bones), &entry, &topo, model, geometry, variant, sequence, frame });
    }

    if (jobs.empty()) return;

    auto runRange = [&](size_t begin, size_t end) {
        for (size_t i = begin; i < end; ++i)
        {
            auto& j = jobs[i];
            SkinSkelVerticesAndNormals(*j.mesh, j.bones, j.entry->verts, j.entry->normals);
            j.entry->model = j.model;
            j.entry->geometry = j.geometry;
            j.entry->variant = j.variant;
            j.entry->sequence = j.sequence;
            j.entry->frame = j.frame;
            j.entry->lastFrameId = curFrameId;
            j.entry->view = { &j.entry->verts, &j.entry->normals, &j.topo->tris, &j.topo->textures };
        }
    };

    if (jobs.size() >= 4)
    {
        const size_t workers = std::min<size_t>(4, jobs.size() / 2);
        const size_t chunk = (jobs.size() + workers - 1) / workers;
        std::vector<std::future<void>> tasks;
        tasks.reserve(workers - 1);
        for (size_t w = 1; w < workers; ++w)
        {
            size_t b = w * chunk;
            size_t e = std::min(jobs.size(), b + chunk);
            if (b < e) tasks.push_back(std::async(std::launch::async, runRange, b, e));
        }
        runRange(0, std::min(jobs.size(), chunk));
        for (auto& t : tasks) t.get();
    }
    else
    {
        runRange(0, jobs.size());
    }
}

const USkelModel::SkelPreparedView* USkelModel::PrepareMeshView(int variant, NameString sequence, float frame, UActor* actor)
{
    const auto* geometry=actor?GetRuneGeometry(actor):this;
    if(!geometry || geometry->Meshes.empty() || Sequences.empty()) return nullptr;
    if(variant<0 || variant>=int(geometry->Meshes.size())) variant=0;

    const int curFrameId = (engine && engine->render) ? engine->render->TextureFrameCounter : -1;
    SyncSkelCaches(curFrameId);

    auto& entry = (actor && curFrameId >= 0) ? gSkelActorCache[actor] : gSkelScratchCache;

    // Fast path: exact same actor drawn again in the same frame (shadow passes + main + translucent)
    if (actor && curFrameId >= 0 && entry.lastFrameId == curFrameId &&
        entry.model == this && entry.geometry == geometry &&
        entry.variant == variant && entry.sequence == sequence && entry.frame == frame &&
        entry.view.Verts != nullptr)
    {
        return &entry.view;
    }

    // Topology + base textures depend only on (geometry, variant) — never per-frame!
    const SkelTopoCache& topo = GetOrBuildSkelTopo(geometry, variant);
    const auto& m = geometry->Meshes[variant];

    size_t seq = 0;
    for (size_t i = 0; i < Sequences.size(); i++) if (Sequences[i].Info.Name == sequence) { seq = i; break; }

    if (RuneAnimation::Interpolate)
    {
        auto pose = actor ? ActorPose(actor) : SampleFrame(seq, frame, true);
        // Cross-frame pose cache hit: static props, idle characters, weapons, paused actors!
        if (actor && curFrameId >= 0 && entry.hasInterpolatedPose &&
            entry.model == this && entry.geometry == geometry && entry.variant == variant &&
            entry.verts.size() == m.Vertices.size() && entry.view.Verts != nullptr &&
            SameRuneJointPose(entry.pose, pose))
        {
            entry.lastFrameId = curFrameId;
            entry.sequence = sequence;
            entry.frame = frame;
            entry.view.Tris = &topo.tris;
            entry.view.Textures = &topo.textures;
            return &entry.view;
        }
        auto bones = JointMatrices(pose);
        SkinSkelVerticesAndNormals(m, bones, entry.verts, entry.normals);
        entry.pose = std::move(pose);
        entry.hasInterpolatedPose = true;
    }
    else
    {
        float f = std::max(0.0f, frame) * Sequences[seq].Info.NumFrames;
        int f0 = (int)f % Sequences[seq].Info.NumFrames, f1 = (f0 + 1) % Sequences[seq].Info.NumFrames;
        float alpha = f - std::floor(f);
        const auto bones = JointMatrices(DecodeFrame(seq, f0, false, actor));
        const auto next = JointMatrices(DecodeFrame(seq, f1, false, actor));
        entry.verts.clear();
        entry.verts.reserve(m.Vertices.size());
        for (const auto& v : m.Vertices)
        {
            if (v.Joint[0] < 0 || size_t(v.Joint[0]) >= bones.size() || (v.Weight != 1 && (v.Joint[1] < 0 || size_t(v.Joint[1]) >= bones.size())))
                Exception::Throw("Rune substitute mesh has incompatible joints");
            auto skin = [&](const Array<mat4>& pose) {
                auto point = (pose[v.Joint[0]] * vec4(v.Point[0], 1)).xyz() * v.Weight;
                if (v.Weight != 1) point += (pose[v.Joint[1]] * vec4(v.Point[1], 1)).xyz() * (1 - v.Weight);
                return point;
            };
            entry.verts.push_back(mix(skin(bones), skin(next), alpha));
        }
        entry.normals.assign(entry.verts.size(), vec3(0.0f));
        for (const auto& t : m.Triangles)
        {
            vec3 n = cross(entry.verts[t.Index[1]] - entry.verts[t.Index[0]], entry.verts[t.Index[2]] - entry.verts[t.Index[0]]);
            for (auto v : t.Index) entry.normals[v] += n;
        }
        for (auto& n : entry.normals) { float len = length(n); n = len > 0 ? n / len : vec3(0, 0, 1); }
        entry.hasInterpolatedPose = false;
    }

    entry.model = this;
    entry.geometry = geometry;
    entry.variant = variant;
    entry.sequence = sequence;
    entry.frame = frame;
    entry.lastFrameId = curFrameId;
    entry.view = { &entry.verts, &entry.normals, &topo.tris, &topo.textures };
    return &entry.view;
}

void USkelModel::PrepareMesh(int variant, NameString sequence, float frame, UActor* actor)
{
    const SkelPreparedView* view = PrepareMeshView(variant, sequence, frame, actor);
    if (!view) return;
    FrameVerts = (int)view->Verts->size();
    AnimFrames = 1;
    Verts = *view->Verts;
    Normals = *view->Normals;
    Tris = *view->Tris;
    Textures = *view->Textures;
}
