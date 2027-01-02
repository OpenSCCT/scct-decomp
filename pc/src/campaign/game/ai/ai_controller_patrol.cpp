// ai_controller_patrol.cpp -- how AEAIController begins a patrol
#include "../../actor/level_infos.h"
#include "../../mesh/skeletal_mesh.h"
#include "ai_controller_action_views.h"
#include "goal.h"
#include "pattern.h"

// The body of AEAIController::FadeOutAim (0x2a5a90), which retail expands here
// FAKEMATCH: FadeOutAim(0), a member that reads EPawn everywhere. The test and the calls read the pawn through different
// expressions here, which gives retail's copies between registers.
inline void FadeOutAimInline(AEAIController *AI, AEPawn *&Pawn, UBOOL bKeepChannel)
{
    if (AI->EPawn->Mesh) {
        USkeletalMeshInstance *Instance = Cast<USkeletalMeshInstance>(Pawn->Mesh->MeshGetInstance(Pawn));
        if (!bKeepChannel)
            Instance->ApplyBlendParams(18, 0.0f, 0.2f, 0.2f, NAME_None);
        Instance->AnimBlendToAlpha(7, 0.0f, 0.2f, 1);
    }
}

// AEAIController::StartPatrol (0x2b4100) -- prepares a goal that leads along a patrol. It returns 2 when the level has
// no patrol of that name. The name is invented.
INT AEAIControllerView::StartPatrol(UEGoal *Goal)
{
    // FAKEMATCH: 'Pattern' in every place where MyPattern stands
    AEPattern *&MyPattern = Pattern;
    UBOOL bStressed = 0;
    if (Pattern)
        bStressed = MyPattern->IsStressed();
    if (EPawn->MeshInstance)
        ((USkeletalMeshInstance *)EPawn->MeshInstance)->AnimBlendToAlpha(10, 0.0f, 0.2f, 1);
    ForcedPath.Reset();
    FadeOutAimInline(this, EPawn, 0);
    if (bStressed)
        Goal->MoveFlag = 11;
    if (!Goal->MoveFlag)
        Goal->MoveFlag = 2;
    if (!Goal->WaitFlag)
        Goal->WaitFlag = Goal->MoveFlag;
    if (Pattern && MyPattern->IsStressed() && (Goal->MoveFlag == 1 || Goal->MoveFlag == 0
        || Goal->MoveFlag == 2)) {
        Goal->MoveFlag = 11;
        Goal->WaitFlag = 11;
    }

    Goal->Index = -1;
    ALevelInfo *Info = Level;
    for (INT i = 0; i < Info->Patrols.Num(); i++) {
        if (Info->Patrols(i).ID == Goal->Tag) {
            Goal->Index = i;
            break;
        }
    }
    if (Goal->Index < 0)
        return 2;

    Goal->bFlag = 0;
    Goal->bInitialized = 1;
    Goal->bFlagB = 1;
    Goal->bFlagD = 1;
    Goal->bFlagE = 1;
    Goal->IndexC = 0;
    ChoosePatrolPoint(Goal, Goal->IndexB, Goal->bFlagC);
    Goal->Location = CurrentPatrolPoint.vPointLocation;
    if (!bListFilled)
        CollectFocusPoints();
    FsPatrol &Patrol = Level->Patrols(Goal->Index);
    Goal->bFlagF = Patrol.bWalkBackward;
    Goal->fValueB = Patrol.WalkSpeed;
    Goal->Anim = Patrol.WalkAnim;
    Goal->AnimB = Patrol.WaitAnim;
    return 0;
}
