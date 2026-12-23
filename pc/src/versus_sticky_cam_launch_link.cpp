// versus_sticky_cam_launch_link.cpp -- vector math and script events, linked in as context
//
// Never a unit of its own: the launcher takes the register conventions the link gives it from
// these bodies. They follow the units at 0x40ff0, 0x411a0, 0x41330, 0x500c0, 0x1a2bc0, 0x1a2dc0
// and 0x1a30c0.
#define VERSUS_ROTATOR_VECTOR_CALLED   // retail calls the copy out of line
#include "versus_sticky_cam_launch.h"
#include "versus_core_math.h"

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

__declspec(noinline) FVector FRotator::Vector()
{
    return (GMath.UnitCoords / *this).XAxis;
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
