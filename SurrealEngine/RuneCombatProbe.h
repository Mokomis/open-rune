#pragma once

#include "Engine.h"
#include "Packages/Engine/UViewport.h"
#include "Packages/Engine/Actors/Pawn/UPlayerPawn.h"
#include "Packages/Engine/Resources/Level/ULevel.h"
#include "VM/ScriptCall.h"
#include "Utils/CommandLine.h"

// Opt-in fixtures invoke the original scripts. They never alter normal combat.
class RuneCombatProbe
{
public:
    void Tick(Engine& game, int frame, UPawn* enemy)
    {
        auto* player=game.viewport->Actor();
        if (!game.LaunchInfo.IsRune() || !player) return;
        if(commandline->HasArg("", "--probe-endurance") && enemy)
        {
            if(!enduranceStarted) {
                playerStartHealth=player->Health(); enemyStartHealth=enemy->Health(); enduranceStarted=true;
                LogMessage("RUNE_ENDURANCE_BEGIN synthetic=1 health_and_durability_replenished=1");
            }
            if(player->Health()<=0 || enemy->Health()<=0) Exception::Throw("Endurance fixture died; measurement is not active combat");
            playerDamage+=std::max(0,playerStartHealth-player->Health());
            enemyDamage+=std::max(0,enemyStartHealth-enemy->Health());
            player->Health()=playerStartHealth; enemy->Health()=enemyStartHealth;
            for(auto* pawn:{static_cast<UPawn*>(player),enemy}) {
                auto* parts=static_cast<int*>(pawn->GetProperty("BodyPartHealth"));
                for(int i=0;i<15;i++) parts[i]=10000;
            }
            if(auto* shield=player->GetUObject("Shield")) shield->SetInt("Health",70);
            if(frame%600==0) LogMessage("RUNE_ENDURANCE_ACTIVE frame="+std::to_string(frame)+" player_damage="+std::to_string(playerDamage)+" enemy_damage="+std::to_string(enemyDamage));
        }
        int joint=commandline->GetArgInt("", "--probe-limb-joint", -1);
        if (joint>=0 && frame==150)
        {
            if (!enemy || joint>=50) Exception::Throw("Limb probe requires a live enemy and valid joint");
            int part=CallEvent(enemy,"BodyPartForJoint",{ExpressionValue::IntValue(joint)}).ToInt();
            auto* health=static_cast<int*>(enemy->GetProperty("BodyPartHealth"));
            if (part<0 || part>=15 || !CallEvent(enemy,"BodyPartSeverable",{ExpressionValue::IntValue(part)}).ToBool())
                Exception::Throw("Limb probe joint is not severable");
            int before=health[part];
            auto* limbClass=CallEvent(enemy,"SeveredLimbClass",{ExpressionValue::IntValue(part)}).ToObject();
            if(!limbClass) Exception::Throw("Enemy has no severed limb class");
            size_t actorsBefore=game.Level->Actors.size();
            CallEvent(enemy,"JointDamaged",{ExpressionValue::IntValue(80),ExpressionValue::ObjectValue(player),
                ExpressionValue::VectorValue(enemy->Location()),ExpressionValue::VectorValue(vec3(100,0,100)),
                ExpressionValue::NameValue("sever"),ExpressionValue::IntValue(joint)});
            int spawned=0;
            for(size_t i=actorsBefore;i<game.Level->Actors.size();++i)
                if(auto* a=game.Level->Actors[i]; a && a->Class==limbClass) {
                    spawned++; LogMessage("RUNE_LIMB_SPAWN class="+a->Class->Name.ToString()+" state="+a->GetStateName().ToString());
                }
            auto* flags=static_cast<uint8_t*>(enemy->GetProperty("JointFlags"));
            LogMessage("RUNE_LIMB_RESULT joint="+std::to_string(joint)+" part="+std::to_string(part)+" before="+std::to_string(before)+
                " after="+std::to_string(health[part])+" flags="+std::to_string(flags[joint])+" spawned="+std::to_string(spawned));
            if(before<=0 || health[part]>0 || spawned!=1 || (flags[joint]&0x10)) Exception::Throw("Limb severing did not remove collision and spawn the detached part");
            auto* groups=static_cast<int*>(enemy->GetProperty("SkelGroupFlags"));
            bool warrior=enemy->IsA("GoblinWarrior");
            int hidden=warrior?(joint==9?1:joint==15?10:11):(joint==9?2:joint==15?12:1);
            int cap=warrior?(joint==9?7:joint==15?8:4):(joint==9?9:joint==15?10:5);
            if(!(groups[hidden]&1) || (groups[cap]&1) || (joint==20 && !(groups[warrior?12:6]&1)))
                Exception::Throw("Severed body geometry or gore cap visibility is wrong");
            if(joint==15 && enemy->GetUObject("Weapon")) Exception::Throw("Severed weapon arm retained equipped weapon");
            LogMessage("RUNE_LIMB_OK joint="+std::to_string(joint)+" geometry_hidden=1 cap_visible=1 collision_removed=1");
        }
        std::string action=commandline->GetArg("", "--probe-weapon", "");
        if(action.empty()) return;
        bool touch=commandline->HasArg("", "--probe-weapon-touch");
        if(frame==100)
        {
            weapon=UObject::TryCast<UActor>(player->GetUObject("Weapon"));
            if(!weapon) Exception::Throw("Weapon probe requires an equipped weapon");
            start=weapon->Location();
            if(action=="throw") { if(!touch) game.OnWindowKeyDown(EInputKey::IK_Q); }
            else if(action=="drop") CallEvent(player,"DropWeapon");
            else Exception::Throw("Unknown weapon probe action");
            LogMessage("RUNE_WEAPON_BEGIN action="+action+" class="+weapon->Class->Name.ToString());
        }
        if(frame==108 && action=="throw" && !touch) game.OnWindowKeyUp(EInputKey::IK_Q);
        if(weapon && frame%60==0)
        {
            LogMessage("RUNE_WEAPON_STATE frame="+std::to_string(frame)+" state="+weapon->GetStateName().ToString()+
                " carried="+std::to_string((bool)weapon->bCarriedItem())+" attached="+std::to_string(weapon->GetUObject("AttachParent")!=nullptr)+
                " physics="+std::to_string(weapon->Physics())+" distance="+std::to_string(length(weapon->Location()-start))+
                " equipped="+std::to_string(player->GetUObject("Weapon")!=nullptr));
            moved=std::max(moved,length(weapon->Location()-start));
        }
        if(frame==(touch?900:420))
        {
            if(!weapon || weapon->bDeleteMe() || weapon->bCarriedItem() || weapon->GetUObject("AttachParent") || moved<10)
                Exception::Throw("Weapon did not detach and move through world physics");
            // Position the pickup fixture beside the landed item; Use/animation
            // still performs the actual pickup, respecting the normal rules.
            player->SetLocation(weapon->Location()+vec3(0,0,45));
            player->Velocity()=vec3(0);
        }
        if(frame==(touch?1100:600)) {
            if(touch) LogMessage("RUNE_WEAPON_TOUCH_READY");
            else game.OnWindowKeyDown(EInputKey::IK_LControl);
        }
        if(frame==608 && !touch) game.OnWindowKeyUp(EInputKey::IK_LControl);
        if(frame==(touch?2200:900))
        {
            auto* equipped=UObject::TryCast<UActor>(player->GetUObject("Weapon"));
            if(!equipped || !equipped->bCarriedItem() || equipped->GetUObject("AttachParent")!=player)
                Exception::Throw("Use did not reacquire and attach the dropped/thrown weapon");
            LogMessage("RUNE_WEAPON_OK action="+action+" moved="+std::to_string(moved)+" picked_up=1 attached=1 touch="+std::to_string(touch));
        }
        if(touch && frame==2400)
        {
            player->Health()=50;
            auto* food=player->Spawn(game.packages->FindClass("RuneI.HealthFruit1"),{},{},player->Location()+vec3(20,0,-35),Rotator(0,0,0));
            if(!food) Exception::Throw("Could not spawn food touch fixture");
            LogMessage("RUNE_FOOD_TOUCH_BEGIN health=50 class=HealthFruit1");
        }
        if(touch && frame==2600)
        {
            if(player->Health()!=50) Exception::Throw("Food fixture must wait for touch Use");
            LogMessage("RUNE_FOOD_TOUCH_READY");
        }
        if(touch && frame==3400)
        {
            if(player->Health()<=50) Exception::Throw("Touch Use did not consume food");
            LogMessage("RUNE_FOOD_TOUCH_OK health_before=50 health_after="+std::to_string(player->Health()));
        }
    }
private:
    UActor* weapon=nullptr;
    vec3 start{0.0f};
    float moved=0;
    bool enduranceStarted=false;
    int playerStartHealth=0,enemyStartHealth=0,playerDamage=0,enemyDamage=0;
};
