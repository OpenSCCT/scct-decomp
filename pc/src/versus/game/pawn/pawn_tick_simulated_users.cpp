// pawn_tick_simulated_users.cpp -- ordinary users of the vector operators, linked in as
// context of ASBasePawn::TickSimulated
//
// Never a unit of its own. Compiled without /GL, so the link keeps these functions on the calling
// conventions their classes declare, as in retail.
#define VERSUS_VECTOR_DIVIDE_BY_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_DIVIDE_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_SUBTRACT_FROM_CALLED   // retail calls the copy out of line
#include "pawn_modes_layout.h"

void UseVectors(FVector (FVector::*)(FLOAT) const, FVector (FVector::*)(const FVector &) const,
                FLOAT (FVector::*)() const, UBOOL (FVector::*)() const, UBOOL (FVector::*)());

void UseVectorOperators(ASBasePawn *Pawn, INT Action)
{
    UseVectors(&FVector::operator*, &FVector::operator+, &FVector::Size, &FVector::IsZero,
               &FVector::Normalize);
    Pawn->ExecuteAction(Action);
}
