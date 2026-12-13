#include "RuneGore.h"

#include "Precomp.h"
#include "VisibleSnow.h"
#include "VisibleRuneBlood.h"
#include "VisibleRuneBash.h"
#include "VisibleRuneWeaponTrails.h"
#include "VisibleRuneClash.h"
#include "VisibleRuneAtmosphere.h"
#include "RuneLockOn.h"
#include "VisibleRuneBreath.h"
#include "RuneLeg.h"
#include "VisibleFrame.h"
#include "RuneVisualEffects.h"
#include "RuneMenu.h"
#include "VisibleCorona.h"
#include "RenderSubsystem.h"
#include "RenderDevice/RenderDevice.h"
#include "Packages/Engine/UViewport.h"
#include "Packages/Engine/Resources/Level/UModel.h"
#include "Packages/Engine/Actors/Info/UWarpZoneInfo.h"
#include "Packages/Engine/Actors/Info/USkyZoneInfo.h"
#include "Packages/Engine/Actors/Info/ULevelInfo.h"
#include "Packages/Extension/Windows/TabGroup/URootWindow.h"

void VisibleFrame::Process(const vec3& location, const mat4& worldToView, const Coords& viewRotation, bool mirrorFlag, int portalDepth, const Array<PortalSpan>& portalSpans, const vec4& portalPlane)
{
	engine->render->Stats.Frames++;
	ShadowView = false;
	FastShadowCulling = false;

	Device = engine->render->Device;
	FrameCounter = engine->render->FrameCounter++;
	MirrorFlag = mirrorFlag;
	PortalDepth = portalDepth;

	SetupSceneFrame(worldToView);

	Clipper.numDrawSpans = 0;
	Clipper.numSurfs = 0;
	Clipper.numTris = 0;
	Clipper.Setup(Frame.Projection * Frame.WorldToView * Frame.ObjectToWorld, portalSpans, portalPlane);

	ViewLocation = vec4(location, 1.0f);
	ViewZone = FindZoneAt(location);
	//ViewZoneMask = ViewZone ? 1ULL << ViewZone : -1;
	ViewRotation = viewRotation;

	OpaqueNodes.clear();
	Actors.clear();
	Translucents.clear();
	Coronas.clear();
	Portals.clear();

	ProcessNode(&engine->Level->Model->Nodes[0]);
}

void VisibleFrame::SetupSceneFrame(const mat4& worldToView)
{
	Frame.XB = engine->viewport->ViewportX();
	Frame.YB = engine->viewport->ViewportY();
	Frame.X = engine->viewport->ViewportWidth();
	Frame.Y = engine->viewport->ViewportHeight();
	Frame.FX = (float)engine->viewport->ViewportWidth();
	Frame.FY = (float)engine->viewport->ViewportHeight();

	if (engine->dxRootWindow && engine->dxRootWindow->RenderViewportSet)
	{
		float virtscale = engine->dxRootWindow->GetVirtualScale();
		float x = engine->dxRootWindow->renderX();
		float y = engine->dxRootWindow->renderY();
		float w = engine->dxRootWindow->renderWidth();
		float h = engine->dxRootWindow->renderHeight();

		// Center, scale and possibly extend viewport if it covers the entire root window
		if (x <= 0.0f && w >= engine->dxRootWindow->Width())
		{
			x = 0.0f;
			w = (float)engine->viewport->ViewportWidth();
		}
		else
		{
			x = (engine->dxRootWindow->UsedX + x) * virtscale;
			w *= virtscale;
		}
		if (y <= 0.0f && h >= engine->dxRootWindow->Height())
		{
			y = 0.0f;
			h = (float)engine->viewport->ViewportHeight();
		}
		else
		{
			y = (engine->dxRootWindow->UsedY + y) * virtscale;
			h *= virtscale;
		}

		Frame.X = (int)w;
		Frame.Y = (int)h;
		Frame.XB = (int)std::round(x);
		Frame.YB = (int)std::round(y);
		Frame.FX = w;
		Frame.FY = h;
	}

	Frame.FX2 = Frame.FX * 0.5f;
	Frame.FY2 = Frame.FY * 0.5f;
	Frame.ObjectToWorld = mat4::identity();
	Frame.WorldToView = worldToView;
	Frame.FovAngle = engine->CameraFovAngle;
	float Aspect = Frame.FY / Frame.FX;
	float RProjZ = (float)std::tan(radians(Frame.FovAngle) * 0.5f);
	float RFX2 = 2.0f * RProjZ / Frame.FX;
	float RFY2 = 2.0f * RProjZ * Aspect / Frame.FY;
	Frame.Projection = mat4::frustum(-RProjZ, RProjZ, -Aspect * RProjZ, Aspect * RProjZ, 1.0f, 32768.0f, handedness::left, clipzrange::zero_positive_w);
	if (!ShadowView && PortalDepth == 0 && Device && RuneVisualEffects::TaaEnabled.load(std::memory_order_relaxed) && !RuneVisualEffects::HexagonNpuActive.load(std::memory_order_relaxed) && !RuneMenu::Open.load(std::memory_order_relaxed))
	{
		static uint32_t taaPhase = 0;
		static const float haltonX[16] = {
			0.5f, 0.25f, 0.75f, 0.125f, 0.625f, 0.375f, 0.875f, 0.0625f,
			0.5625f, 0.3125f, 0.8125f, 0.1875f, 0.6875f, 0.4375f, 0.9375f, 0.03125f
		};
		static const float haltonY[16] = {
			0.333333f, 0.666667f, 0.111111f, 0.444444f, 0.777778f, 0.222222f, 0.555556f, 0.888889f,
			0.037037f, 0.370370f, 0.703704f, 0.148148f, 0.481481f, 0.814815f, 0.259259f, 0.592593f
		};
		const uint32_t idx = (taaPhase++) & 15u;
		const float rw = std::max(1.0f, Frame.FX * Device->ResolutionScale);
		const float rh = std::max(1.0f, Frame.FY * Device->ResolutionScale);
		const float jx = (haltonX[idx] - 0.5f);
		const float jy = (haltonY[idx] - 0.5f);
		Device->SetTaaViewProj(Frame.Projection * Frame.WorldToView, vec2(jx / rw, jy / rh));
		Frame.Projection[8] += jx * (2.0f / rw);
		Frame.Projection[9] += jy * (2.0f / rh);
	}
}

void VisibleFrame::ProcessNode(BspNode* node)
{
	// Skip node if it is not part of the portal zones we have seen so far
	//if ((node->ZoneMask & ViewZoneMask) == 0)
	//	return;

	// Skip node if its AABB is not visible
    static const bool conservative=commandline->GetArgInt("","--bsp-conservative-bounds",1)!=0;
    auto* model=engine->Level->Model;
    if(engine->LaunchInfo.IsRune() && conservative) {
        const auto& box=model->ConservativeRenderBounds()[node-model->Nodes.data()];
        if(box.IsValid && !IsBoxVisible(box))return;
    }else if(node->RenderBound!=-1 && !IsBoxVisible(model->Bounds[node->RenderBound]))return;

	// Add bsp node actors to the visible set (with conservative frustum culling
	// to skip off-screen actors before skeletal skinning and vertex submission).
	for (UActor* actor = ShadowView && IndependentShadowCasters ? nullptr : node->ActorList; actor != nullptr; actor = actor->BspInfo.Next)
	{
		if (actor->LastDrawFrame != FrameCounter)
		{
			actor->LastDrawFrame = FrameCounter;
			if (!ShadowView && PortalDepth == 0 && actor != engine->CameraActor && actor->Owner() != engine->CameraActor && actor->DrawType() == DT_Mesh && actor->LightType() == LT_None)
			{
				const float scale = std::max(1.0f, actor->DrawScale());
				const float r = std::max(actor->CollisionRadius(), 96.0f) * scale + 64.0f;
				const float h = std::max(actor->CollisionHeight(), 96.0f) * scale + 64.0f;
				BBox actorBox(actor->Location() - vec3(r, r, h), actor->Location() + vec3(r, r, h));
				actorBox.IsValid = 1;
				if (!IsBoxVisible(actorBox))
					continue;
			}

			VisibleActor visactor;
			visactor.Process(this, actor);
		}
	}

	// Decide which side the plane the camera is
	vec4 plane = { node->PlaneX, node->PlaneY, node->PlaneZ, -node->PlaneW };
	bool swapFrontAndBack = dot(ViewLocation, plane) < 0.0f;
	int back = node->Back;
	int front = node->Front;
	if (swapFrontAndBack)
		std::swap(front, back);

	// Recursively divide front space (toward the viewer)
	if (front >= 0)
	{
		ProcessNode(&engine->Level->Model->Nodes[front]);
	}

	// Draw surfaces on this plane
	BspNode* polynode = node;
	while (true)
	{
        // Surface lighting and portals use Zone1 on the positive plane side.
        // Traversal's swapFrontAndBack means the opposite. Coplanar nodes may
        // also have reversed planes, so classify each surface independently.
        vec4 surfacePlane(polynode->PlaneX, polynode->PlaneY, polynode->PlaneZ, -polynode->PlaneW);
        ProcessNodeSurface(polynode, dot(ViewLocation, surfacePlane) >= 0.0f);

		if (polynode->Plane < 0) break;
		polynode = &engine->Level->Model->Nodes[polynode->Plane];
	}

	// Possibly divide back space (away from the viewer)
	if (back >= 0)
	{
		ProcessNode(&engine->Level->Model->Nodes[back]);
	}
}

void VisibleFrame::ProcessNodeSurface(BspNode* node, bool front)
{
	if (node->NumVertices < 3 || node->Surf < 0)
		return;

	UModel* model = engine->Level->Model;
	const BspSurface& surface = model->Surfaces[node->Surf];

	int numverts = node->NumVertices;
	vec3 stackPoints[64];
	std::vector<vec3> heapPoints;
	vec3* points = numverts <= 64 ? stackPoints : (heapPoints.resize(numverts), heapPoints.data());
	BspVert* v = &model->Vertices[node->VertPool];
	if (MirrorFlag)
	{
		for (int j = 0; j < numverts; j++)
		{
			points[numverts - 1 - j] = model->Points[v[j].Vertex];
		}
	}
	else
	{
		for (int j = 0; j < numverts; j++)
		{
			points[j] = model->Points[v[j].Vertex];
		}
	}

	uint32_t PolyFlags = surface.PolyFlags;
	UTexture* texture = surface.Material;
	if (!texture)
		texture = engine->LevelInfo->DefaultTexture();

	if (surface.Material)
		PolyFlags |= surface.Material->PolyFlags();

	VisibleNode info;
	info.Node = node;
	info.Front = front;
	info.PolyFlags = PolyFlags;

	if (!ShadowView && PortalDepth < 4)
	{
		if ((PolyFlags & (PF_FakeBackdrop | PF_Invisible)) == PF_FakeBackdrop)
		{
			int zone = front ? node->Zone1 : node->Zone0;
			UZoneInfo* zoneInfo = engine->GetZoneActor(zone);
			if (zoneInfo->SkyZone())
			{
				Array<PortalSpan> spans = Clipper.CheckPortal(points, numverts);
				if (!spans.empty())
				{
					USkyZoneInfo* skyZone = zoneInfo->SkyZone();
					for (auto& p : Portals)
					{
						if (p.SkyZone == skyZone)
						{
							p.Nodes.push_back(info);
							p.Spans.insert(p.Spans.end(), spans.begin(), spans.end());
							return;
						}
					}
					VisiblePortal portal;
					portal.Nodes.push_back(info);
					portal.SkyZone = skyZone;
					portal.Spans = std::move(spans);
					Portals.push_back(std::move(portal));
				}
				return;
			}
		}
		else if (PolyFlags & PF_Portal)
		{
			int portalZone = front ? node->Zone1 : node->Zone0;
			if (portalZone > 0)
			{
				UWarpZoneInfo* warpZone = UObject::TryCast<UWarpZoneInfo>(engine->GetZoneActor(portalZone));
				if (warpZone)
				{
					Array<PortalSpan> spans = Clipper.CheckPortal(points, numverts);
					if (!spans.empty())
					{
						for (auto& p : Portals)
						{
							if (p.WarpZone == warpZone)
							{
								p.Nodes.push_back(info);
								p.Spans.insert(p.Spans.end(), spans.begin(), spans.end());
								return;
							}
						}
						VisiblePortal portal;
						portal.Nodes.push_back(info);
						portal.WarpZone = warpZone;
						portal.Spans = std::move(spans);
						Portals.push_back(std::move(portal));
					}
					return;
				}
			}
		}
		else if (PolyFlags & PF_Mirrored)
		{
			if (PortalDepth > 0) // To do: cull backfacing surfaces so we don't need this hack
				return;

			Array<PortalSpan> spans = Clipper.CheckPortal(points, numverts);
			if (!spans.empty())
			{
				for (auto& p : Portals)
				{
					if (!p.WarpZone && !p.SkyZone) // To do: how do we best merge mirrors using the same plane?
					{
						p.Nodes.push_back(info);
						p.Spans.insert(p.Spans.end(), spans.begin(), spans.end());
						return;
					}
				}

				VisiblePortal portal;
				portal.Nodes.push_back(info);
				portal.Spans = std::move(spans);
				Portals.push_back(std::move(portal));
			}
			return;
		}
	}

	if (ShadowView && (PolyFlags & (PF_Invisible | PF_FakeBackdrop | PF_Portal | PF_Translucent | PF_Modulated))) return;
    if (FastShadowCulling)
    {
        BBox bounds(points[0], points[0]);
        for (int i = 1; i < numverts; ++i)
            for (int axis = 0; axis < 3; ++axis)
            {
                bounds.min[axis] = std::min(bounds.min[axis], points[i][axis]);
                bounds.max[axis] = std::max(bounds.max[axis], points[i][axis]);
            }
        if (ShadowFrustum.testIntersecting(bounds) == -1) return;
    }
    else {
        float crestHeight=0;
        bool crestWater=!ShadowView && Device->UsesCrestWater() && info.WaterPlane(crestHeight);
        // Refraction needs the geometry behind formerly opaque water. Do not
        // let the software occluder discard the riverbed before it is drawn.
        if(!Clipper.CheckSurface(points,numverts,!ShadowView && !crestWater && (PolyFlags&PF_NoOcclude)==0))return;
    }

	/*if (PolyFlags & PF_Portal)
	{
		ViewZoneMask |= 1ULL << node->Zone0;
		ViewZoneMask |= 1ULL << node->Zone1;
	}*/

	if (PolyFlags & PF_Invisible)
		return;

	if ((PolyFlags & (PF_Translucent | PF_Modulated)) == 0 && (PolyFlags & PF_Occlude) != PF_Occlude)
	{
		OpaqueNodes.push_back(info);
	}
	else
	{
		UModel* model = engine->Level->Model;
		const BspSurface& surface = model->Surfaces[node->Surf];
		vec3 v = model->Points[surface.pBase] - ViewLocation.xyz();
		Translucents.emplace_back(info, dot(v, v));
	}
}

void VisibleFrame::SortTranslucent()
{
	std::sort(Translucents.begin(), Translucents.end(), [](const VisibleTranslucent& a, const VisibleTranslucent& b) { return a.DistSqr < b.DistSqr; });
}

int VisibleFrame::FindZoneAt(const vec3& location)
{
	return FindZoneAt(vec4(location, 1.0f), &engine->Level->Model->Nodes.front(), engine->Level->Model->Nodes.data());
}

int VisibleFrame::FindZoneAt(const vec4& location, BspNode* node, BspNode* nodes)
{
	while (true)
	{
		vec4 plane = { node->PlaneX, node->PlaneY, node->PlaneZ, -node->PlaneW };
		bool swapFrontAndBack = dot(location, plane) < 0.0f;
		int front = node->Front;
		int back = node->Back;
		if (swapFrontAndBack)
			std::swap(front, back);

		if (front >= 0)
		{
			node = nodes + front;
		}
		else
		{
			return swapFrontAndBack ? node->Zone0 : node->Zone1;
		}
	}
}

void VisibleFrame::Draw()
{
    EffectQuadBudget=192;
	DrawPortals();
	DrawOpaqueNodes();
	if (!ShadowView && engine && engine->LaunchInfo.IsRune() && Actors.size() >= 4)
	{
		Array<UActor*> skelActors;
		skelActors.reserve(Actors.size());
		for (const auto& vis : Actors)
			if (vis.Type == DT_Mesh && vis.Actor) skelActors.push_back(vis.Actor);
		if (skelActors.size() >= 4)
			USkelModel::PreSkinActors(skelActors);
	}
	DrawOpaqueActors();
    if(PortalDepth==0 && Device->UsesCrestWater()) {
        bool hasWater=false;float height=0;
        for(auto& node:OpaqueNodes)hasWater|=node.WaterPlane(height);
        for(auto& t:Translucents)if(!t.Actor.Actor)hasWater|=t.Node.WaterPlane(height);
        if(hasWater) {
            Device->CaptureCrestBackground();Device->SetSceneNode(&Frame);
            // Actual water surfaces retain their individual heights and masks.
            for(auto& node:OpaqueNodes)if(node.WaterPlane(height))node.Draw(this);
            SortTranslucent();
            for(auto& t:Translucents)if(!t.Actor.Actor && t.Node.WaterPlane(height))t.Node.Draw(this);
        }
    }
    RuneSnow::Draw(this);
    RuneBloodPresentation::Draw(this);
    RuneGore::Draw(this);
    RuneBashPresentation::Draw(this);
    RuneWeaponTrailPresentation::Draw(this);
    RuneClashPresentation::Draw(this);
    RuneAtmospherePresentation::Draw(this);
    if (!ShadowView && !PortalDepth && !MirrorFlag && RuneLockOn::LockedTarget && engine && engine->viewport && RuneLockOn::IsValidTarget(engine->viewport->Actor(), RuneLockOn::LockedTarget, 1100.0f) && EffectQuadBudget >= 4) {
        vec3 p = RuneLockOn::LockedTarget->Location() + vec3(0.0f, 0.0f, 16.0f);
        vec3 r = ViewRotation.YAxis * 9.0f, u = ViewRotation.ZAxis * 9.0f;
        auto tex = RuneEffects::Texture(0, false);
        vec3 gold(1.0f, 0.86f, 0.35f);
        RuneEffects::Quad(this, tex, p + u, (r - u) * 0.5f, (r + u) * 0.09f, gold, 0.85f, PF_Highlighted);
        RuneEffects::Quad(this, tex, p - u, (r + u) * 0.5f, (r - u) * 0.09f, gold, 0.85f, PF_Highlighted);
    }
    RuneBreathPresentation::Draw(this);
    RuneLeg::Draw(this);
	SortTranslucent();
	DrawTranslucent();
}

void VisibleFrame::DrawCoronas()
{
	SceneNode frame2d = Frame;
	frame2d.ObjectToWorld = mat4::identity();
	frame2d.WorldToView = mat4::identity();
	Device->SetSceneNode(&frame2d);

	for (VisibleCorona &corona : Coronas)
		corona.Draw(this);
}

void VisibleFrame::DrawOpaqueNodes()
{
	Device->SetSceneNode(&Frame);
	if (ShadowView && !MirrorFlag && engine && engine->Level && engine->Level->Model && !engine->Level->Model->Nodes.empty())
	{
		UModel* model = engine->Level->Model;
		const BspNode* baseNode = &model->Nodes[0];
		const size_t totalNodes = model->Nodes.size();
		static thread_local std::vector<uint32_t> staticShadowNodes;
		staticShadowNodes.clear();
		static thread_local std::vector<VisibleNode*> fallbackNodes;
		fallbackNodes.clear();
		for (VisibleNode& node : OpaqueNodes)
		{
			if (!node.Node || node.Node->NumVertices < 3) continue;
			const size_t idx = size_t(node.Node - baseNode);
			const uint32_t pf = node.PolyFlags;
			if (idx < totalNodes && (pf & (PF_Invisible | PF_FakeBackdrop | PF_Portal | PF_Translucent | PF_Modulated | PF_Masked)) == 0)
				staticShadowNodes.push_back(uint32_t(idx));
			else
				fallbackNodes.push_back(&node);
		}
		if (!staticShadowNodes.empty() && Device->DrawStaticBspShadowNodes(model, staticShadowNodes.data(), staticShadowNodes.size()))
		{
			engine->render->Stats.Surfaces += (int)staticShadowNodes.size();
			for (VisibleNode* node : fallbackNodes)
				node->Draw(this);
			return;
		}
	}
	for (VisibleNode& node : OpaqueNodes) {
        float height=0;
        if(PortalDepth==0 && Device->UsesCrestWater() && node.WaterPlane(height))continue;
        node.Draw(this);
    }
}

void VisibleFrame::DrawOpaqueActors()
{
	Device->SetSceneNode(&Frame);
	for (VisibleActor& actor : Actors)
		actor.DrawOpaque(this);
}

void VisibleFrame::DrawTranslucent()
{
	Device->SetSceneNode(&Frame);
	for (VisibleTranslucent& translucent : Translucents) {
        float height=0;
        if(PortalDepth==0 && Device->UsesCrestWater() && !translucent.Actor.Actor && translucent.Node.WaterPlane(height))continue;
        translucent.Draw(this);
    }
}

void VisibleFrame::DrawPortals()
{
	for (VisiblePortal& portal : Portals)
	{
		// BspClipper requires the visible spans list to be sorted
		std::sort(portal.Spans.begin(), portal.Spans.end(), [](const PortalSpan& a, const PortalSpan& b) { return a.y != b.y ? a.y < b.y: a.x0 < b.x0; });

		if (portal.SkyZone)
		{
			mat4 skyToView =
				Coords::ViewToRenderDev().ToMatrix() *
				ViewRotation.Inverse().ToMatrix() *
				Coords::Rotation(portal.SkyZone->Rotation()).ToMatrix() *
				Coords::Location(portal.SkyZone->Location()).ToMatrix();

			VisibleFrame skyframe;
			skyframe.IsSkyFrame = true;
			skyframe.Process(portal.SkyZone->Location(), skyToView, ViewRotation * Coords::Rotation(portal.SkyZone->Rotation()), MirrorFlag, PortalDepth + 1, portal.Spans);
			Device->SetSceneNode(&skyframe.Frame);
			skyframe.Draw();
			Device->ClearZ();
		}
		else if (portal.WarpZone)
		{
			// Warp camera
			vec3 newLocation = WarpLocationToOtherSide(portal.WarpZone, ViewLocation.xyz());
			Coords rotation = WarpRotationToOtherSide(portal.WarpZone, ViewRotation);
			mat4 worldToView = Coords::ViewToRenderDev().ToMatrix() * rotation.Inverse().ToMatrix() * mat4::translate(-newLocation);

			// Find clipping plane for portal and warp it
			auto node = portal.Nodes.front().Node;
			vec4 plane = { node->PlaneX, node->PlaneY, node->PlaneZ, -node->PlaneW };
			bool isFrontfacing = dot(ViewLocation, plane) < 0.0f;
			vec3 p = WarpLocationToOtherSide(portal.WarpZone, plane.xyz() * -plane.w);
			vec3 n = WarpNormalToOtherSide(portal.WarpZone, vec3(node->PlaneX, node->PlaneY, node->PlaneZ));
			vec4 portalPlane(n, -dot(p,n));
			if (!isFrontfacing)
				portalPlane = -portalPlane;

			VisibleFrame portalframe;
			portalframe.Process(newLocation, worldToView, rotation, MirrorFlag, PortalDepth + 1, portal.Spans, portalPlane);
			Device->SetSceneNode(&portalframe.Frame);
			portalframe.Draw();
			Device->ClearZ();
		}
		else // Mirror
		{
			UModel* model = engine->Level->Model;
			const BspSurface& surface = model->Surfaces[portal.Nodes.front().Node->Surf];
			vec3 v = model->Points[surface.pBase];
			vec3 n = model->Vectors[surface.vNormal];
			mat4 mirrorRotation = mat4::mirror(n);
			mat4 mirrorToView = Frame.WorldToView * mat4::translate(v) * mirrorRotation * mat4::translate(-v);

			VisibleFrame mirrorframe;
			mirrorframe.Process(ViewLocation.xyz(), mirrorToView, ViewRotation * Coords::FromMatrix(mirrorRotation).Inverse(), !MirrorFlag, PortalDepth + 1, portal.Spans);
			Device->SetSceneNode(&mirrorframe.Frame);
			mirrorframe.Draw();
			Device->ClearZ();
		}
	}

	// Seal the portals
	Device->SetSceneNode(&Frame);
	for (VisiblePortal& portal : Portals)
	{
		for (const auto& info : portal.Nodes)
		{
			// Do not write finite depth for SkyZone (PF_FakeBackdrop) portals:
			// sky pixels must remain at far depth (1.0) so screen-space AO and
			// soft-particle depth checks never treat the invisible skybox hull
			// as solid geometry with 90-degree crevices in mid-air.
			if (!portal.SkyZone)
			{
				VisibleNode visnode(info);
				visnode.PolyFlags |= PF_Occlude | PF_Invisible;
				visnode.Front = true;
				visnode.Draw(this);
			}

			if (info.PolyFlags & PF_NoOcclude)
			{
				if ((info.PolyFlags & (PF_Translucent | PF_Modulated)) == 0)
				{
					OpaqueNodes.push_back(info);
				}
				else
				{
					UModel* model = engine->Level->Model;
					const BspSurface& surface = model->Surfaces[info.Node->Surf];
					vec3 v = model->Points[surface.pBase] - ViewLocation.xyz();
					Translucents.emplace_back(info, dot(v, v));
				}
			}
		}
	}
}

vec3 VisibleFrame::WarpLocationToOtherSide(UWarpZoneInfo* warpZone, vec3 p)
{
	// Transform to warp space:
	{
		vec3 origin = warpZone->WarpCoords().Origin;
		mat3 rotate = warpZone->WarpCoords().ToMatrix();
		//mat3 invrotate = mat3::transpose(rotate);
		p = rotate * (p - origin);
	}

	// Transform from warp space:
	{
		vec3 origin = warpZone->OtherSideActor()->WarpCoords().Origin;
		mat3 rotate = warpZone->OtherSideActor()->WarpCoords().ToMatrix();
		mat3 invrotate = mat3::transpose(rotate);
		p = (invrotate * p) + origin;
	}

	return p;
}

vec3 VisibleFrame::WarpNormalToOtherSide(UWarpZoneInfo* warpZone, vec3 n)
{
	// Transform to warp space:
	{
		mat3 rotate = warpZone->WarpCoords().ToMatrix();
		mat3 invrotate = mat3::transpose(rotate);
		n = invrotate * n;
	}

	// Transform from warp space:
	{
		mat3 rotate = warpZone->OtherSideActor()->WarpCoords().ToMatrix();
		//mat3 invrotate = mat3::transpose(rotate);
		n = rotate * n;
	}

	return n;
}

Coords VisibleFrame::WarpRotationToOtherSide(UWarpZoneInfo* warpZone, Coords rotation)
{
	mat3 newRotation = rotation.ToMatrix();

	// Transform to warp space:
	{
		vec3 origin = warpZone->WarpCoords().Origin;
		mat3 rotate = warpZone->WarpCoords().ToMatrix();
		//mat3 invrotate = mat3::transpose(rotate);
		newRotation = rotate * newRotation;
	}

	// Transform from warp space:
	{
		vec3 origin = warpZone->OtherSideActor()->WarpCoords().Origin;
		mat3 rotate = warpZone->OtherSideActor()->WarpCoords().ToMatrix();
		mat3 invrotate = mat3::transpose(rotate);
		newRotation = invrotate * newRotation;
	}

	rotation.XAxis = vec3(newRotation[0], newRotation[1], newRotation[2]);
	rotation.YAxis = vec3(newRotation[3], newRotation[4], newRotation[5]);
	rotation.ZAxis = vec3(newRotation[6], newRotation[7], newRotation[8]);
	return rotation;
}

void VisibleFrame::ProcessShadow(const vec3& light, const vec3& target, float radius, const std::vector<UActor*>* casterCandidates)
{
    ShadowView = true;
    static const bool defaultCasterScan = commandline->GetArgInt("","--shadow-caster-scan",1)!=0;
    static const bool defaultFastCull = commandline->GetArgInt("", "--shadow-frustum-cull", 1) != 0;
    IndependentShadowCasters = defaultCasterScan;
    Device = engine->render->Device;
    FrameCounter = engine->render->FrameCounter++;
    PortalDepth = 1; // all third-person geometry, without traversing portals
    ViewLocation = vec4(light, 1);
    ViewZone = FindZoneAt(light);
    auto rotation = Rotator::FromVector(target-light);
    ViewRotation = Coords::Rotation(rotation);
    Frame = {};
    Frame.X = Frame.Y = 1024;
    Frame.FX = Frame.FY = 1024;
    Frame.FX2 = Frame.FY2 = 512;
    Frame.FovAngle = 120;
    Frame.ObjectToWorld = mat4::identity();
    Frame.WorldToView = Coords::ViewToRenderDev().ToMatrix() * ViewRotation.Inverse().ToMatrix() * Coords::Location(light).ToMatrix();
    const float extent = std::tan(radians(60.0f)) * 2.0f;
    Frame.Projection = mat4::frustum(-extent, extent, -extent, extent, 2.0f, radius, handedness::left, clipzrange::zero_positive_w);
    // Shadow views have no CPU occlusion intervals. Conservative frustum tests
    // avoid rasterizing thousands of software spans; Vulkan still clips/tests
    // the submitted caster geometry. Retain the reference path for comparison.
    FastShadowCulling = defaultFastCull;
    if (FastShadowCulling) ShadowFrustum = FrustumPlanes(Frame.Projection * Frame.WorldToView);
    else Clipper.Setup(Frame.Projection * Frame.WorldToView, {}, vec4(0,0,0,1));
    // The light's frustum, not the player's visible set, supplies occluders.
    ProcessNode(&engine->Level->Model->Nodes[0]);
    // Moving actors may extend beyond their BSP node's static scenery bounds.
    // Test their own bounds independently of surface-subtree rejection.
    if(IndependentShadowCasters)
    {
        if (casterCandidates)
        {
            for (auto* actor : *casterCandidates)
            {
                VisibleActor visible; visible.Process(this, actor);
            }
        }
        else
        {
            for(auto* actor:engine->Level->Actors)if(actor && !actor->bDeleteMe() && !actor->bHidden()) {
                int draw=actor->DrawType();
                if(draw!=DT_Mesh && draw!=6 && draw!=DT_Brush)continue;
                VisibleActor visible;visible.Process(this,actor);
            }
        }
    }
}

void VisibleFrame::DrawShadow()
{
    DrawOpaqueNodes();
    DrawOpaqueActors();
}
