// pipe_ledge.cpp -- the ledge a player on a pipe can move over to

// The addition of a vector to another is a call in this function.
#define VERSUS_VECTOR_ADD_CALL __declspec(noinline)
#define VERSUS_VECTOR_ADD_TO_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "../objects/devices_layout.h"

// Retail calls this copy here; the link would expand it.
__declspec(noinline) inline FVector FVector::operator+=(const FVector &V)
{
    X += V.X;
    Y += V.Y;
    Z += V.Z;
    return *this;
}

enum { TRACE_PipeLedge = 0x2df };       // the flags of the traces, name invented

// SBase.SPlayerController.bCanTakeLedgeFromPipe
void ASPlayerController::execbCanTakeLedgeFromPipe(FFrame &Stack, RESULT_DECL)
{
    P_GET_UBOOL(bOnRight);
    P_FINISH;
    *(UBOOL *)Result = 0;
    if (!SBPawn)
        return;

    FLOAT Side = 1.0f;
    if (bOnRight)
        Side = -1.0f;
    FVector OldArmsZone = SBPawn->m_CurrentArmsZone;
    FLOAT OldArmsRadius = SBPawn->m_CurrentArmsRadius;
    SBPawn->m_CurrentArmsZone = FVector(40.0f, Side * 40.0f, 90.3f);
    SBPawn->m_CurrentArmsRadius = 60.0f;
    FGeometricElement *Current = 0;
    FGeometricElement *Next = 0;
    SBPawn->FindClimbables(Current, Next);
    SBPawn->m_CurrentArmsRadius = OldArmsRadius;

    if (Current) {
        if (Current->GetKind() != GE_Ledge && Next && Next->GetKind() == GE_Ledge)
            Current = Next;
        if (Current->GetKind() == GE_Ledge) {
            FCoords View = GMath.UnitCoords * SBPawn->Rotation;
            FVector Reach = SBPawn->Location + View.XAxis * 14.0f + View.YAxis * Side * -45.0f;
            FVector Closest, Direction;
            Current->FindClosest(Closest, Direction, Reach);
            FVector First, Second;
            Current->GetEnds(First, Second);
            FVector ToFirst = First - Closest;
            FVector ToSecond = Second - Closest;
            if (ToFirst.SizeSquared() > 35.0f && ToSecond.SizeSquared() > 35.0f) {
                FCheckResult Hit(1.0f, 0);
                FVector End = SBPawn->Location;
                End.Z -= 27.0f;
                End += View.YAxis * Side * -45.0f;
                FVector Extent(35.0f, 35.0f, 87.5f);
                GetLevel()->SingleLineCheck(Hit, Pawn, End, SBPawn->Location, TRACE_PipeLedge,
                                            Extent);
                if (Hit.Time == 1.0f) {
                    GetLevel()->SingleLineCheck(Hit, Pawn, End + View.XAxis * 14.0f, End, TRACE_PipeLedge,
                                                Extent);
                    if (Hit.Time == 1.0f) {
                        *(UBOOL *)Result = 1;
                        SBPawn->NewZipP1 = First;
                        SBPawn->NewZipP2 = Second;
                    }
                }
            }
        }
    }
    SBPawn->m_CurrentArmsZone = OldArmsZone;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_PipeLedge(Native *Natives)
{
    Escape(GNatives);
    Escape(&GMath);
    FCoords (FCoords::*Turn)(const FRotator &) const = &FCoords::operator*;
    Escape(&Turn);
    Natives[0] = (Native)&ASPlayerController::execbCanTakeLedgeFromPipe;
}
