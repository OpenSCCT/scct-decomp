// ai_controller_machinery.cpp -- what AEAIController does behind a machine gun
#include "../../mesh/skeletal_mesh.h"
#include "../objects/machinery.h"
#include "ai_controller_action_views.h"
#include "goal.h"

// The body of AEAIController::FadeOutAim (0x2a5a90), which retail expands here
inline void FadeOutAimInline(AEAIController *AI, UBOOL bKeepChannel)
{
    if (AI->EPawn->Mesh) {
        USkeletalMeshInstance *Instance = Cast<USkeletalMeshInstance>(AI->EPawn->Mesh->MeshGetInstance(AI->EPawn));
        if (!bKeepChannel)
            Instance->ApplyBlendParams(18, 0.0f, 0.2f, 0.2f, NAME_None);
        Instance->AnimBlendToAlpha(7, 0.0f, 0.2f, 1);
    }
}

// AEAIController::UseMachinery (0x2b1640) -- the goal of a character behind a machine gun: aims it and fires.
UBOOL AEAIControllerView::UseMachinery(UEGoal *Goal)
{
    if (!Goal->bInitialized) {
        FadeOutAimInline(this, 0);
        if (EPawn->MeshInstance)
            ((USkeletalMeshInstance *)EPawn->MeshInstance)->AnimBlendToAlpha(10, 0.0f, 0.2f, 1);
        EPawn->PlayAnim(0, EPawn->Machinery->WaitSet.animMiddle, 1.0f, 0, 1, 0, 0, 0);
        EPawn->PlayAnim(6, EPawn->Machinery->WaitSet.animMiddle, 1.0f, 0, 1, 0, 0, 0);
        EPawn->PlayAnim(7, EPawn->Machinery->WaitSet.animMiddle, 1.0f, 0, 1, 0, 0, 0);
        Goal->bInitialized = 1;
        EPawn->SetPhysics(EPawn->BasicPhysics, 0, FVector(0, 0, 1), 0);
    }
    EPawn->Machinery->GovernMove(EPawn, Goal->Target);
    Shoot(Goal->Target, 2, Goal->bFlag, Goal->bFlagB, Goal->bFlagE, 1);
    return 0;
}
