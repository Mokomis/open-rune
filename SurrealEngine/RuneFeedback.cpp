#include "Precomp.h"
#include "RuneFeedback.h"
#include "RunePhysics.h"
#include "RuneLeg.h"
#include "RuneSpider.h"
#include "RuneBash.h"
#include "Engine.h"
#include "Packages/Engine/UViewport.h"
#include "Packages/Engine/Actors/Pawn/UPlayerPawn.h"
#include "Packages/Core/UFunction.h"
#include "VM/ExpressionValue.h"
#include "Utils/Logger.h"
#include "Utils/CommandLine.h"
#include "Render/VisibleRuneClash.h"
#include "Render/VisibleRuneAtmosphere.h"
#ifdef OPENRUNE_ENABLE_NETWORK
#include "RuneNetwork.h"
#endif
#include <exception>
#include <cmath>

namespace RuneFeedback {
namespace {
thread_local int damageDepth=0;
float hitstopRemaining=0.0f;
float shakeAmplitude=0.0f;
float shakePhase=0.0f;
double lastBlockPressTime=-10.0;
double riposteUntil=-10.0;
UPlayerPawn* Local() {return engine&&engine->LaunchInfo.IsRune()&&engine->viewport?engine->viewport->Actor():nullptr;}
bool IsLocal(UObject* obj) {return obj&&obj==Local();}
}
void OnBlockPressed(UPawn* player) {
    if (engine && IsLocal(player))
        lastBlockPressTime = engine->TotalTime;
}
float HitstopScale(float realDt) {
    static const bool enabled = commandline->GetArgInt("", "--combat-hitstop", 1) != 0;
    if (!enabled || CombatImpactMode.load() < 2 || !engine || engine->NetworkClient || engine->NetworkAuthority || hitstopRemaining <= 0.0f)
        return 1.0f;
    hitstopRemaining = std::max(0.0f, hitstopRemaining - std::clamp(realDt, 0.0f, 0.05f));
    return 0.08f;
}
void ApplyCameraShake(float realDt, vec3& camLoc, Rotator& camRot) {
    static const bool enabled = commandline->GetArgInt("", "--combat-shake", 1) != 0;
    if (!enabled || CombatImpactMode.load() < 1 || shakeAmplitude <= 0.005f) { shakeAmplitude = 0.0f; return; }
    float dt = std::clamp(realDt, 0.0f, 0.05f);
    shakePhase += dt * 62.0f;
    float s1 = std::sin(shakePhase);
    float s2 = std::cos(shakePhase * 1.37f);
    float offset = shakeAmplitude * 2.8f;
    camLoc.z += s1 * offset;
    camRot.Pitch += int(s1 * shakeAmplitude * 165.0f);
    camRot.Roll += int(s2 * shakeAmplitude * 210.0f);
    shakeAmplitude *= std::exp(-dt * 16.0f);
}
void Emit(GameFeedback::Event event,float strength) {
    float clamped = std::clamp(strength, 0.0f, 1.0f);
    if (event == GameFeedback::Event::WeaponHit) {
        hitstopRemaining = std::max(hitstopRemaining, 0.026f + clamped * 0.022f);
        shakeAmplitude = std::min(1.0f, std::max(shakeAmplitude, 0.35f + clamped * 0.55f));
    } else if (event == GameFeedback::Event::Bash || event == GameFeedback::Event::Kick) {
        hitstopRemaining = std::max(hitstopRemaining, 0.032f + clamped * 0.018f);
        shakeAmplitude = std::min(1.0f, std::max(shakeAmplitude, 0.45f + clamped * 0.50f));
    } else if (event == GameFeedback::Event::ShieldBlock) {
        hitstopRemaining = std::max(hitstopRemaining, 0.022f);
        shakeAmplitude = std::min(1.0f, std::max(shakeAmplitude, 0.30f + clamped * 0.35f));
    } else if (event == GameFeedback::Event::Damage) {
        shakeAmplitude = std::min(1.0f, std::max(shakeAmplitude, 0.40f + clamped * 0.55f));
    } else if (event == GameFeedback::Event::Landing && clamped > 0.35f) {
        shakeAmplitude = std::min(1.0f, std::max(shakeAmplitude, clamped * 0.35f));
    }
    if(GameFeedback::Emit(event,strength)&&Trace.load())
        LogMessage("RUNE_FEEDBACK event="+std::to_string(int(event))+" strength="+std::to_string(strength));
}
void Impact(UPawn* attacker,UPawn* target,bool blocked,bool bash) {
    if(IsLocal(target)) {
        if(blocked)RuneFeedback::Emit(GameFeedback::Event::ShieldBlock,.65f);
        // Unblocked incoming damage is measured by the script completion hook.
    } else if(IsLocal(attacker))RuneFeedback::Emit(bash?GameFeedback::Event::Bash:GameFeedback::Event::Kick,blocked?.35f:1.0f);
#ifdef OPENRUNE_ENABLE_NETWORK
    if (engine && engine->NetworkCombatAuthority)
        engine->NetworkCombatAuthority->recordCombat(attacker,target,bash,blocked,bash && target->RuneBashPhase==2);
#endif
}
void Landed(UActor* actor,float downwardSpeed) {
    if(IsLocal(actor)&&downwardSpeed>450) {
        float strength = std::clamp((downwardSpeed-450)/650,.15f,1.0f);
        if (engine) {
            bool inWater = actor->Region().Zone && actor->Region().Zone->bWaterZone();
            RuneAtmospherePresentation::OnLanded(actor->Location() - vec3(0,0,actor->CollisionHeight()*0.85f), strength, inWater, engine->TotalTime);
        }
        RuneFeedback::Emit(GameFeedback::Event::Landing,strength);
    }
}
ScriptScope::ScriptScope(UFunction* fn,UObject* obj,const ArrayView<ExpressionValue>& args) {
    bool observeNetwork=false;
#ifdef OPENRUNE_ENABLE_NETWORK
    observeNetwork=engine && engine->NetworkCombatAuthority;
#endif
    if(!observeNetwork && !RuneLeg::Observing() && !RuneSpider::Busy(UObject::TryCast<UActor>(obj)) && RunePhysics::RequestedMode.load()==0 && (!GameFeedback::Enabled.load()||!Local()))return;
    static const NameString joint="JointDamaged",acquire="AcquireInventory",add="AddInventory";
    if(fn->Name!=joint&&fn->Name!=acquire&&fn->Name!=add)return;
    actor=UObject::TryCast<UActor>(obj);if(!actor)return;
    exceptions=std::uncaught_exceptions();
    if(fn->Name==joint&&args.size()>=2) {
        kind=1;outer=damageDepth++==0;
        if(!outer)return;
        if(args.size()>=6){hit=args[2].ToVector();momentum=args[3].ToVector();hitJoint=args[5].ToInt();}
        damage=args[0].ToInt();instigator=UObject::TryCast<UPawn>(args[1].ToObject());
        if(auto* pawn=UObject::TryCast<UPawn>(actor))health=pawn->Health();
#ifdef OPENRUNE_ENABLE_NETWORK
        if(observeNetwork && instigator) {
            auto* target=UObject::TryCast<UPawn>(actor->IsA("Shield")?actor->Owner():actor);
            if(target && target!=instigator)engine->NetworkCombatAuthority->prepareCombat(instigator,target);
        }
#endif
    } else if(IsLocal(actor)&&args.size()>=1) {
        item=UObject::TryCast<UActor>(args[0].ToObject());
        if(item) {
            if(fn->Name==acquire&&item!=actor->GetUObject("Weapon")&&item!=actor->GetUObject("Shield"))kind=3;
            else if(fn->Name==add&&item->Owner()!=actor)kind=2;
        }
    }
}
ScriptScope::~ScriptScope() {
    if(kind==1)--damageDepth;
    if(!kind||std::uncaught_exceptions()!=exceptions)return;
    if(kind>=2) {
        bool acquired=item&&!item->bDeleteMe()&&(kind==2?item->Owner()==actor:
            item==actor->GetUObject("Weapon")||item==actor->GetUObject("Shield"));
        if(acquired)RuneFeedback::Emit(GameFeedback::Event::Pickup,1);
        return;
    }
    if(!outer||damage<=0)return;
    if(auto* pawn=UObject::TryCast<UPawn>(actor);pawn && pawn->Health()>0 && pawn->Health()<health)
    {
        RuneSpider::Damaged(pawn);
        RuneLeg::AfterDamage(pawn,instigator,damage,health,hitJoint);
        RunePhysics::React(pawn,hit,momentum,hitJoint);
        RuneBash::DamageReaction(pawn,instigator,health-pawn->Health());
    }
#ifdef OPENRUNE_ENABLE_NETWORK
    if(engine && engine->NetworkCombatAuthority && instigator && !instigator->RuneKickActive && instigator->RuneBashPhase!=1) {
        auto* target=UObject::TryCast<UPawn>(actor->IsA("Shield")?actor->Owner():actor);
        if(target && target!=instigator && (actor->IsA("Shield") || target->Health()<health))
            engine->NetworkCombatAuthority->recordWeapon(instigator,target,actor->IsA("Shield"));
    }
#endif
    if(IsLocal(actor)) {
        int lost=health-Local()->Health();
        if(lost>0)RuneFeedback::Emit(GameFeedback::Event::Damage,std::clamp(lost/45.0f,.25f,1.0f));
    } else if(actor->IsA("Shield")&&IsLocal(actor->Owner())) {
        static const bool parryEnabled = commandline->GetArgInt("", "--combat-parry", 1) != 0;
        const bool isParry = parryEnabled && ParryEnabled.load() && engine && !engine->NetworkClient && !engine->NetworkAuthority &&
            (engine->TotalTime - lastBlockPressTime) <= 0.26;
        vec3 sparkPos = dot(hit, hit) > 1.0f ? hit : (actor->Location() + vec3(0, 0, 12));
        if (isParry) {
            RuneClashPresentation::Record(sparkPos, 2, engine->TotalTime);
            riposteUntil = engine->TotalTime + 1.6;
            if (instigator && !instigator->bDeleteMe()) {
                vec3 away = instigator->Location() - Local()->Location();
                away.z = 0.0f;
                float len = length(away);
                if (len > 1.0f) instigator->Velocity() += (away / len) * 260.0f + vec3(0.0f, 0.0f, 80.0f);
            }
            RuneFeedback::Emit(GameFeedback::Event::Bash, 0.95f);
        } else {
            if (engine) RuneClashPresentation::Record(sparkPos, 1, engine->TotalTime);
            RuneFeedback::Emit(GameFeedback::Event::ShieldBlock, 1);
        }
    }
    else if(IsLocal(instigator)&&actor!=instigator) {
        // Kick/bash resolve their own impact type after the damage script.
        if(instigator->RuneKickActive||instigator->RuneBashPhase==1)return;
        vec3 sparkPos = dot(hit, hit) > 1.0f ? hit : (actor->Location() + vec3(0, 0, 12));
        bool riposte = engine && engine->TotalTime <= riposteUntil;
        if (riposte) {
            riposteUntil = -10.0;
            RuneClashPresentation::Record(sparkPos, 2, engine->TotalTime);
            if (auto* targetPawn = UObject::TryCast<UPawn>(actor); targetPawn && !targetPawn->bDeleteMe()) {
                vec3 away = targetPawn->Location() - instigator->Location();
                away.z = 0.0f;
                float len = length(away);
                if (len > 1.0f) targetPawn->Velocity() += (away / len) * 220.0f + vec3(0.0f, 0.0f, 65.0f);
            }
            RuneFeedback::Emit(GameFeedback::Event::WeaponHit, 1.0f);
        } else {
            if (engine) RuneClashPresentation::Record(sparkPos, 0, engine->TotalTime);
            RuneFeedback::Emit(GameFeedback::Event::WeaponHit,std::clamp(damage/50.0f,.25f,1.0f));
        }
    }
}
}
