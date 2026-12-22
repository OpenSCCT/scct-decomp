// versus_actor_relative_rotation.cpp -- AActor::UpdateRelativeRotation
#include "versus_engine_math.h"
#include "versus_actor_members.h"

// Turns Coords by a rotation and stores the result as Out's rotation. The name is invented.
__forceinline void RotateCoords(FRotator &Out, const FCoords &Coords, const FRotator &Rotation)
{
    FCoords Rotated = Coords / Rotation;
    Out = Rotated.OrthoRotation();
}

// AActor::UpdateRelativeRotation: the actor's rotation as its base sees it.
void AActor::UpdateRelativeRotation()
{
    if (Base && !Base->bWorldGeometry && AttachmentBone == NAME_None) {
        FCoords BaseCoords = GMath.UnitCoords * Base->Rotation;
        FCoords Coords = GMath.UnitCoords / Rotation;
        RotateCoords(RelativeRotation, Coords, BaseCoords.OrthoRotation());
    }
}

// Scaffolding for the link, not part of the unit. The bodies only give the calls the register
// conventions retail has.
INT appRound(FLOAT F);
FLOAT appAtan2(FLOAT Y, FLOAT X);
void TurnCoords(FCoords *Coords, FLOAT Cos, FLOAT Sin, INT Axis);

struct FScaffoldCoords : public FCoords {
    FScaffoldCoords(const FCoords &Other)
    {
        Origin = Other.Origin;
        XAxis = Other.XAxis;
        YAxis = Other.YAxis;
        ZAxis = Other.ZAxis;
    }
    FCoords &operator*=(const FRotator &Rot);
};
__declspec(noinline) FCoords &FScaffoldCoords::operator*=(const FRotator &Rot)
{
    FLOAT Sin, Cos;
    GMath.SinCos(Rot.Yaw, &Cos, &Sin);
    TurnCoords(this, Cos, Sin, 2);
    GMath.SinCos(Rot.Pitch, &Cos, &Sin);
    TurnCoords(this, Cos, Sin, 1);
    GMath.SinCos(Rot.Roll, &Cos, &Sin);
    TurnCoords(this, Cos, Sin, 0);
    return *this;
}
__declspec(noinline) FCoords FCoords::operator*(const FRotator &Rot) const
{
    return FScaffoldCoords(*this) *= Rot;
}
__declspec(noinline) FRotator FCoords::OrthoRotation() const
{
    FRotator Result;
    Result.Pitch = appRound(
        appAtan2(XAxis.Z, appSqrt(XAxis.X * XAxis.X + XAxis.Y * XAxis.Y)) * 10430.378f);
    Result.Yaw = appRound(appAtan2(XAxis.Y, XAxis.X) * 10430.378f);
    Result.Roll = appRound(appAtan2(YAxis.Z, ZAxis.Z) * 10430.378f);
    return Result;
}

void Escape(void *);
void Driver_UpdateRelativeRotation(AActor *Actor, AActor *Other)
{
    Escape(&GMath);
    Actor->UpdateRelativeRotation();
    Other->UpdateRelativeRotation();
}
