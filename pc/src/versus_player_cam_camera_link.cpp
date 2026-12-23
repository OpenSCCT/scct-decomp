// versus_player_cam_camera_link.cpp -- link context for ASPlayerCam::UpdateCamera
//
// Never a unit of its own. FCoords::Transpose is recorded from versus_vd4_item_0338.cpp, whose
// FCoords is a class; the camera's object file declares a structure.
#define VERSUS_ROTATOR_VECTOR_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "versus_player_cam_camera_level.h"

void NoteHit(FCheckResult &Hit);

void ASMTransformVector(const FCoords &Coords, const FVector &In, FVector &Out);

inline FVector FVector::TransformVectorBy(const FCoords &Coords) const
{
    FVector Result;
    ASMTransformVector(Coords, *this, Result);
    return Result;
}

// FCoords::Transpose (0x92c40)
__declspec(noinline) FCoords FCoords::Transpose() const
{
    return FCoords(-Origin.TransformVectorBy(*this), FVector(XAxis.X, YAxis.X, ZAxis.X),
                   FVector(XAxis.Y, YAxis.Y, ZAxis.Y), FVector(XAxis.Z, YAxis.Z, ZAxis.Z));
}

// VInterpConstantTo (0x53310) and FInterpConstantTo (0x532c0) are recorded from
// versus_vd3_item_0212.cpp.
__declspec(noinline) FVector VInterpConstantTo(const FVector &Current, const FVector &Target,
                                               FLOAT DeltaTime, FLOAT Speed)
{
    FLOAT MaxStep = DeltaTime * Speed;
    FLOAT DX = Target.X - Current.X;
    FLOAT DY = Target.Y - Current.Y;
    FLOAT DZ = Target.Z - Current.Z;
    FLOAT Dist = (FLOAT)sqrt((DX * DX + DZ * DZ) + DY * DY);
    if (Dist > MaxStep) {
        FLOAT Scale = MaxStep / Dist;
        DX *= Scale;
        DY *= Scale;
        DZ *= Scale;
    }
    return FVector(Current.X + DX, Current.Y + DY, Current.Z + DZ);
}

FLOAT FInterpConstantTo(FLOAT Current, FLOAT Target, FLOAT DeltaTime, FLOAT Speed)
{
    FLOAT MaxStep = DeltaTime * Speed;
    return Current + Clamp(Target - Current, -MaxStep, MaxStep);
}

// The camera's object takes from these two bodies that neither keeps the address of the rotation or
// the vector it is passed. They are callees of the camera, not units.
// FAKEMATCH: the original is ULevel::MoveActor, 0x11b780
__declspec(noinline) UBOOL ULevel::MoveActor(AActor *Actor, const FVector &Delta,
                                             const FRotator &NewRotation, FCheckResult &Hit,
                                             UBOOL bTest, UBOOL bIgnorePawns, UBOOL bIgnoreBases,
                                             UBOOL bNoFail, UBOOL bUnknown)
{
    Actor->Rotation = NewRotation;
    Actor->Location = Actor->Location + Delta;
    NoteHit(Hit);
    return bTest + bIgnorePawns + bIgnoreBases + bNoFail + bUnknown;
}

// FAKEMATCH: the original is ULevel::FarMoveActor, 0x11b4b0
__declspec(noinline) UBOOL ULevel::FarMoveActor(AActor *Actor, const FVector &Destination,
                                                UBOOL bTest, UBOOL bNoCheck, UBOOL bUnknown)
{
    Actor->Location = Destination;
    return bTest + bNoCheck + bUnknown;
}

// Scaffolding for the link, not part of the unit.
void Driver_Transpose(FCoords *Out, const FCoords *C) { *Out = C->Transpose(); }
void Driver_VInterpConstantTo(FVector *Out, const FVector *C, const FVector *T, FLOAT A, FLOAT B)
{
    *Out = VInterpConstantTo(*C, *T, A, B);
}
