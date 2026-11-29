#pragma once
#include "RuneVisualEffects.h"
#include "RuneBreath.h"
#include "Engine.h"
#include "RenderDevice/RenderDevice.h"
#include "Packages/Engine/Resources/Level/ULevel.h"
#include "Packages/Engine/Resources/Level/UModel.h"
#include "Packages/Engine/Resources/Textures/UTexture.h"
#include "Packages/Engine/Actors/UActor.h"
#include "Packages/Engine/Actors/Pawn/UPawn.h"
#include <array>
#include <map>
#include <memory>

// Presentation only: never alter source palettes, authored emitters or gameplay RNG.
namespace RuneBloodPresentation {
// Shared deep crimson for living blood, and thick tar-black ichor for undead models.
inline constexpr float BloodRed=.34f, BloodGreen=.045f, BloodBlue=.028f;
inline constexpr float IchorRed=.022f, IchorGreen=.025f, IchorBlue=.032f;
inline vec3 BloodColor(){return vec3(BloodRed,BloodGreen,BloodBlue);}
inline vec3 IchorColor(){return vec3(IchorRed,IchorGreen,IchorBlue);}
inline bool RedEmitter(UActor* a) {
    return a && !a->IsA("SarkBloodMist") && !a->IsA("GreenBloodSpray") &&
        (a->IsA("BloodMist") || a->IsA("Blood") || a->IsA("BloodSpurt") ||
         a->IsA("DrippingBlood") || a->IsA("BloodDrips") || a->IsA("BloodUnderwater"));
}
inline TextureColor Crimson(TextureColor source) {
    // Original modulated blood has a neutral gray background. Convert its
    // absorption into coverage so overlapping clouds don't multiply to black.
    float density=std::clamp((128.f-std::min(source.G,source.B))/128.f,0.f,1.f);
    // Reject neutral gray border/mip texels, retaining the original silhouette.
    density*=std::clamp((int(source.R)-std::min(source.G,source.B))/12.f,0.f,1.f);
    float alpha=density*.88f;
    // Muted crimson: lower red intensity without reducing silhouette/coverage.
    float red=BloodRed+.065f*(1-density);
    return TextureColor(uint8_t(std::lround(red*alpha*255)),uint8_t(std::lround(BloodGreen*alpha*255)),
        uint8_t(std::lround(BloodBlue*alpha*255)),uint8_t(std::lround(alpha*255)));
}
inline TextureColor Ichor(TextureColor source, bool modulated=true) {
    // Thick opaque black ichor for undead NPCs and players: stronger coverage & tarry obsidian tone.
    float density=0.f;
    if(modulated) {
        density=std::clamp((128.f-std::min(source.G,source.B))/128.f,0.f,1.f);
        density*=std::clamp((int(source.R)-std::min(source.G,source.B))/10.f,0.f,1.f);
    } else {
        // Translucent/additive or alpha blood sprites have dark/black backgrounds and bright red droplets.
        float chroma=std::clamp((int(source.R)-std::min(source.G,source.B))/120.f,0.f,1.f);
        float luma=std::clamp(source.R/160.f,0.f,1.f);
        density=std::max(chroma, luma*(source.R>std::max(source.G,source.B)+4?1.f:0.f));
    }
    float thick=std::pow(density,.68f);
    float alpha=std::clamp(thick*.97f,0.f,.98f);
    return TextureColor(uint8_t(std::lround(IchorRed*alpha*255)),uint8_t(std::lround(IchorGreen*alpha*255)),
        uint8_t(std::lround(IchorBlue*alpha*255)),uint8_t(std::lround(alpha*255)));
}
struct Palette {std::array<TextureColor,256> colors;};
struct RgbaImage {std::vector<UnrealMipmap> mips;};
inline std::map<UTexture*,std::unique_ptr<Palette>> palettes, ichorModPalettes, ichorAlphaPalettes;
inline std::map<UTexture*,std::unique_ptr<RgbaImage>> ichorRgbaMod, ichorRgbaAlpha;
struct EmitterTag {UActor* actor=nullptr;bool ichor=false;};
inline std::map<int,EmitterTag> emitterIchorCache;
inline void ResetIchorCache(){emitterIchorCache.clear();}
inline bool IsIchorEmitter(UActor* actor) {
    if(!actor)return false;
    auto it=emitterIchorCache.find(actor->Index);
    if(it!=emitterIchorCache.end() && it->second.actor==actor)return it->second.ichor;
    bool ichor=false;
    if(RuneBreath::IchorUndead(actor->Owner()) || RuneBreath::IchorUndead(actor->Instigator())) {
        ichor=true;
    } else if(engine && engine->Level) {
        // Replicated multiplayer blood bursts may arrive without Owner; match the closest pawn/carcass.
        float bestDist=220.f*220.f;
        UActor* closest=nullptr;
        for(auto* other:engine->Level->Actors) {
            if(!other || other==actor || other->bDeleteMe() || other->bHidden())continue;
            if(!other->IsA("Pawn") && !other->IsA("Carcass"))continue;
            vec3 d=other->Location()-actor->Location();
            float d2=dot(d,d);
            if(d2<bestDist){bestDist=d2;closest=other;}
        }
        if(closest && RuneBreath::IchorUndead(closest))ichor=true;
    }
    if(emitterIchorCache.size()>256)emitterIchorCache.clear();
    if(dot(actor->Location(),actor->Location())>1.f || ichor)
        emitterIchorCache[actor->Index]={actor,ichor};
    return ichor;
}
inline bool Recolor(UActor* actor,TextureInfo& info,uint32_t& flags,int style) {
    if(!RedEmitter(actor))return false;
    const bool ichor=IsIchorEmitter(actor);
    if(!ichor) {
        if(!RuneVisualEffects::Enabled.load() || (!(flags&PF_Modulated) && style!=5) || !info.Palette || info.Format!=TextureFormat::P8)return false;
        auto found=palettes.find(info.Texture);
        if(found==palettes.end()) {
            if(palettes.size()>=64)return false;
            auto p=std::make_unique<Palette>();for(int i=0;i<256;i++) {
                auto src=info.Palette[i];
                if(flags&PF_Modulated)p->colors[i]=Crimson(src);
                else {
                    float shade=.29f+.10f*std::sqrt(src.R/255.f),a=.88f;
                    p->colors[i]=TextureColor(uint8_t(shade*a*255),uint8_t(BloodGreen*a*255),uint8_t(BloodBlue*a*255),uint8_t(a*255));
                }
            }
            if(flags&PF_Masked)p->colors[0]=TextureColor(0,0,0,0);
            found=palettes.emplace(info.Texture,std::move(p)).first;
        }
        info.CacheID=uint64_t(uintptr_t(found->second.get()));info.Palette=found->second->colors.data();
        flags=(flags&~(PF_Modulated|PF_Translucent|PF_Masked|PF_Occlude))|PF_Highlighted;
        return true;
    }
    // Undead black ichor: convert ALL blood particle styles (Modulated, Translucent, Masked, Alpha) and BOTH P8 & RGBA8 textures!
    const bool modulated=(flags&PF_Modulated)!=0;
    if(info.Format==TextureFormat::P8 && info.Palette) {
        auto& table=modulated?ichorModPalettes:ichorAlphaPalettes;
        auto found=table.find(info.Texture);
        if(found==table.end()) {
            if(table.size()>=64)return false;
            auto p=std::make_unique<Palette>();
            for(int i=0;i<256;i++) {
                auto src=info.Palette[i];
                if(style==5 && !modulated) {
                    float a=.96f;
                    p->colors[i]=TextureColor(uint8_t(IchorRed*a*255),uint8_t(IchorGreen*a*255),uint8_t(IchorBlue*a*255),uint8_t(a*255));
                } else {
                    p->colors[i]=Ichor(src, modulated);
                }
            }
            if((flags&PF_Masked) || style==5)p->colors[0]=TextureColor(0,0,0,0);
            found=table.emplace(info.Texture,std::move(p)).first;
        }
        info.CacheID=uint64_t(uintptr_t(found->second.get()));info.Palette=found->second->colors.data();
        flags=(flags&~(PF_Modulated|PF_Translucent|PF_Masked|PF_Occlude))|PF_Highlighted;
        return true;
    }
    if(info.Format==TextureFormat::RGBA8_ && info.Mips && info.NumMips>0) {
        auto& table=modulated?ichorRgbaMod:ichorRgbaAlpha;
        auto found=table.find(info.Texture);
        if(found==table.end()) {
            if(table.size()>=64)return false;
            auto img=std::make_unique<RgbaImage>();
            img->mips.resize(info.NumMips);
            for(int m=0;m<info.NumMips;++m) {
                img->mips[m]=info.Mips[m];
                auto& d=img->mips[m].Data;
                for(size_t k=0;k+3<d.size();k+=4) {
                    TextureColor src(d[k],d[k+1],d[k+2],d[k+3]);
                    TextureColor dst=Ichor(src, modulated);
                    if(!modulated && src.A<250) {
                        float a=(src.A/255.f)*.97f;
                        dst=TextureColor(uint8_t(IchorRed*a*255),uint8_t(IchorGreen*a*255),uint8_t(IchorBlue*a*255),uint8_t(a*255));
                    }
                    d[k]=dst.R;d[k+1]=dst.G;d[k+2]=dst.B;d[k+3]=dst.A;
                }
            }
            found=table.emplace(info.Texture,std::move(img)).first;
        }
        info.CacheID=uint64_t(uintptr_t(found->second.get()));
        info.Mips=found->second->mips.data();
        info.NumMips=int(found->second->mips.size());
        flags=(flags&~(PF_Modulated|PF_Translucent|PF_Masked|PF_Occlude))|PF_Highlighted;
        return true;
    }
    return false;
}
struct Wound {
    bool known=false;int health=0;double until=0,next=0,pending=0;
    bool Observe(int value,double now,bool redHit,bool reset=false) {
        if(reset || !known || (health<=0 && value>0)) {*this={};known=true;health=value;return false;}
        if(health>0 && health-value>=25)pending=now+.18;
        health=value;
        if(redHit && pending>now) {until=now+2.;next=now;pending=0;return true;}
        return false;
    }
    bool Emit(double now) {if(now>=until || now<next)return false;next=now+.12;return true;}
};
}
