// pawn_pipe_climb_level_link.cpp -- a body for ULevel::SingleLineCheck, linked in as context
//
// It tells the link what a caller of the retail function can rely on. Never a unit.
#define VERSUS_ROTATOR_VECTOR_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_CROSS_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_DIVIDE_BY_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_DIVIDE_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_NEGATE_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_PLUS_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_SCALE_BY_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_SIZE_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_SIZE_SQUARED_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_SUBTRACT_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_SUBTRACT_FROM_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_TIMES_CALLED   // retail calls the copy out of line
#include "pawn_pipe_climb_layout.h"

void LineChecked(AActor *Actor, FVector End, const FVector *Start, const FVector *Extent);

// FAKEMATCH: the original is ULevel::SingleLineCheck, 0x11d200
__declspec(noinline) UBOOL ULevel::SingleLineCheck(FCheckResult &Hit, AActor *SourceActor,
                                                   const FVector &End, const FVector &Start,
                                                   DWORD TraceFlags, const FVector &Extent)
{
    LineChecked(SourceActor, End, &Start, &Extent);
    Hit.Actor = SourceActor;
    Hit.Location = End;
    Hit.Normal = Extent;
    Hit.Item = TraceFlags;
    Hit.Time = Start.X;
    return Hit.Time > 0.f;
}
