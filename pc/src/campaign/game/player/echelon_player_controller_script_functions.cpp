// echelon_player_controller_script_functions.cpp -- the functions of AEPlayerController that scripts call
// Their names, numbers and parameters come from the retail script packages. A method that a native calls has
// the name of the native.

#include "../../actor/level_infos.h"
#include "../../engine/engine.h"
#include "../../engine/game_info_class.h"
#include "../../engine/geo_element.h"
#include "../../level/level.h"
#include "../../math/app_math.h"
#include "../../object/class.h"
#include "../../script/script_params.h"
#include "../camera/player_cam.h"
#include "../mission/echelon_game_info.h"
#include "../pawn/echelon_pawn.h"
#include "coop_player_controller.h"
#include "echelon_player_controller.h"


// AEPlayerController::execClearLandWarriorView (0x2bc380) -- script native 1202.
void AEPlayerController::execClearLandWarriorView(FFrame &Stack, void *const Result)
{
    P_FINISH;

    *(DWORD *)Result = 1;
}

// AEPlayerController::execCalculatePipeDestination (0x2bc3c0) -- script native 1146.
void AEPlayerController::execCalculatePipeDestination(FFrame &Stack, void *const Result)
{
    P_FINISH;

    FVector Destination;
    Destination = EPawn->m_geoNormal * EPawn->m_PipeArmsZone.X + EPawn->m_geoBottomPoint;
    Destination.Z = EPawn->Location.Z;
    EPawn->m_locationStart = EPawn->Location;
    EPawn->m_locationEnd = Destination;
    EPawn->m_orientationStart = EPawn->Rotation;
    EPawn->m_orientationEnd = EPawn->Rotation;
    *(DWORD *)Result = Destination.Z + EPawn->m_PipeArmsZone.Z > EPawn->m_geoTopPoint.Z - 1.0 ? 1 : 0;
}

// AEPlayerController::execCalculateLadderDestination (0x2bc520) -- script native 1147.
void AEPlayerController::execCalculateLadderDestination(FFrame &Stack, void *const Result)
{
    P_FINISH;

    FVector Place;
    Place = EPawn->m_geoNormal * EPawn->m_NarrowLadderArmsZone.X + EPawn->m_geoBottomPoint;
    FLOAT Height = EPawn->m_NarrowLadderArmsZone.Z + EPawn->Location.Z;
    FLOAT Offset = Height - EPawn->m_geoBottomPoint.Z;
    FLOAT Rest = appFmod(Offset, eGame->m_NLStepSize * 2.0f);
    if (Rest > eGame->m_NLStepSize) {
        FLOAT TwoSteps = eGame->m_NLStepSize * 2.0f;
        Place.Z = Height - Rest + TwoSteps;
    } else {
        Place.Z = Height - Rest;
    }
    Place.Z -= EPawn->m_NarrowLadderArmsZone.Z;
    EPawn->m_locationStart = EPawn->Location;
    EPawn->m_locationEnd = Place;
    EPawn->m_orientationStart = EPawn->Rotation;
    EPawn->m_orientationEnd = EPawn->Rotation;
    UBOOL bTooHigh;
    if (Place.Z + EPawn->m_NarrowLadderArmsZone.Z > EPawn->m_geoTopPoint.Z - 1.0)
        bTooHigh = 1;
    else
        bTooHigh = 0;
    *(DWORD *)Result = bTooHigh;
}

// AEPlayerController::execFlipCameraLocalTarget (0x2bc6f0) -- script native 1148.
void AEPlayerController::execFlipCameraLocalTarget(FFrame &Stack, void *const Result)
{
    P_FINISH;

    m_camera->m_prevOffset.X = -m_camera->m_prevOffset.X;
    m_camera->m_prevLocalTarget.X = -m_camera->m_prevLocalTarget.X;
    m_camera->m_prevLocalTarget.Y = -m_camera->m_prevLocalTarget.Y;
}

// AEPlayerController::execKillPawnSpeed (0x2bc760) -- script native 1149.
void AEPlayerController::execKillPawnSpeed(FFrame &Stack, void *const Result)
{
    P_FINISH;

    EPawn->GroundSpeed = 0.0f;
    EPawn->Acceleration = FVector(0.0f, 0.0f, 0.0f);
    EPawn->Velocity = FVector(0.0f, 0.0f, 0.0f);
    EPawn->MovementRatio = 0.0f;
}

// AEPlayerController::IsPushingHarderThan (0x2bc080) -- whether the stick is pushed harder than a limit.
UBOOL AEPlayerController::IsPushingHarderThan(FLOAT Force)
{
    return appSqrt(aForward * aForward + aStrafe * aStrafe) > Force ? 1 : 0;
}

// AEPlayerController::execIsPushing (0x2bc820) -- script native 1151.
void AEPlayerController::execIsPushing(FFrame &Stack, void *const Result)
{
    P_FINISH;

    *(DWORD *)Result = IsPushingHarderThan(eGame->m_minForce);
}

// AEPlayerController::execIsPushingGentle (0x2bc8b0) -- script native 1152.
void AEPlayerController::execIsPushingGentle(FFrame &Stack, void *const Result)
{
    P_FINISH;

    *(DWORD *)Result = IsPushingHarderThan(eGame->m_gentleForce);
}

// AEPlayerController::execIsPushingFull (0x2bc940) -- script native 1153.
void AEPlayerController::execIsPushingFull(FFrame &Stack, void *const Result)
{
    P_FINISH;

    *(DWORD *)Result = IsPushingHarderThan(eGame->m_fullForce);
}

// AEPlayerController::execGetPushingForce (0x2bc9d0) -- script native 1157.
void AEPlayerController::execGetPushingForce(FFrame &Stack, void *const Result)
{
    P_FINISH;

    *(FLOAT *)Result = (FLOAT)appSqrt(Square(aStrafe) + Square(aForward));
}

// AEPlayerController::IsPushingToward (0x2bd960) -- whether the stick is pushed into a direction of the world.
UBOOL AEPlayerController::IsPushingToward(const FVector &dir, FLOAT Angle)
{
    INT Yaw = Rotation.Yaw;
    if (IsPushingHarderThan(eGame->m_minForce)) {
        if (((FVector(aForward, aStrafe, 0.0f).SafeNormal().Rotation() + FRotator(0, Yaw, 0)).Vector() | dir)
            > Angle)
            return 1;
    }
    return 0;
}

// AEPlayerController::execCheckNGCrouchExit (0x2bddb0) -- script native 3500.
void AEPlayerController::execCheckNGCrouchExit(FFrame &Stack, void *const Result)
{
    P_FINISH;

    FVector Place = EPawn->Location;
    UBOOL bFound = 0;
    TArray<FGeoElement *> &Elements = *(TArray<FGeoElement *> *)XLevel->VirtualSlot47(
        Place - FVector(40.0f, 40.0f, 40.0f), Place + FVector(40.0f, 40.0f, 40.0f));
    for (INT i = 0; i < Elements.Num(); i++) {
        if (!Elements(i)->IsDisabled() && Elements(i)->GetType() == 5
            && Elements(i)->DistanceTo(EPawn->Location) < 40.0f && Elements(i)->HasFlag4()) {
            bFound = 1;
            break;
        }
    }
    *(DWORD *)Result = bFound;
}

// AEPlayerController::execGetDegreeAngleYaw (0x2bdef0) -- script native 1203.
void AEPlayerController::execGetDegreeAngleYaw(FFrame &Stack, void *const Result)
{
    P_GET_FLOAT(in_fromyaw);
    P_GET_FLOAT(in_toyaw);
    P_FINISH;

    while (in_fromyaw < 0.0f)
        in_fromyaw += 65536.0f;
    while (in_toyaw < 0.0f)
        in_toyaw += 65536.0f;
    while (in_fromyaw > 65536.0f)
        in_fromyaw -= 65536.0f;
    while (in_toyaw > 65536.0f)
        in_toyaw -= 65536.0f;
    FLOAT Angle;
    if (in_fromyaw > in_toyaw)
        Angle = in_fromyaw - in_toyaw;
    else
        Angle = in_toyaw - in_fromyaw;
    Angle *= 0.0054931640625f;
    if (Angle > 180.0f)
        Angle = 360.0f - Angle;
    *(FLOAT *)Result = Angle;
}

// AEPlayerController::execDuckRelease (0x2bf310) -- script native 1297.
void AEPlayerController::execDuckRelease(FFrame &Stack, void *const Result)
{
    P_FINISH;

    FVector Direction(0, 0, 0);
    if (EPawn->FastPointCheck(EPawn->Location - FVector(0.0f, 0.0f, 10.0f),
        FVector(EPawn->CollisionRadius, EPawn->CollisionRadius, EPawn->CollisionHeight), 1, 1)) {
        GotoState(FName(L"s_PlayerJumping", FNAME_Find));
        GotoLabel(FName(L"begin", FNAME_Find), 0, 0);
        Direction.X = -0.5f;
        Direction.Y = aStrafe;
        Direction.Z = 0.0f;
        FLOAT Speed = eGame->m_JumpOutSpeed;
        EPawn->Velocity = EPawn->ToWorldDir(Direction.SafeNormal()) * Speed;
        EPawn->m_topHanging = 0;
        EPawn->m_topClimbing = 0;
    } else {
        GotoLabel(FName(L"OutBottom", FNAME_Find), 0, 0);
    }
}

// The size of the cylinder of an actor as a box
inline FVector CylinderSizeOf(AActor *Actor)
{
    return FVector(Actor->CollisionRadius, Actor->CollisionRadius, Actor->CollisionHeight);
}

// AEPlayerController::execCheckSideToWall (0x2c0740) -- script native 1139.
void AEPlayerController::execCheckSideToWall(FFrame &Stack, void *const Result)
{
    P_FINISH;

    FVector Extent = CylinderSizeOf(EPawn);
    UBOOL bWall = IsWallInDirection(FVector(EPawn->CollisionRadius * 1.5f, 0.0f, 0.0f), Extent);
    if (!bWall) {
        bWall = IsWallInDirection(FVector(EPawn->CollisionRadius * -1.5f, 0.0f, 0.0f), Extent);
        if (!bWall) {
            bWall = IsWallInDirection(FVector(0.0f, EPawn->CollisionRadius * 1.5f, 0.0f), Extent);
            if (!bWall)
                bWall = IsWallInDirection(FVector(0.0f, EPawn->CollisionRadius * -1.5f, 0.0f), Extent);
        }
    }
    *(DWORD *)Result = bWall;
}

// AEPlayerController::execCheckPreHoist (0x2c1350) -- script native 1111.
void AEPlayerController::execCheckPreHoist(FFrame &Stack, void *const Result)
{
    P_FINISH;

    FVector Zone = EPawn->m_CurrentArmsZone;
    FCoords Coords = GMath.UnitCoords * EPawn->Location * EPawn->Rotation;
    FVector Point = Zone.TransformPointBy(Coords);
    FLOAT Radius = EPawn->m_CurrentArmsRadius;
    FGeoElement *Nearest = 0;
    FLOAT Distance = Radius;
    TArray<FGeoElement *> &Elements = *(TArray<FGeoElement *> *)XLevel->VirtualSlot47(
        Point - FVector(Radius, Radius, Radius), Point + FVector(Radius, Radius, Radius));
    for (INT i = 0; i < Elements.Num(); i++) {
        if (!Elements(i)->IsDisabled() && Elements(i)->GetType() == 7) {
            FLOAT ElementDistance = Elements(i)->DistanceTo(Point);
            if (ElementDistance < Distance) {
                Distance = ElementDistance;
                Nearest = Elements(i);
            }
        }
    }
    if (Nearest && Distance < 10.0f)
        *(DWORD *)Result = 1;
}

// AEPlayerController::execArrivalTimeApprox (0x2c1fb0) -- script native 1150.
void AEPlayerController::execArrivalTimeApprox(FFrame &Stack, void *const Result)
{
    P_GET_FLOAT(Scale);
    P_FINISH;

    *(FLOAT *)Result = (EPawn->m_locationStart - EPawn->m_locationEnd).Size() /
        Max<FLOAT>(Scale * eGame->m_minInterpolSpeed, EPawn->Velocity.Size());
}

// AEPlayerController::execIsPushingToward (0x2c20d0) -- script native 1154.
void AEPlayerController::execIsPushingToward(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR(dir);
    P_GET_FLOAT(Angle);
    P_FINISH;

    *(DWORD *)Result = IsPushingToward(dir, Angle);
}

// AEPlayerController::execIsPushingTowardFront (0x2c2160) -- script native 1155.
void AEPlayerController::execIsPushingTowardFront(FFrame &Stack, void *const Result)
{
    P_GET_FLOAT(Angle);
    P_FINISH;

    FVector Direction = (GMath.UnitCoords / EPawn->Rotation).XAxis;
    *(DWORD *)Result = IsPushingToward(Direction, Angle);
}

// AEPlayerController::execIsPushingTowardBack (0x2c2220) -- script native 1156.
void AEPlayerController::execIsPushingTowardBack(FFrame &Stack, void *const Result)
{
    P_GET_FLOAT(Angle);
    P_FINISH;

    FVector Direction = (GMath.UnitCoords / EPawn->Rotation).XAxis;
    *(DWORD *)Result = IsPushingToward(-Direction, Angle);
}

// AEPlayerController::execGetPushingDir (0x2c2300) -- script native 1158.
void AEPlayerController::execGetPushingDir(FFrame &Stack, void *const Result)
{
    P_FINISH;

    FVector Direction = FVector(aForward, aStrafe, 0.0f).SafeNormal();
    *(FVector *)Result = Direction;
}

// AEPlayerController::execCheckNarrowGapExit (0x2c23d0) -- script native 1182.
void AEPlayerController::execCheckNarrowGapExit(FFrame &Stack, void *const Result)
{
    P_FINISH;

    UBOOL bMoving;
    {
        FVector Direction = EPawn->ToLocalDir(EPawn->Velocity);
        bMoving = Abs(Direction.X) > 1.0f;
    }
    if (bMoving) {
        FLOAT Height = EPawn->CollisionHeight;
        FVector Extent(EPawn->CollisionRadius, EPawn->CollisionRadius, Height);
        FLOAT Radius = EPawn->StandRadius;
        FVector StandExtent(Radius, Radius, Height);
        FLOAT Reach = Radius + 1.0f;
        FVector Place;
        Place = EPawn->Velocity.SafeNormal() * Reach + EPawn->Location;
        if (CanStandAt(Place, StandExtent, Extent)) {
            *(DWORD *)Result = 1;
            return;
        }
        Place += EPawn->ToWorldDir(FVector(0, -(Radius - Extent.X), 0));
        if (CanStandAt(Place, StandExtent, Extent)) {
            *(DWORD *)Result = 1;
            return;
        }
        Place += EPawn->ToWorldDir(FVector(0, (Radius - Extent.X) * 2.0f, 0));
        if (CanStandAt(Place, StandExtent, Extent)) {
            *(DWORD *)Result = 1;
            return;
        }
    }
    *(DWORD *)Result = 0;
}

// AEPlayerController::execTryHoisting (0x2c2b70) -- script native 1163.
void AEPlayerController::execTryHoisting(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR(locationEnd);
    P_GET_ROTATOR(orientationEnd);
    P_GET_VECTOR(offsetCrouch);
    P_GET_NAME(animCrouch);
    P_FINISH;

    UBOOL bCanHoist = 0;
    if (CanHoistAt(locationEnd, orientationEnd, offsetCrouch)) {
        EPawn->bWantsToCrouch = 1;
        m_HoistAnimOffset = offsetCrouch;
        m_HoistingAnim = animCrouch;
        bCanHoist = 1;
    }
    *(DWORD *)Result = bCanHoist;
}

// AEPlayerController::execShouldReleaseNPC (0x2c3070) -- script native 1178.
void AEPlayerController::execShouldReleaseNPC(FFrame &Stack, void *const Result)
{
    P_FINISH;

    FVector Extent(EPawn->CollisionRadius, EPawn->CollisionRadius, EPawn->CollisionHeight);
    Extent.X *= 0.8f;
    Extent.Y *= 0.8f;
    *(DWORD *)Result = EPawn->FastPointCheck(FVector(EPawn->Location.X, EPawn->Location.Y, EPawn->Location.Z - 150.0f), Extent,
        1, 1);
}

// AEPlayerController::execCheckLedgeTrans (0x2c4010) -- script native 1395.
void AEPlayerController::execCheckLedgeTrans(FFrame &Stack, void *const Result)
{
    P_GET_UBOOL(RightSide);
    P_FINISH;

    UBOOL bFound = 0;
    FVector Zone = EPawn->m_CurrentArmsZone;
    Zone.X += 12.0f;
    if (RightSide)
        Zone.Y += 30.0f;
    else
        Zone.Y -= 30.0f;
    FVector Point = EPawn->ToWorld(Zone);
    TArray<FGeoElement *> &Elements = *(TArray<FGeoElement *> *)XLevel->VirtualSlot47(
        Point - FVector(10.0f, 10.0f, 10.0f), Point + FVector(10.0f, 10.0f, 10.0f));
    for (INT i = 0; i < Elements.Num(); i++) {
        if (!Elements(i)->IsDisabled() && Elements(i)->GetType() == 8 && Elements(i)->DistanceTo(Point) < 10.0f) {
            bFound = 1;
            break;
        }
    }
    *(DWORD *)Result = bFound;
}

// AEPlayerController::execIsInMainMenu (0x2c41b0) -- script native 1208.
void AEPlayerController::execIsInMainMenu(FFrame &Stack, void *const Result)
{
    P_FINISH;

    *(DWORD *)Result = XLevel->Engine->VirtualSlot54();
}

// AEPlayerController::execValidateSTWPeek (0x2cab50) -- script native 1166.
void AEPlayerController::execValidateSTWPeek(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR(destPos);
    P_GET_ROTATOR(destRot);
    P_GET_BYTE(Side);
    P_FINISH;

    *(DWORD *)Result = ValidateSTWPeek(destPos, destRot, Side, 0);
}

// AEPlayerController::execValidateSTW (0x2cac00) -- script native 1142.
void AEPlayerController::execValidateSTW(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR(destPos);
    P_GET_ROTATOR(destRot);
    P_GET_BYTE(Side);
    P_FINISH;

    *(DWORD *)Result = ValidateSTW(destPos, destRot, Side);
}

// AEPlayerController::execGetCameraMode (0x2cc170) -- script native 1296.
void AEPlayerController::execGetCameraMode(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(AActor, Owner);
    P_FINISH;

    for (INT i = 0; i < CamControllers.Num(); i++) {
        FstCameraInfo &Info = CamControllers(i);
        if (Info.Owner == Owner) {
            *(INT *)Result = Info.RendMap;
            return;
        }
    }
    *(INT *)Result = 0;
}

// AEPlayerController::execGetCameraFOV (0x2cc200) -- script native 1295.
void AEPlayerController::execGetCameraFOV(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(AActor, Owner);
    P_FINISH;

    for (INT i = 0; i < CamControllers.Num(); i++) {
        FstCameraInfo &Info = CamControllers(i);
        if (Info.Owner == Owner) {
            *(FLOAT *)Result = Info.FOV;
            return;
        }
    }
    *(FLOAT *)Result = 0.0f;
}

// AEPlayerController::execGetRelativeLocation (0x2cc3d0) -- script native 2500.
void AEPlayerController::execGetRelativeLocation(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR(Direction);
    P_GET_ROTATOR(InRotation);
    P_GET_INT_REF(relLocation);
    P_GET_FLOAT_REF(CosAngle);
    P_FINISH;

    GetRelativeLocation(Direction, InRotation, *relLocation, *CosAngle);
}

// AEPlayerController::execSetCameraMode (0x2d2a90) -- script native 1291.
void AEPlayerController::execSetCameraMode(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(AActor, Owner);
    P_GET_INT(NewRendMap);
    P_FINISH;

    AddCamera(Owner)->RendMap = NewRendMap;
    FstCameraInfo &Camera = CamControllers(CamControllers.Num() - 1);
    RendMap = Camera.RendMap;
    FovAngle = Camera.FOV;
}

// AEPlayerController::execSetCameraFOV (0x2d2b40) -- script native 1290.
void AEPlayerController::execSetCameraFOV(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(AActor, Owner);
    P_GET_FLOAT(NewFOV);
    P_FINISH;

    AddCamera(Owner)->FOV = NewFOV;
    FstCameraInfo &Camera = CamControllers(CamControllers.Num() - 1);
    RendMap = Camera.RendMap;
    FovAngle = Camera.FOV;
}

// AEPlayerController::execCheckNearestNPCDist (0x2d2d80) -- script native 1205.
void AEPlayerController::execCheckNearestNPCDist(FFrame &Stack, void *const Result)
{
    P_GET_FLOAT_REF(Distance);
    P_GET_INT(Flags);
    P_GET_FLOAT_OPTX(MaxRadius, 5000.0f);
    P_GET_FLOAT_OPTX(AngleDegree, 361.0f);
    P_FINISH;

    FLOAT NearestDistance = -1.0f;
    AEPawn *NearestPawn = CheckNearestNPCDist(NearestDistance, Flags, MaxRadius, AngleDegree);
    *Distance = NearestDistance;
    *(AEPawn **)Result = NearestPawn;
}

// AECoopPlayerController::execGetClosestFoldPoint (0x2d4780) -- script native 2507.
void AECoopPlayerController::execGetClosestFoldPoint(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR(Location);
    P_GET_ROTATOR(Rotation);
    P_GET_VECTOR_REF(foldPoint);
    P_FINISH;

    GetClosestFoldPoint(Location, Rotation, *foldPoint, 0);
}
