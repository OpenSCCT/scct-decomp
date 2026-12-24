// sticky_cam_launch.cpp -- ASGadStickyCam::execUseStickyCam

#include "sticky_cam_launch.h"
#include "../../math/core_math.h"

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

// Never a unit of its own: the launcher takes the register conventions the link gives it from
// these bodies. They follow the units at 0x40ff0, 0x411a0, 0x41330, 0x500c0, 0x1a2bc0, 0x1a2dc0
// and 0x1a30c0.

// The link reads the functions below as context. Other sources record them.

// Units of FRotator in a radian. Name invented.
static const FLOAT RotatorPerRadian = 65535.0f / (2.0f * 3.1415926535897932f);

// Both are written in assembly.
void ASMTransformPoint(const FCoords &Coords, const FVector &InVector, FVector &OutVector);
void ASMTransformVector(const FCoords &Coords, const FVector &InVector, FVector &OutVector);

inline FVector TransformPointBy(const FVector &V, const FCoords &Coords)
{
    FVector Temp;
    ASMTransformPoint(Coords, V, Temp);
    return Temp;
}

inline FVector TransformVectorBy(const FVector &V, const FCoords &Coords)
{
    FVector Temp;
    ASMTransformVector(Coords, V, Temp);
    return Temp;
}

__declspec(noinline) FCoords &FCoords::operator*=(const FCoords &Other)
{
    Origin = TransformPointBy(Origin, Other);
    XAxis = TransformVectorBy(XAxis, Other);
    YAxis = TransformVectorBy(YAxis, Other);
    ZAxis = TransformVectorBy(ZAxis, Other);
    return *this;
}

__declspec(noinline) FCoords &FCoords::operator/=(const FRotator &Rot)
{
    FLOAT S, C;
    GMath.SinCos(Rot.Roll, &S, &C);
    *this *= FCoords(GMath_Zero, GMath_UnitX, FVector(0.0f, C, S), FVector(0.0f, -S, C));
    GMath.SinCos(Rot.Pitch, &S, &C);
    *this *= FCoords(GMath_Zero, FVector(C, 0.0f, -S), GMath_UnitY, FVector(S, 0.0f, C));
    GMath.SinCos(Rot.Yaw, &S, &C);
    *this *= FCoords(GMath_Zero, FVector(C, -S, 0.0f), FVector(S, C, 0.0f), GMath_UnitZ);
    return *this;
}

__declspec(noinline) FCoords FCoords::operator/(const FRotator &Rot) const
{
    return FCoords(*this) /= Rot;
}

__declspec(noinline) FRotator FVector::Rotation()
{
    FRotator R;
    R.Yaw = (INT)(appAtan2(Y, X) * RotatorPerRadian);
    R.Pitch = (INT)(appAtan2(Z, appSqrt(X * X + Y * Y)) * RotatorPerRadian);
    R.Roll = 0;
    return R;
}

struct ASGadStickyCam_eventSpawnCam_Parms {
    UClass     *CamClass;
    ASBasePawn *P;
    FVector     Loc;
    FRotator    Rot;
    INT         NbGasCharge;
    AActor     *HitActor;
};

__declspec(noinline) void ASGadStickyCam::eventSpawnCam(UClass *CamClass, ASBasePawn *P,
                                                        FVector Loc, FRotator Rot,
                                                        INT NbGasCharge, AActor *HitActor)
{
    ASGadStickyCam_eventSpawnCam_Parms Parms;
    Parms.CamClass = CamClass;
    Parms.P = P;
    Parms.Loc = Loc;
    Parms.Rot = Rot;
    Parms.NbGasCharge = NbGasCharge;
    Parms.HitActor = HitActor;
    ProcessEvent(FindFunctionChecked(NAME_SpawnCam, 0), &Parms, 0);
}

struct ASBasicGamePlayObject_eventAcceptStickableGPO_Parms {
    UBOOL ReturnValue;
};

__declspec(noinline) UBOOL ASBasicGamePlayObject::eventAcceptStickableGPO()
{
    ASBasicGamePlayObject_eventAcceptStickableGPO_Parms Parms;
    Parms.ReturnValue = 0;
    ProcessEvent(FindFunctionChecked(NAME_AcceptStickableGPO, 0), &Parms, 0);
    return Parms.ReturnValue;
}

struct USPersistentData_eventCurLevelIsTutorial_Parms {
    INT   NumTut;
    INT   NumTeam;
    UBOOL ReturnValue;
};

__declspec(noinline) UBOOL USPersistentData::eventCurLevelIsTutorial(INT &NumTut, INT &NumTeam)
{
    USPersistentData_eventCurLevelIsTutorial_Parms Parms;
    Parms.NumTut = NumTut;
    Parms.NumTeam = NumTeam;
    Parms.ReturnValue = 0;
    ProcessEvent(FindFunctionChecked(NAME_CurLevelIsTutorial, 0), &Parms, 0);
    NumTut = Parms.NumTut;
    NumTeam = Parms.NumTeam;
    return Parms.ReturnValue;
}
