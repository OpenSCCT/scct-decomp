// sra_scene.cpp -- AESRA: who may play a small scene, what it holds and how it ends
#include "../../actor/controllers.h"
#include "../../actor/level_infos.h"
#include "../../game/objects/gameplay_object.h"
#include "../../level/level.h"
#include "../../level/model.h"
#include "../../engine/game_info_class.h"
#include "../../math/core_math.h"
#include "../../navigation/nav_mesh.h"
#include "../pawn/echelon_pawn.h"
#include "../player/echelon_player_controller.h"
#include "ai_controller.h"
#include "pattern.h"
#include "sra.h"

// AESRA::Setup: gives the scene to one or two characters. The C++ block of the script class declares it.
UBOOL AESRA::Setup(AEAIController *poUser, AEAIController *poOptionalUser)
{
    if (!IsAvailable(poUser))
        return 0;
    if (!SRAPattern)
        return 0;
    SRAPattern->Members[1] = poUser;
    SRAPattern->Members[2] = poOptionalUser;
    return 1;
}

// AESRA::ReleaseOwnerLock: sets the characters free and notes the time. The C++ block of the script class
// declares it.
UBOOL AESRA::ReleaseOwnerLock()
{
    if (!SRAPattern)
        return 0;
    AEAIController *AI = (AEAIController *)SRAPattern->Members[0];
    if (AI) {
        AI->currentSRA = 0;
        AI->fLastSRATimer = Level->TimeSeconds;
    }
    AI = (AEAIController *)SRAPattern->Members[1];
    if (AI) {
        AI->currentSRA = 0;
        AI->fLastSRATimer = Level->TimeSeconds;
    }
    AI = (AEAIController *)SRAPattern->Members[2];
    if (AI) {
        AI->currentSRA = 0;
        AI->fLastSRATimer = Level->TimeSeconds;
    }
    bCurrentlyUsed = 0;
    fLastPlayedTime = Level->TimeSeconds;
    return 1;
}

// AESRA::GetFocus: what the character looks at, the scene itself. The C++ block of the script class declares it.
UBOOL AESRA::GetFocus(const AActor **poFocus, const UBOOL bSecondPart) const
{
    if (!poFocus)
        return 0;
    *poFocus = this;
    return 1;
}

// AESRA::GetAttachee: what the character takes in his hand, the scene itself. The C++ block of the script class
// declares it.
UBOOL AESRA::GetAttachee(AActor **poAttachee)
{
    if (!poAttachee)
        return 0;
    *poAttachee = this;
    return 1;
}

// AESRA::IsVisibleTo: whether a player may see the scene. The C++ block of the script class declares it.
UBOOL AESRA::IsVisibleTo(const AEPlayerController *poPC) const
{
    if (!poPC)
        return 0;
    if (Region.Zone != poPC->Region.Zone
        && GetLevel()->Model->Zones[Region.ZoneNumber].Connectivity.Test(poPC->Region.ZoneNumber))
        return 0;
    if (poPC->GetLevel()->Model->FastLineCheck(poPC->Location, poPC->Location))
        return 1;
    return 0;
}

// AESRA::IsAvailable: whether a character near enough may play the scene now. The C++ block of the script class
// declares it.
UBOOL AESRA::IsAvailable(AEAIController *poController) const
{
    if (bCurrentlyUsed || Level->TimeSeconds - fLastPlayedTime < 1.0f || !poController)
        return 0;
    if ((poController->Location - Location).Size2D() > 1000.0f)
        return 0;
    return 1;
}

// AESRA::CalculateVisibility: notes whether any player sees the scene. The C++ block of the script class
// declares it.
UBOOL AESRA::CalculateVisibility(const AGameInfo *poGameInfo)
{
    if (!poGameInfo)
        return 0;
    bCachedVisibility = 0;
    for (INT i = 0; i < poGameInfo->pPlayerList.Num(); i++) {
        if (IsVisibleTo((AEPlayerController *)poGameInfo->pPlayerList(i))) {
            bCachedVisibility = 1;
            return 1;
        }
    }
    return 0;
}

// AESRA::GetActionLocation: where a character has to stand, if the place is on the mesh. The C++ block of the
// script class declares it.
UBOOL AESRA::GetActionLocation(const AEAIController *poUser, FVector *pvecLoc, const UBOOL bSecondAction) const
{
    INT Triangle = -1;
    if (pvecLoc && poUser && poUser->CurrentNavMesh) {
        *pvecLoc = ToWorld(MoveTo_RelativeLocation);
        FVector Nearest;
        poUser->CurrentNavMesh->FindTriangle(poUser->CurrentSubNavMesh, *pvecLoc, Triangle, Nearest, -1, 1, 0, 0,
                                             0x1001);
        if (Triangle != -1)
            return 1;
        *pvecLoc = GDefaultVector;
    }
    return 0;
}

// AESRA::AttachOn: puts the thing into the character's hand. The C++ block of the script class declares it.
UBOOL AESRA::AttachOn()
{
    if (SRAPattern) {
        AEAIController *AI = (AEAIController *)SRAPattern->Members[Attach_MemberIndex];
        if (AI) {
            APawn *User = AI->Pawn;
            if (User) {
                AActor *Attachee;
                GetAttachee(&Attachee);
                if (Attachee) {
                    Attachee->SetPhysics(PHYS_None, 0, FVector(0, 0, 1), 0);
                    User->AttachToBone(Attachee, Attach_BoneName);
                    Attachee->SetRelativeLocation(GDefaultVector);
                    Attachee->SetRelativeRotation(FRotator(0, 0, 0));
                    return 1;
                }
            }
        }
    }
    return 0;
}

// AESRA::AttachOff: lets the thing in the character's hand fall. The C++ block of the script class declares it.
UBOOL AESRA::AttachOff()
{
    AActor *Attachee = 0;
    if (SRAPattern) {
        AEAIController *AI = (AEAIController *)SRAPattern->Members[Attach_MemberIndex];
        if (AI) {
            APawn *User = AI->Pawn;
            if (User) {
                GetAttachee(&Attachee);
                if (Attachee) {
                    User->DetachFromBone(Attachee);
                    Attachee->SetPhysics(PHYS_Havok, 0, FVector(0, 0, 1), 0);
                    return 1;
                }
            }
        }
    }
    return 0;
}
