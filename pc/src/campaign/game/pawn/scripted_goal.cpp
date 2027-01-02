// scripted_goal.cpp -- how AEPawn gets a goal from outside

#include "audio_views.h"
#include "../ai/ai_controller_move_views.h"
#include "echelon_pawn_views.h"
#include "ai_pawn.h"
#include "../../actor/info_points.h"
#include "../../actor/level_infos.h"
#include "../../actor/volumes.h"
#include "../../engine/engine.h"
#include "../../engine/editor_globals.h"
#include "../../engine/game_info_class.h"
#include "../../level/level.h"
#include "../../level/model.h"
#include "../../level/primitive.h"
#include "../../materials/material.h"
#include "../../math/app_math.h"
#include "../../mesh/skeletal_mesh.h"
#include "../../mesh/static_mesh.h"
#include "../../navigation/nav_mesh.h"
#include "../../object/class.h"
#include "../../particles/emitter.h"
#include "../../script/script_params.h"
#include "../../sound/audio_subsystem.h"
#include "../../sound/sound.h"
#include "../mission/echelon_game_info.h"
#include "../mission/echelon_level_info.h"
#include "../objects/flash_light.h"
#include "../objects/gameplay_object.h"
#include "../objects/weapon.h"
#include "../player/echelon_player_controller.h"
#include "../ai/ai_manager.h"
#include "../ai/goal.h"
#include "../ai/pattern.h"
#include "mesh_step_views.h"
#include "special_tick_view.h"
#include "pawn_helper_views.h"
#include "../ai/emotion.h"
#include "../mission/inventory.h"

// AEPawn::AddGoal (0x2830a0) -- virtual function 181: gives the character a goal and wakes it up in its place.
// The name is invented.
void AEPawn::AddGoal(BYTE GoalType, AActor *Target, FName Tag, FName Anim, AActor *Focus, ANavMeshActor *NavMesh,
                     FName SubNavMesh, BITFIELD bWake, BYTE WaitFlag)
{
    AEAIController *AI = (AEAIController *)Controller;
    if (bIsPlayerPawn || !AI) {
        return;
    }
    if (NavMesh) {
        if (!AI->CurrentNavMesh || NavMesh != ((FNavMeshOwnerPart *)AI->CurrentNavMesh)->Owner) {
            PendingNavMesh = NavMesh;
        }
        if (SubNavMesh != AI->CurrentSubNavMesh) {
            PendingSubNavMesh = SubNavMesh;
        }
    }
    UEGoal *Goal = new(GetOuter()) UEGoal(XLevel);
    Goal->eType = GoalType;
    Goal->Priority = 0;
    Goal->Target = Target;
    Goal->Tag = Tag;
    Goal->WaitFlag = WaitFlag;
    if (Focus) {
        Goal->Focus = Focus->Location;
    } else {
        Goal->Focus = GDefaultVector;
    }
    Goal->IndexB = -1;
    Goal->Anim = Anim;
    DropAttachedItems(0);
    AI->AddGoal(Goal, 1);
    UBOOL bAsleep = bDisableAI && IsReallyDisable();
    if ((bWake & 1) && bAsleep && Target) {
        bGhost = 0;
        AI->GoalList->ResetList(1);
        SetLocation(Target->Location, 0);
        if (PendingNavMesh && ((FNavMeshActorPart *)PendingNavMesh)->NavMesh) {
            INT Triangle = -1;
            FVector Point;
            ((FNavMeshActorPart *)PendingNavMesh)->NavMesh->FindTriangle(NAME_None, Location, Triangle, Point, -1, 1, 0, 0, 0x1001);
            if (Triangle >= 0) {
                AI->CurrentNavIndex = Triangle;
                AI->CurrentNavMesh = ((FNavMeshActorPart *)PendingNavMesh)->NavMesh;
                PendingNavMesh = 0;
                AI->bNeedNewPath = 1;
            }
        }
        if (PendingSubNavMesh != AI->CurrentSubNavMesh) {
            INT Triangle = -1;
            FVector Point;
            AI->CurrentNavMesh->FindTriangle(PendingSubNavMesh, Location, Triangle, Point, -1, 1, 0, 0, 0x1001);
            if (Triangle >= 0) {
                AI->CurrentNavIndex = Triangle;
                AI->CurrentSubNavMesh = PendingSubNavMesh;
                AI->bNeedNewPath = 1;
            }
        }
        if (AI->Pattern) {
            AI->Pattern->bInAttack = 0;
            AI->Pattern->bInSearch = 0;
            AI->Pattern->GotoState(FName(L"s_Default"));
        }
    }
}
