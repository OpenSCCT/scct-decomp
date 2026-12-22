// versus_sbase_pawn_natives.cpp -- natives and the blocking test of the SBase pawns
#include "versus_sbase_items_helpers.h"

inline UBOOL IsStaticMeshMover(AActor *Actor)
{
    return Actor->bCollideActors && Actor->StaticMesh && Actor->bIsAMover;
}

inline UBOOL IsBrush(AActor *Actor)
{
    return Actor->Brush && Actor->bIsABrush;
}

// ASBasePawn slot 26: whether Other blocks this pawn. guess: AActor's IsBlockedBy.
UBOOL ASBasePawn::VirtualSlot26(AActor *Other)
{
    if (Other->bWorldGeometry)
        return bCollideWorld;
    else if (IsStaticMeshMover(Other) && bIgnoreEncroachers)
        return 0;
    else if (IsBrush(Other) || IsStaticMeshMover(Other))
        return bCollideWorld && Other->bBlockPlayers;
    else
        return Other->bBlockPlayers;
}

// FindHoistClimbType
void ASBasePawn::execFindHoistClimbType(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(ClimbType);
    P_GET_INT(Flags);
    P_FINISH;

    *(BYTE *)Result = FindHoistClimbType(0, Location - GMath_UnitZ * 296.7f, -Rotation.Vector(),
                                         ClimbType, Flags);
}

// CheckIfCanStartSHL
void ASBasePawn::execCheckIfCanStartSHL(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR_REF(Start);
    P_GET_VECTOR_REF(Direction);
    P_FINISH;

    FVector Unk2;
    FVector Unk3;
    *(UBOOL *)Result = CheckIfCanStartSHL(*Start, *Direction, Unk2, Unk3, 0);
}

inline void ASBasePawn::eventSetEMF()
{
    ProcessEvent(FindFunctionChecked(NAME_SetEMF, 0), 0, 0);
}

inline void AController::eventOtherTeamCantHearMe()
{
    ProcessEvent(FindFunctionChecked(NAME_OtherTeamCantHearMe, 0), 0, 0);
}

// DetectedByMarqueurSpy: a spy bullet was put on the pawn or taken off. While it is on, the other
// team can listen to the pawn's voice.
void ASBasePawn::execDetectedByMarqueurSpy(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(TeamSpying);
    P_GET_UBOOL(bOn);
    P_FINISH;

    if (bOn) {
        bForceSpied = 1;
        bSpyBulletOn = 1;
        for (INT i = GetLevel()->PlayerControllers.Num() - 1; i >= 0; i--) {
            ASPlayerController *Listener = GetLevel()->PlayerControllers(i);
            if (Listener->SPawnType != SPawnType)
                Listener->bCanListenSpyBulletedGuy = 1;
        }
        fTimeSpy = Level->TimeSeconds;
        iTeamSpying = TeamSpying;
        eventSetEMF();
    } else if (bSpyBulletOn) {
        bForceSpied = 0;
        bSpyBulletOn = 0;
        INT NumSpied = 0;
        for (INT i = GetLevel()->Actors.Num() - 1; i >= 0; i--) {
            ASBasePawn *Mate = (ASBasePawn *)GetLevel()->Actors(i);
            if (Mate && Mate->SPawnType == SPawnType && Mate->bSpyBulletOn)
                NumSpied++;
        }
        if (!NumSpied) {
            for (INT i = GetLevel()->PlayerControllers.Num() - 1; i >= 0; i--) {
                ASPlayerController *Listener = GetLevel()->PlayerControllers(i);
                if (Listener->SPawnType != SPawnType)
                    Listener->bCanListenSpyBulletedGuy = 0;
            }
        }
        if (Controller)
            Controller->eventOtherTeamCantHearMe();
        fTimeSpy = Level->TimeSeconds - TimeSpyBullet;
    }
}

// FinishReloadAnimation: puts the reload animation of a shotgun on its last frames.
void ASBasePawn::execFinishReloadAnimation(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;

    if (MyWeapon && IsKindOf(MyWeapon, ASWeaponDefense_Shotgun::StaticClass())) {
        MeshInstance->SetAnimFrame(21, 41.1f, 1);
    } else if (((ASPAWNDEFENSE *)this)->WeaponDummy
               && IsKindOf(((ASPAWNDEFENSE *)this)->WeaponDummy,
                           ASWeaponDefenseDummy_Shotgun::StaticClass())) {
        MeshInstance->SetAnimFrame(21, 41.1f, 1);
    }
}
