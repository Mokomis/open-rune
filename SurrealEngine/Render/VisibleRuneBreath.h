#pragma once
#include "VisibleRuneEffects.h"
#include "RuneBreath.h"
#include "RuneSnow.h"
#include "Packages/Engine/Actors/Pawn/UPawn.h"
#include "Packages/Engine/Resources/Level/ULevel.h"
#include "Packages/Engine/Resources/Mesh/USkelModel.h"
#include "Utils/CommandLine.h"
#include "Utils/Logger.h"
#include <map>
#include <set>

namespace RuneBreathPresentation {
struct Emitter {double next=0;int remaining=0;uint32_t seed=0;};
struct Puff {UPawn* owner;vec3 origin,velocity;double born;float scale;};
inline ULevel* level=nullptr;inline double lastTime=0;inline unsigned frames=0,emitted=0;
inline std::map<UPawn*,Emitter> emitters;
inline std::vector<Puff> puffs;
inline void Draw(VisibleFrame* frame) {
    if(frame->ShadowView || frame->PortalDepth || frame->MirrorFlag || !engine->LaunchInfo.IsRune())return;
    const double now=engine->TotalTime;
    if(level!=engine->Level || now<lastTime){level=engine->Level;emitters.clear();puffs.clear();frames=emitted=0;}
    lastTime=now;
    if(!RuneBreath::Enabled.load() || !RuneVisualEffects::Enabled.load()){emitters.clear();puffs.clear();return;}
    const auto eye=frame->ViewLocation.xyz();const float tanX=std::tan(frame->Frame.FovAngle*.00872664626f),tanY=tanX*frame->Frame.FY/frame->Frame.FX;
    std::vector<std::pair<float,UPawn*>> candidates;
    for(auto* actor:engine->Level->Actors)if(auto* p=UObject::TryCast<UPawn>(actor);RuneBreath::Eligible(p)) {
        auto d=p->Location()+vec3(0,0,p->CollisionHeight()*.5f)-eye;float z=dot(d,frame->ViewRotation.XAxis),distance=length(d);
        if(distance>1100 || z<15 || std::abs(dot(d,frame->ViewRotation.YAxis))>z*tanX+60 || std::abs(dot(d,frame->ViewRotation.ZAxis))>z*tanY+60)continue;
        candidates.emplace_back(distance,p);
    }
    std::sort(candidates.begin(),candidates.end(),[](auto a,auto b){return a.first<b.first;});if(candidates.size()>32)candidates.resize(32);
    std::set<UPawn*> visible;for(auto [distance,p]:candidates)visible.insert(p);
    std::erase_if(emitters,[&](const auto& e){return !visible.contains(e.first);});
    std::erase_if(puffs,[&](const Puff& p){return !visible.contains(p.owner)||now-p.born>1.05||now<p.born;});
    for(auto [distance,p]:candidates) {
        auto it=emitters.find(p);
        if(it==emitters.end()) {
            uint32_t seed=2166136261u;for(unsigned char c:p->Name.ToString())seed=(seed^c)*16777619u;
            it=emitters.emplace(p,Emitter{now+RuneSnow::Unit(seed)*1.4,0,seed}).first;
        }
        auto& e=it->second;if(now<e.next)continue;
        if(e.remaining==0)e.remaining=3;
        vec3 mouth,forward;
        if(puffs.size()<192 && RuneBreath::Mouth(p,mouth,forward) && RuneBreath::Outside(mouth)) {
            auto inherited=p->Velocity();float speed=length(inherited);if(speed>60)inherited*=60.f/speed;
            float scale=std::clamp(p->DrawScale(),.5f,2.f);
            vec3 side(-forward.y,forward.x,0);
            float jitter=(RuneSnow::Unit(e.seed+emitted*17u)-.5f)*3.5f;
            puffs.push_back({p,mouth,forward*(14.f*scale)+side*(jitter*scale)+vec3(0,0,7.5f*scale)+inherited*.15f,now,scale});++emitted;
            if(commandline->HasArg("","--trace-rune-breath"))LogMessage("RUNE_BREATH_EMIT actor="+p->Class->Name.ToString()+" x="+std::to_string(mouth.x)+" y="+std::to_string(mouth.y)+" z="+std::to_string(mouth.z));
        }
        --e.remaining;e.next=now+(e.remaining?.11:2.5+RuneSnow::Unit(e.seed+emitted)*0.9);
    }
    auto texture=RuneEffects::Texture(0,false);int drawn=0;
    for(const auto& puff:puffs) {
        if(drawn>=96 || frame->EffectQuadBudget<=0)break;
        float age=float(now-puff.born),u=std::clamp(age/1.05f,0.f,1.f);
        auto at=puff.origin+puff.velocity*age+vec3(0,0,5.5f*puff.scale*age*age);
        auto d=at-eye;float z=dot(d,frame->ViewRotation.XAxis);if(z<16 || !RuneBreath::Outside(at))continue;
        float closeSoft=std::clamp((z-16.f)/40.f,0.55f,1.f);
        float fade=std::clamp(age/.12f,0.f,1.f)*std::pow(1-u,1.35f)*std::clamp((1100-length(d))/250.f,0.f,1.f)*closeSoft;
        float radius=(2.1f+u*6.8f)*puff.scale;
        RuneEffects::Quad(frame,texture,at,frame->ViewRotation.YAxis*radius,frame->ViewRotation.ZAxis*(radius*.88f),vec3(.88f,.94f,1.f),.27f*fade,PF_Highlighted|PF_Unlit);++drawn;
    }
    if(commandline->HasArg("","--trace-rune-breath") && ++frames%120==0)LogMessage("RUNE_BREATH_FRAME eligible="+std::to_string(candidates.size())+" emitted="+std::to_string(emitted)+" drawn="+std::to_string(drawn)+" active="+std::to_string(puffs.size()));

    // Haunting sunken white eye pinpoints for living undead pawns.
    static std::map<const USkelModel*,std::pair<int,mat3>> undeadHeadRest;
    for(auto* actor:engine->Level->Actors) {
        if(frame->EffectQuadBudget<6)break;
        auto* p=UObject::TryCast<UPawn>(actor);
        if(!p || p->bDeleteMe() || p->bHidden() || p->Health()<=0 || p->XLevel()!=engine->Level || !RuneBreath::Undead(p))continue;
        if(p->HasProperty("BodyPartHealth") && static_cast<int*>(p->GetProperty("BodyPartHealth"))[5]<=0)continue;
        auto* m=UObject::TryCast<USkelModel>(GetRuneDisplayMesh(p));
        if(!m)continue;
        auto approx=p->Location()+vec3(0,0,p->CollisionHeight()*.6f)-eye;
        float dist=length(approx),z=dot(approx,frame->ViewRotation.XAxis);
        if(dist>1500.f || z<10.f || std::abs(dot(approx,frame->ViewRotation.YAxis))>z*tanX+48.f || std::abs(dot(approx,frame->ViewRotation.ZAxis))>z*tanY+48.f)continue;
        auto it=undeadHeadRest.find(m);
        if(it==undeadHeadRest.end()) {
            int h=-1;
            for(size_t j=0;j<m->Joints.size();++j)if(m->Joints[j].Name=="head"||m->Joints[j].Name=="Head"){h=int(j);break;}
            mat3 invRest=mat3::identity();
            if(h>=0 && !m->Sequences.empty()) {
                auto rest=m->JointMatrices(m->DecodeFrame(0,0));
                if(size_t(h)<rest.size())invRest=mat3::inverse(mat3(rest[h]));
            }
            it=undeadHeadRest.emplace(m,std::make_pair(h,invRest)).first;
        }
        int head=it->second.first;
        if(head<0)continue;
        auto bones=m->ActorJointMatrices(p);
        if(size_t(head)>=bones.size())continue;
        const float scale=std::clamp(p->DrawScale(),.25f,4.f);
        mat4 headWorld=GetRuneMeshToWorld(p)*bones[head];
        vec3 headCenter=(headWorld*vec4(0,0,0,1)).xyz();
        mat3 headDelta=mat3(bones[head])*it->second.second;
        mat3 meshBasis=mat3(Coords::Rotation(m->RotationOffset).ToMatrix());
        mat3 actorRot=mat3(Coords::Rotation(p->Rotation()).ToMatrix());
        mat3 worldHeadRot=actorRot*meshBasis*headDelta*mat3::inverse(meshBasis);
        vec3 headFwd=normalize(worldHeadRot*vec3(1,0,0));
        vec3 headRight=normalize(worldHeadRot*vec3(0,1,0));
        vec3 headUp=normalize(worldHeadRot*vec3(0,0,1));
        uint32_t seed=2166136261u;for(unsigned char c:p->Name.ToString())seed=(seed^c)*16777619u;
        float seedF=float(seed&1023u)*.017f;
        float pulse=0.88f+0.12f*std::sin(float(now)*2.4f+seedF)*std::sin(float(now)*6.1f+seedF*1.9f);
        float distFade=std::clamp((1500.f-dist)/300.f,0.f,1.f);
        for(float side:{-1.f,1.f}) {
            vec3 socketPos=headCenter+headFwd*(4.1f*scale)+headUp*(2.6f*scale)+headRight*(side*1.85f*scale);
            vec3 toCam=normalize(eye-socketPos);
            // Narrow socket cone biased outward from the nose bridge and tucked under the brow
            // so each eye vanishes naturally behind the skull ridge in profile.
            vec3 socketAxis=normalize(headFwd+headRight*(side*0.24f)-headUp*0.08f);
            float coneDot=dot(toCam,socketAxis);
            float u=std::clamp((coneDot-0.34f)/0.38f,0.f,1.f);
            float vis=u*u*(3.f-2.f*u);
            if(vis<=0.01f)continue;
            float alpha=vis*pulse*distFade;
            vec3 at=socketPos+toCam*(1.15f*scale);
            float haloR=2.5f*scale,coreR=0.92f*scale;
            RuneEffects::Quad(frame,texture,at,frame->ViewRotation.YAxis*haloR,frame->ViewRotation.ZAxis*haloR,vec3(0.68f,0.86f,1.0f),0.45f*alpha,PF_Translucent|PF_Unlit);
            RuneEffects::Quad(frame,texture,at,frame->ViewRotation.YAxis*coreR,frame->ViewRotation.ZAxis*coreR,vec3(1.0f,1.0f,1.0f),1.0f*alpha,PF_Translucent|PF_Unlit);
            RuneEffects::Quad(frame,texture,at,frame->ViewRotation.YAxis*(coreR*0.65f),frame->ViewRotation.ZAxis*(coreR*0.65f),vec3(1.0f,1.0f,1.0f),1.0f*alpha,PF_Translucent|PF_Unlit);
        }
    }
}
}
