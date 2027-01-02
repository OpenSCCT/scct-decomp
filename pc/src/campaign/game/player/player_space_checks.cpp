// player_space_checks.cpp -- script functions of AEPlayerController that look for room around the player
// Their names, numbers and parameters come from the retail script packages.
#include "player_controller_view.h"


// AEPlayerController::execGEOUnCrouch (0x2bea40) -- script native 1078.
void AEPlayerController::execGEOUnCrouch(FFrame &Stack, void *const Result)
{
    P_FINISH;

    EPawn->Velocity = FVector(0.0f, 0.0f, 0.0f);
    EPawn->Acceleration = FVector(0.0f, 0.0f, 0.0f);
    EPawn->bWantsToCrouch = 0;
    EPawn->UnCrouch(0);
    m_LPStartTime = Level->TimeSeconds;
}

// AEPlayerController::execCheckJumpStance (0x2bf4c0) -- script native 2533.
void AEPlayerController::execCheckJumpStance(FFrame &Stack, void *const Result)
{
    P_FINISH;

    FVector Place = EPawn->Location;
    UBOOL bFound = 0;
    Place.Z += (EPawn->StandHeight * 2.0f + 90.0f) - EPawn->CollisionHeight;
    TArray<FGeoElement *> &Elements = *(TArray<FGeoElement *> *)XLevel->VirtualSlot47(
        Place - FVector(45.0f, 45.0f, 30.0f), Place + FVector(45.0f, 45.0f, 30.0f));
    for (INT i = 0; i < Elements.Num(); i++) {
        if (!Elements(i)->IsDisabled()) {
            FVector Point, Direction;
            Elements(i)->FindNearestPoint(Point, Direction, Place);
            if ((Place - Point).Size2D() < 45.0f && Abs(Place.Z - Point.Z) < 30.0f) {
                bFound = 1;
                break;
            }
        }
    }
    *(DWORD *)Result = bFound;
}

// AEPlayerController::execCanGetOutTopLadder (0x2c2c80) -- script native 1171.
void AEPlayerController::execCanGetOutTopLadder(FFrame &Stack, void *const Result)
{
    P_FINISH;

    if (!m_GECanGetOut) {
        *(DWORD *)Result = 0;
        return;
    }
    FVector HitNormal, HitLocation, Extent, Place, CrouchExtent, Below;
    Place = EPawn->m_locationEnd;
    Below = Place;
    Below.Z -= 37.0f;
    Extent = EPawn->GetCylinderExtent();
    CrouchExtent = ((AEPawnExtentView *)EPawn)->GetCrouchExtent();
    if (EPawn->FastPointCheck(FVector(EPawn->Location.X, EPawn->Location.Y, EPawn->Location.Z + 40.0f), Extent, 1, 0)
        && EPawn->FastPointCheck(EPawn->m_locationEnd, CrouchExtent, 1, 0)
        && EPawn->TraceCheck(HitLocation, HitNormal, Below, Place, CrouchExtent, 0, 1, 0, 0, 0)
        && HitLocation.Z < Place.Z) {
        *(DWORD *)Result = 1;
        return;
    }
    *(DWORD *)Result = 0;
}

// AEPlayerController::execCanGetOutTopPipe (0x2c2e20) -- script native 1172.
void AEPlayerController::execCanGetOutTopPipe(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR(preferedCheckLocation);
    P_GET_VECTOR(otherCheckLocation);
    P_FINISH;

    if (!m_GECanGetOut) {
        *(DWORD *)Result = 0;
        return;
    }

    FVector HitNormal, HitLocation, Extent;
    FVector Place = preferedCheckLocation;
    FVector Below = Place;
    Below.Z -= 37.0f;
    Extent = EPawn->GetCylinderExtent();
    if (EPawn->FastPointCheck(Place, Extent, 1, 0)
        && EPawn->TraceCheck(HitLocation, HitNormal, Below, Place, Extent, 0, 1, 0, 0, 0)
        && HitLocation.Z < Place.Z) {
        *(DWORD *)Result = 1;
        return;
    }

    Place = otherCheckLocation;
    Below = Place;
    Below.Z -= 37.0;
    if (EPawn->FastPointCheck(Place, Extent, 1, 0)
        && EPawn->TraceCheck(HitLocation, HitNormal, Below, Place, Extent, 0, 1, 0, 0, 0)
        && HitLocation.Z < Place.Z) {
        *(DWORD *)Result = 2;
        return;
    }
    *(DWORD *)Result = 0;
}
