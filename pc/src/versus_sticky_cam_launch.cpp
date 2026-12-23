// versus_sticky_cam_launch.cpp -- ASGadStickyCam::execUseStickyCam
#define VERSUS_ROTATOR_VECTOR_CALLED   // retail calls the copy out of line
#include "versus_sticky_cam_launch.h"

enum {
    TRACE_GamePlayObjects = 0x80290,    // names invented
    TRACE_StickySurface = 0xc10bf
};

// The name is invented.
inline USPersistentData *GetPersistentData() { return GGlobalContext->PersistentData; }

// ASGadStickyCam::execUseStickyCam: finds the wall the weapon points at, moves the camera's place
// away from what stands around it and has the camera spawned there. A test does not spawn it.
void ASGadStickyCam::execUseStickyCam(FFrame &Stack, RESULT_DECL)
{
    P_GET_UBOOL(bTest);
    P_FINISH;
    *(UBOOL *)Result = 0;

    INT NumTut, NumTeam;
    ASBasePawn *Pawn = (ASBasePawn *)Owner;
    if (!Pawn || !Pawn->MyWeapon || !Pawn->MyWeapon->Mesh)
        return;
    if (Level->TimeSeconds - LastUsed < RefireRate && !bTest)
        return;
    if (!Pawn->WeaponLoaded)
        return;
    if (Charge <= 0 && !GetPersistentData()->eventCurLevelIsTutorial(NumTut, NumTeam)) {
        if (GetLevel()->Engine->Audio)
            GetLevel()->Engine->Audio->PlaySound(this, 1, SND_EmptyCharge, Location, 1.0f, 100.0f,
                                                 1.0f, 0, 0, 0, -1);
        return;
    }

    Pawn->MyWeapon->Mesh->MeshGetInstance(Pawn->MyWeapon);
    INT Bone = ((USkeletalMeshInstance *)Pawn->MyWeapon->MeshInstance)->FindBoneIndex(NAME_FX);
    FCoords Coords = ((USkeletalMeshInstance *)Pawn->MyWeapon->MeshInstance)
                         ->GetBoneCoords(Bone < 0 ? 0 : Bone, 1);
    FCheckResult Hit;
    FVector Start = Coords.Origin - Coords.XAxis * 10.0f;
    FVector End = Start + Coords.XAxis * MaxLaunchDist;
    FCheckResult *Check = &Hit;
    GetLevel()->SingleLineCheck(Hit, this, End, Start, TRACE_GamePlayObjects, GMath_Zero);
    if (Hit.Actor && Hit.Actor->IsA(ASBasicGamePlayObject::StaticClass())
        && !((ASBasicGamePlayObject *)Hit.Actor)->eventAcceptStickableGPO())
        return;
    GetLevel()->SingleLineCheck(Hit, this, End, Start, TRACE_StickySurface, GMath_Zero);
    if (!Hit.Actor)
        return;

    for (; Check; Check = Check->GetNext()) {
        AActor *Actor = Check->Actor;
        if (!Actor)
            return;
        if (!Actor->bWorldGeometry || Actor->IsA(ABlockingVolume::StaticClass())
            || (Check->Material && Check->Material->bNoStickyCam)) {
            if (!Actor->IsA(ASLaserProjector::StaticClass()))
                return;
            continue;
        }

        if (!bTest)
            LastUsed = Level->TimeSeconds;
        Check->Normal = (Check->Normal | Coords.XAxis) < 0.0f ? Check->Normal : -Check->Normal;
        FVector Place = Check->Location - Coords.XAxis * 2.5f;
        FCheckResult Around;
        FRotator Side = Check->Normal.Rotation();
        Side.Yaw += 16384;
        GetLevel()->SingleLineCheck(Around, Pawn, Place + Side.Vector() * 5.5f, Place,
                                    TRACE_StickySurface, GMath_Zero);
        if (Around.Actor) {
            Around.Normal = (Around.Normal | Coords.XAxis) < 0.0f ? Around.Normal : -Around.Normal;
            Place = Around.Location + Around.Normal * 5.0f;
        }
        Around.Actor = 0;
        GetLevel()->SingleLineCheck(Around, Pawn, Place - Side.Vector() * 5.5f, Place,
                                    TRACE_StickySurface, GMath_Zero);
        if (Around.Actor) {
            Around.Normal = (Around.Normal | Coords.XAxis) < 0.0f ? Around.Normal : -Around.Normal;
            Place = Around.Location + Around.Normal * 5.0f;
        }
        Around.Actor = 0;
        GetLevel()->SingleLineCheck(Around, Pawn, Place - GMath_UnitZ * 5.5f, Place,
                                    TRACE_StickySurface, GMath_Zero);
        if (Around.Actor) {
            Around.Normal = (Around.Normal | Coords.XAxis) < 0.0f ? Around.Normal : -Around.Normal;
            Place = Around.Location + Around.Normal * 5.0f;
        }
        Around.Actor = 0;
        GetLevel()->SingleLineCheck(Around, Pawn, Place + GMath_UnitZ * 5.5f, Place,
                                    TRACE_StickySurface, GMath_Zero);
        if (Around.Actor) {
            Around.Normal = (Around.Normal | Coords.XAxis) < 0.0f ? Around.Normal : -Around.Normal;
            Place = Around.Location + Around.Normal * 5.0f;
        }
        if (!bTest)
            eventSpawnCam(StickyCamClass, Pawn, Place,
                          (Check->Normal - Coords.XAxis * 1.0e-6f).Rotation(),
                          iNbSmokeChargeForCurrentSticky, Check->Actor);
        *(UBOOL *)Result = 1;
        return;
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_StickyCam()
{
    void (ASGadStickyCam::*Use)(FFrame &, RESULT_DECL) = &ASGadStickyCam::execUseStickyCam;
    Escape(&Use);
}
