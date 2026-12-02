
#include "Precomp.h"
#include "Render/SpriteTexture.h"
#include "UActor.h"
#include "RuneParticles.h"
#include "RuneStairPresentation.h"
#include "Packages/Engine/Actors/Brush/MovingBrush.h"
#include "Packages/Engine/Resources/Level/ULevel.h"
#include "Packages/Engine/Resources/Level/UModel.h"
#include "Packages/Engine/Resources/Mesh/USkeletalMesh.h"
#include "Packages/Engine/Resources/Mesh/USkelModel.h"
#include "Engine.h"
#include "Utils/CommandLine.h"
#include "Packages/Engine/Resources/Textures/UTexture.h"

void UActor::UpdateBspInfo()
{
    static const bool runePoseBounds=commandline->GetArgInt("","--rune-pose-bounds",1)!=0;
	EDrawType dt = (EDrawType)DrawType();
	const vec3 curLoc = Location();
	const Rotator curRot = Rotation();
	const float curScale = DrawScale();
	const float curAnimFrame = AnimFrame();
	const NameString curAnimSeq = AnimSequence();
	const bool curHidden = bHidden();
	void* curMesh = (dt == DT_Mesh || (engine->LaunchInfo.IsRune() && (int)dt == 6)) ? (void*)GetRuneDisplayMesh(this) : nullptr;
	const bool canCache = (dt != DT_Brush && (int)dt != 8 && !bCarriedItem() && !(engine->LaunchInfo.IsRune() && RuneCorpse::Posed(this)));
	if (canCache && BspInfo.Node && BspInfo.CacheValid &&
		BspInfo.CachedDrawType == (uint8_t)dt && BspInfo.CachedHidden == curHidden &&
		BspInfo.CachedLoc == curLoc && BspInfo.CachedRot == curRot &&
		BspInfo.CachedScale == curScale && BspInfo.CachedMesh == curMesh &&
		BspInfo.CachedAnimFrame == curAnimFrame && BspInfo.CachedAnimSeq == curAnimSeq)
	{
		return;
	}
	BspInfo.CacheValid = canCache;
	if (canCache)
	{
		BspInfo.CachedLoc = curLoc;
		BspInfo.CachedRot = curRot;
		BspInfo.CachedScale = curScale;
		BspInfo.CachedAnimFrame = curAnimFrame;
		BspInfo.CachedAnimSeq = curAnimSeq;
		BspInfo.CachedMesh = curMesh;
		BspInfo.CachedDrawType = (uint8_t)dt;
		BspInfo.CachedHidden = curHidden;
	}
	// Figure out where the actor is visually located in the world
	BBox bbox;
	UTexture* sprite = (dt == DT_Sprite || dt == DT_SpriteAnimOnce) ? GetActorSpriteTexture(this, engine->LaunchInfo.IsRune()) : nullptr;
	if ((int)dt == 8 && RuneParticles::IsSystem(this))
	{
		bbox = RuneParticles::Bounds(this);
	}
	else if ((dt == DT_Mesh || (engine->LaunchInfo.IsRune() && (int)dt == 6)) && GetRuneDisplayMesh(this))
	{
		UMesh* mesh = GetRuneDisplayMesh(this);
        if(engine->LaunchInfo.IsRune() && RuneCorpse::Posed(this)) {
            // The relaxed body extends beyond the authored floor-pose bounds,
            // and uses its own centred transform rather than the torso joint.
            auto world=RuneCorpse::MeshToWorld(this);
            bbox=BBox(CorpseBody.lower,CorpseBody.upper).transform(world);
        }else if(engine->LaunchInfo.IsRune() && UObject::TryCast<USkelModel>(mesh) &&
            runePoseBounds) {
            // Match Rune's real render transform and current procedural pose,
            // rather than the first serialized frame and legacy UE mesh origin.
            bbox=UObject::Cast<USkelModel>(mesh)->PoseBounds(this).transform(GetRuneMeshToWorld(this));
        }else {
            mat4 objectToWorld = GetRuneActorToWorld(this);
            mat4 meshToWorld = objectToWorld * mesh->meshToObject;
            bbox = mesh->BoundingBox.transform(meshToWorld);
        }
        if(engine->LaunchInfo.IsRune()) {
            float stairOffset=RuneStairPresentation::Offset(this);
            bbox.min.z+=stairOffset;bbox.max.z+=stairOffset;
        }
	}
	else if ((dt == DT_Sprite || dt == DT_SpriteAnimOnce) && sprite && !sprite->UsedMipmaps.empty())
	{
		vec3 location = Location();
		auto texWidth = sprite->UsedMipmaps[0].Width;
		auto texHeight = sprite->UsedMipmaps[0].Height;
		// vec3 extents = vec3(100.0f); // To do: this is wrong. We need the size of a sprite
		vec3 extents = vec3(std::max(texWidth, texHeight) * 0.5f * DrawScale());
		bbox.min = location - extents;
		bbox.max = location + extents;
	}
	else if (dt == DT_Brush && Brush())
	{
		UModel* brush = Brush();
		if (UBrush* mover = GetMovingBrush(this))
		{
			mat4 objectToWorld = mat4::translate(Location()) * Coords::Rotation(Rotation()).ToMatrix() * mat4::scale(mover->MainScale().Scale) * mat4::translate(-PrePivot());
			bbox = brush->BoundingBox.transform(objectToWorld);
		}
		else
		{
			bbox.min = vec3(0.0f);
			bbox.max = vec3(0.0f);
		}
	}
	else
	{
		bbox.min = vec3(0.0f);
		bbox.max = vec3(0.0f);
	}

	// Is actor still in the bsp tree at the correct location?
	if (!BspInfo.Node || BspInfo.BoundingBox != bbox)
	{
		RemoveFromBspNode();

		BspInfo.BoundingBox = bbox;

		vec3 location = bbox.center();
		vec3 extents = bbox.extents();

		ULevel* level = XLevel();
		BspNode* node = level ? &level->Model->Nodes[0] : nullptr;
		while (node)
		{
			int side = NodeAABBOverlap(location, extents, node);
			if (side == 0 || (side < 0 && node->Front < 0) || (side > 0 && node->Back < 0))
			{
				AddToBspNode(node);
				break;
			}
			else if (side < 0)
			{
				node = &level->Model->Nodes[node->Front];
			}
			else
			{
				node = &level->Model->Nodes[node->Back];
			}
		}
	}
}

void UActor::AddToBspNode(BspNode* node)
{
	BspInfo.Node = node;

	if (node->ActorList)
	{
		node->ActorList->BspInfo.Prev = this;
		BspInfo.Next = node->ActorList;
	}

	node->ActorList = this;
}

void UActor::RemoveFromBspNode()
{
	if (BspInfo.Node)
	{
		if (BspInfo.Next)
		{
			BspInfo.Next->BspInfo.Prev = BspInfo.Prev;
		}
		if (BspInfo.Prev)
		{
			BspInfo.Prev->BspInfo.Next = BspInfo.Next;
		}
		if (BspInfo.Node->ActorList == this)
		{
			BspInfo.Node->ActorList = BspInfo.Next;
		}
		BspInfo.Node = nullptr;
		BspInfo.Prev = nullptr;
		BspInfo.Next = nullptr;
	}
}

// -1 = inside, 0 = intersects, 1 = outside
int UActor::NodeAABBOverlap(const vec3& center, const vec3& extents, BspNode* node)
{
	float e = extents.x * std::abs(node->PlaneX) + extents.y * std::abs(node->PlaneY) + extents.z * std::abs(node->PlaneZ);
	float s = center.x * node->PlaneX + center.y * node->PlaneY + center.z * node->PlaneZ - node->PlaneW;
	if (s - e > 0.0f)
		return -1;
	else if (s + e < 0.0f)
		return 1;
	else
		return 0;
}
