// barrier.cpp -- the barrier a player can jump over
#define VERSUS_TRANSFORM_CALL __declspec(noinline)
#define VERSUS_VECTOR_CROSS_CALL __declspec(noinline)
#define VERSUS_VECTOR_CROSS_CALLED   // retail calls the copy out of line
#include "../gadgets/launchers_layout.h"
#include "../../object/uclass_defaults.h"

// Retail calls this copy here; the link would expand it.
__declspec(noinline) inline FVector operator^(const FVector &A, const FVector &B)
{
    return FVector(A.Y * B.Z - A.Z * B.Y, A.Z * B.X - A.X * B.Z, A.X * B.Y - A.Y * B.X);
}

enum { TRACE_Barrier = 0x2df };    // the flags of the traces, name invented

// Whether the player faces the ledge, moves to it and has room above and behind it. The ledge's
// ends go to the pawn. Name invented.
UBOOL ASPlayerController::CheckBarrier(FGeometricElement *Element, const FVector &Center,
                                       FGeometricElement *Second, FLOAT Radius)
{
    FVector Closest, Direction, First, Last;
    Element->FindClosest(Closest, Direction, Center);
    Element->GetEnds(First, Last);

    FVector Facing = Pawn->Rotation.Vector();
    Facing = Facing.SafeNormal();
    if (!((Facing | (Closest - Pawn->Location).SafeNormal()) > 0.0 && Pawn && SBPawn))
        return 0;

    FLOAT Turned = Direction.X;
    Direction.X = Direction.Y;
    Direction.Y = -Turned;
    if ((Facing | Direction) > 0.0f)
        Direction = -Direction;
    FVector Point = Closest + Direction * (Pawn->CollisionRadius + 2.0f);
    FCoords ToLocal = Pawn->WorldToLocal();
    FVector Moving = Pawn->Velocity.TransformVectorBy(ToLocal);
    FVector Gap = Point - Pawn->Location;
    FVector Base = Pawn->Location;
    Base += Pawn->PrePivot - Pawn->Class->GetDefaultActor()->PrePivot;
    if ((Facing | Direction) < -0.7 && Base.Z > Point.Z - 40.0 && Base.Z < Point.Z + 5.0
        && Moving.X > -1.0 && Gap.SizeSquared2D() < 900.0f) {
        FCheckResult Hit(1.0f, 0);
        FVector Start = Base;
        Start.Z = Closest.Z + 23.5f;
        FVector Side = Direction ^ GMath_UnitZ;
        FVector End = Start - Direction * 140.0f + Side * 20.0f;
        FVector Extent(35.0f, 35.0f, 22.5f);
        GetLevel()->SingleLineCheck(Hit, Pawn, End, Start, TRACE_Barrier, Extent);
        if (Hit.Time == 1.0f) {
            Start = End;
            Start.Z -= 85.2f;
            GetLevel()->SingleLineCheck(Hit, Pawn, Start, End, TRACE_Barrier, Extent);
            if (Hit.Time == 1.0f) {
                SBPawn->ZipP1 = ((FLedgeElement *)Element)->Start;
                SBPawn->ZipP2 = ((FLedgeElement *)Element)->End;
                return 1;
            }
        }
    }
    return 0;
}

// SBase.SPlayerController.CheckBarrier: whether the ledge in reach is a barrier to jump over
void ASPlayerController::execCheckBarrier(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;

    FGeometricElement *Current = 0;
    FGeometricElement *Next = 0;
    *(UBOOL *)Result = 0;
    if (Pawn && SBPawn) {
        SBPawn->FindClimbables(Current, Next);
        if (Current && Current->GetKind() == GE_Ledge) {
            FLOAT Radius = SBPawn->m_LedgeGrabArmsRadius;
            FVector Zone = SBPawn->m_LedgeGrabArmsZone;
            Zone += Pawn->PrePivot - Pawn->Class->GetDefaultActor()->PrePivot;
            FCoords ToWorld = Pawn->LocalToWorld();
            FVector Center = Zone.TransformPointBy(ToWorld);
            *(UBOOL *)Result = CheckBarrier(Current, Center, Next, Radius);
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
typedef void (ASPlayerController::*PlayerNative)(FFrame &Stack, RESULT_DECL);
void EscapeNative(PlayerNative);
void Driver_Barrier()
{
    Escape(&GMath);
    EscapeNative(&ASPlayerController::execCheckBarrier);
}
