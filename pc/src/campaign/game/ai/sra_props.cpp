// sra_props.cpp -- the places with an object to kick or to pick up, and how a flying drone calls for help
#include "../../object/class.h"
#include "../../script/script_params.h"
#include "../objects/gameplay_object.h"
#include "../pawn/ai_pawn.h"
#include "ai_controller.h"
#include "ai_manager.h"
#include "base_uav.h"
#include "nav_mesh_views.h"
#include "pattern.h"
#include "sra_props.h"

// ABaseUAV::execAlertNPCsOfAnAttack (0x5a280): script native 3058, named by the script package.
void ABaseUAV::execAlertNPCsOfAnAttack(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(AActor, EnemyPawn);
    P_FINISH;

    TArray<AEPawn *> Members;
    AI->AIManager->GetGroupMembers(AI->EPawn, Members, 0, 1);
    for (INT i = 0; i < Members.Num(); i++) {
        AEAIController *Member = (AEAIController *)Members(i)->Controller;
        UBOOL bDisabled = 1;
        if (Member) {
            if (Member->EPawn)
                bDisabled = Member->EPawn->bDisableAI && Member->EPawn->IsReallyDisable();
            if (Member->EPawn && !bDisabled && Member->Pattern && !Member->Pattern->bInAttack && EnemyPawn) {
                Member->AIEvent.EventType = 0xbb;
                Member->AIEvent.EventTarget = EnemyPawn;
                Member->AIEvent.EventActor = AI;
                AI->AIManager->AIEventCallBack(Member, Member->AIEvent);
            }
        }
    }
}

// AESRAElectrostatic::IsAvailable (0x5a6b0): never. The name is that of the slot of AESRA.
UBOOL AESRAElectrostatic::IsAvailable(AEAIController *poController) const
{
    static FName s_Malfunctioning(L"s_Malfunctioning", FNAME_Intrinsic);
    return 0;
}

// AESRAKickable::ApplyImpulse (0x5ab30): kicks the object away. The name is that of the slot of AESRA.
UBOOL AESRAKickable::ApplyImpulse(const AEAIController *poKicker)
{
    if (SRAGO && poKicker && poKicker->EPawn) {
        FVector Impulse;
        Impulse = poKicker->EPawn->Rotation.Vector();
        Impulse.SetSize(10.0f);
        Impulse.Z = 7.5f;
        SRAGO->ApplyDamageImpulse(0, 0, Impulse, GDefaultVector);
        return 1;
    }
    return 0;
}

// AESRAKickable::IsAvailable (0x5ad30): while the object lies still and is seen. The name is that of the slot of AESRA.
UBOOL AESRAKickable::IsAvailable(AEAIController *poController) const
{
    if (!AESRA::IsAvailable(poController) || !SRAGO || SRAGO->Velocity.Size() > 100.0f)
        return 0;
    if (poController && poController->EPawn->CheckNearVision(SRAGO->Location, 0))
        return 1;
    return 0;
}

// AESRAPickable::GetActionLocation (0x5b070): where to stand. The name is that of the slot of AESRA.
UBOOL AESRAPickable::GetActionLocation(const AEAIController *poUser, FVector *pvecLoc, const UBOOL bSecondAction) const
{
    INT Triangle = -1;
    UBOOL bPossible = pvecLoc && poUser && poUser->CurrentNavMesh && SRAGO;
    if (bPossible) {
        FVector Way;
        if (bSecondAction)
            Way = poUser->Location - Location;
        else
            Way = poUser->Location - SRAGO->Location;
        Way.Z = 0.0f;
        Way.Normalize();
        FVector Side;
        Side = -Way ^ FVector(0.0f, 0.0f, 1.0f);
        FLOAT Distance;
        if (bSecondAction) {
            Distance = 1.354f;
            *pvecLoc = Location;
        } else {
            Distance = 38.307f;
            *pvecLoc = SRAGO->Location;
        }
        *pvecLoc += Way * Distance;
        if (bSecondAction)
            Distance = -44.457f;
        else
            Distance = -32.719f;
        *pvecLoc += Side * Distance;
        pvecLoc->Z = poUser->Location.Z + 10.0f;
        FVector Point;
        poUser->CurrentNavMesh->FindTriangle(poUser->CurrentSubNavMesh, *pvecLoc, Triangle, Point, -1, 1, 0, 0, 0x1001);
        if (Triangle != -1)
            return 1;
        *pvecLoc = GDefaultVector;
    }
    return 0;
}
