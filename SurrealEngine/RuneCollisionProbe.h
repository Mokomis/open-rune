#pragma once
#include "Engine.h"
#include "Package/Package.h"
#include "Package/PackageManager.h"
#include "Packages/Engine/Actors/Brush/UBrush.h"
#include "Packages/Engine/Resources/Level/ULevel.h"
#include "Packages/Engine/Resources/Level/UModel.h"
#include "Collision/BottomLevel/TraceRayModel.h"
#include <iostream>
#include <stdexcept>

inline void RunRuneCollisionProbe(Engine& game)
{
    ULevel level("RuneSurfaceTestLevel",nullptr,ObjectFlags::Transient);
    UModel world("RuneSurfaceTestWorld",nullptr,ObjectFlags::Transient);
    UModel brush("RuneSurfaceTestBrush",nullptr,ObjectFlags::Transient);
    level.Model=&world;world.Surfaces.resize(4);brush.Surfaces.resize(1);
    // The brush's index3 is deliberately outside its local surface table.
    // Its world surface is solid; unrelated local surface0 is nonsolid.
    world.Surfaces[3].PolyFlags=0;brush.Surfaces[0].PolyFlags=PF_NotSolid;
    brush.Points={vec3(0,-1,-1),vec3(0,1,-1),vec3(0,0,1)};
    brush.Vertices.resize(3);for(int i=0;i<3;i++) brush.Vertices[i].Vertex=i;
    brush.Nodes.resize(1);auto& node=brush.Nodes[0];node={};
    node.PlaneX=1;node.Front=-1;node.Back=-1;node.Plane=-1;node.NumVertices=3;node.VertPool=0;node.Surf=3;
    auto* actor=UObject::Cast<UBrush>(game.packages->GetTransientPackage()->NewObject("RuneSurfacePolyobj",
        game.packages->GetPackage("Engine")->GetClass("Polyobj"),ObjectFlags::Transient));
    actor->Brush()=&brush;actor->XLevel()=&level;
    struct Clear { UBrush* actor; ~Clear(){actor->Brush()=nullptr;actor->XLevel()=nullptr;} } clear{actor};
    auto query=[&]()
    {
        TraceRayModel trace;
        return std::pair<bool,bool>(!trace.Trace(actor,&brush,dvec3(-2,0,0),0,dvec3(1,0,0),4,false).empty(),
            trace.TraceAnyHit(actor,&brush,dvec3(-2,0,0),0,dvec3(1,0,0),4,true));
    };
    if(query()!=std::pair<bool,bool>(true,true)) throw std::runtime_error("Polyobj ray did not use solid world surface");
    world.Surfaces[3].PolyFlags=PF_NotSolid;
    if(query()!=std::pair<bool,bool>(false,false)) throw std::runtime_error("Polyobj ray ignored world nonsolid surface");
    std::cout<<"RUNE_POLYOBJ_WORLD_SURFACE_OK local_index_out_of_range=1 solid_ray=1 nonsolid_ray=1 lighting_anyhit=1\n";
}
