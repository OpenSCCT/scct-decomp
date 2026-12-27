// pawn_ledge_physics.cpp -- whether a pawn stands in front of a fence it can climb

#include "pawn_physics_layout.h"
#include "../../materials/material.h"

class UModifier : public UMaterial {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UMaterial *Material;
};

inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    for (UClass *TestClass = Class; TestClass; TestClass = (UClass *)TestClass->GetSuperStruct())
        if (TestClass == SomeBase)
            return 1;
    return 0;
}

// Where the four lines at the corners of the pawn's front start. Name invented.
struct FCorners {
    FVector A, B, C, D;
    FVector &operator[](INT i) { return (&A)[i]; }
};

INT PointsAreNear(const FVector &A, const FVector &B, FLOAT Tolerance);

enum { TRACE_Fence = 0x1086 };      // name invented

// ASBasePawn::CheckFence. Returns 0 for no fence, 1 for a climbable one and 2 for another.
INT ASBasePawn::CheckFence(FVector &Normal, AActor **Wall, const FVector &Position,
                           FVector *HitLocation)
{
    FLOAT Reach = CollisionRadius + 20.f;
    FRotator Facing = Rotation;
    FCheckResult Hit;
    FVector Extent(0.f, 0.f, 0.f);
    Facing.Pitch = 0;
    Facing.Roll = 0;
    INT Result = 1;
    FVector Start = Position;
    FCoords Coords = GMath.UnitCoords / Facing;
    FVector Dir;
    Dir = Coords.XAxis * Reach;
    if (ZoneConfig)
        Start.Z -= ZCDecal[ZoneConfig * 4];
    if (GetLevel()->SingleLineCheck(Hit, this, Start + Dir, Start, TRACE_Fence, Extent))
        return 0;
    if (Hit.Material) {
        if (Hit.Material && Hit.Primitive) {
            UModifier *Modifier = Cast<UModifier>(Hit.Material);
            if (Modifier) {
                do {
                    Hit.Material = Modifier->Material;
                    Modifier = Cast<UModifier>(Hit.Material);
                } while (Modifier);
            }
        }
    }
    if ((Dir | Hit.Normal) > 0.f)
        Hit.Normal = -Hit.Normal;
    if (!Hit.Material)
        return 0;
    if (!Hit.Material->bClimbable)
        Result = 2;
    Normal = Hit.Normal;

    FVector Into = -Hit.Normal * Reach;
    if (GetLevel()->SingleLineCheck(Hit, this, Start + Into, Start, TRACE_Fence, Extent))
        return 0;
    if ((Into | Hit.Normal) > 0.f)
        Hit.Normal = -Hit.Normal;
    if (Hit.Material && Hit.Primitive) {
        UModifier *Modifier = Cast<UModifier>(Hit.Material);
        if (Modifier) {
            do {
                Hit.Material = Modifier->Material;
                Modifier = Cast<UModifier>(Hit.Material);
            } while (Modifier);
        }
    }
    if (!Hit.Material || !PointsAreNear(Hit.Normal, Normal, 0.01f))
        return 0;
    if (!Hit.Material->bClimbable)
        Result = 2;

    Facing = (-Hit.Normal).Rotation();
    *HitLocation = Hit.Location;
    Facing.Pitch = 0;
    Facing.Roll = 0;
    Coords = GMath.UnitCoords / Facing;
    FVector Across;
    Across = Coords.XAxis * Reach;
    FVector Side = Coords.YAxis * (CollisionRadius + 10.f);
    FVector Up = Coords.ZAxis * (CollisionHeight - 15.f);
    FCorners Corners;
    Corners[0] = Start + Side + Up;
    Corners[1] = Start - Side + Up;
    Corners[2] = Start + Side - Up;
    Corners[3] = Start - Side - Up;
    FCheckResult Hits[4];
    for (INT i = 0; i < 4; i++) {
        if (GetLevel()->SingleLineCheck(Hits[i], this, Corners[i] + Across, Corners[i], TRACE_Fence,
                                        Extent))
            return 0;
        if (Hits[i].Material && Hits[i].Primitive) {
            UModifier *Modifier = Cast<UModifier>(Hits[i].Material);
            if (Modifier) {
                do {
                    Hits[i].Material = Modifier->Material;
                    Modifier = Cast<UModifier>(Hits[i].Material);
                } while (Modifier);
            }
        }
        if ((Across | Hits[i].Normal) > 0.f)
            Hits[i].Normal = -Hits[i].Normal;
        if (!Hits[i].Material || !PointsAreNear(Hit.Normal, Hits[i].Normal, 0.01f))
            return 0;
        if (!Hits[i].Material->bClimbable)
            Result = 2;
    }
    if (Wall)
        *Wall = Hits[0].Actor;
    return Result;
}

// An out parameter: Var points at the script variable, or at the local when there is none.
#define P_GET_REF(Type, Var) \
    GPropAddr = 0; \
    Stack.Step(Stack.Object, &Var##T); \
    if (GPropObject) \
        GPropObject->NetDirty(GProperty); \
    Type *Var = GPropAddr ? (Type *)GPropAddr : &Var##T
#define P_GET_STRUCT_REF(Type, Var) Type Var##T; P_GET_REF(Type, Var)
#define P_GET_ACTOR_REF(Var) AActor *Var##T = 0; P_GET_REF(AActor *, Var)

// ASBasePawn::execCheckFence
void ASBasePawn::execCheckFence(FFrame &Stack, RESULT_DECL)
{
    P_GET_STRUCT_REF(FVector, Normal);
    P_GET_ACTOR_REF(Wall);
    P_GET_VECTOR(Position);
    P_FINISH;
    FVector HitLocation;
    *Wall = 0;
    *(INT *)Result = CheckFence(*Normal, Wall, Position, &HitLocation);
}

void RegisterNative(Native Function);

void Driver_CheckFence()
{
    RegisterNative((Native)&ASBasePawn::execCheckFence);
}

// The body follows the recorded unit at 0x17cdd0. It stands as an inline function the compiler does
// not expand, so its callers take its scratch registers as lost. Never a unit.

// The link reads the functions below as context. Other sources record them.

static inline FLOAT Distance(FLOAT Value)
{
    return Value >= 0.f ? Value : -Value;
}

// Whether two points lie within a tolerance on every axis.
__declspec(noinline) inline INT PointsAreNear(const FVector &A, const FVector &B, FLOAT Tolerance)
{
    if (Distance(A.X - B.X) >= Tolerance)
        return 0;
    if (Distance(A.Y - B.Y) >= Tolerance)
        return 0;
    if (Distance(A.Z - B.Z) >= Tolerance)
        return 0;
    return 1;
}

INT ComparePoints(const FVector *Points)
{
    return PointsAreNear(Points[0], Points[1], 0.1f) + PointsAreNear(Points[2], Points[3], 0.1f);
}

// game/pawn/pawn_math_users.cpp holds the coordinate operator to the ordinary member convention.
// Rotation is the recorded unit at 0x500c0: the link puts it inline where it can. Never a unit.

// FAKEMATCH: the original is FCoords::operator/, 0x411a0. This body only shows the link that the
// rotation's address is not kept.
__declspec(noinline) FCoords FCoords::operator/(const FRotator &R) const
{
    FCoords Coords = *this;
    Coords.XAxis.X *= (FLOAT)R.Pitch;
    Coords.YAxis.Y *= (FLOAT)R.Yaw;
    Coords.ZAxis.Z *= (FLOAT)R.Roll;
    return Coords;
}

FRotator FVector::Rotation()
{
    FRotator R;
    R.Yaw = (INT)(appAtan2(Y, X) * (65535.f / (2.f * 3.1415927f)));
    R.Pitch = (INT)(appAtan2(Z, appSqrt(X * X + Y * Y)) * (65535.f / (2.f * 3.1415927f)));
    R.Roll = 0;
    return R;
}
