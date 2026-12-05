#pragma once
#include "GameFeedback.h"
#include "Math/vec.h"
#include "Math/rotator.h"
class UObject;
class UActor;
class UPawn;
class UFunction;
class ExpressionValue;
template<class T> class ArrayView;
namespace RuneFeedback {
inline std::atomic<bool> Trace{false};
inline std::atomic<int> CombatImpactMode{2}; // 0=Off, 1=Shake only, 2=Full (hitstop + shake)
inline std::atomic<bool> ParryEnabled{true};
void Emit(GameFeedback::Event event,float strength);
void Impact(UPawn* attacker,UPawn* target,bool blocked,bool bash);
void Landed(UActor* actor,float downwardSpeed);
void OnBlockPressed(UPawn* player);
float HitstopScale(float realDt);
void ApplyCameraShake(float realDt,vec3& camLoc,Rotator& camRot);
// Observe completion of original script calls; never replace their results.
struct ScriptScope {
    ScriptScope(UFunction* fn,UObject* obj,const ArrayView<ExpressionValue>& args);
    ~ScriptScope();
    UActor* actor=nullptr;
    UActor* item=nullptr;
    UPawn* instigator=nullptr;
    int kind=0,health=0,damage=0,exceptions=0;
    bool outer=false;
    vec3 hit{0},momentum{0};int hitJoint=-1;
};
}
