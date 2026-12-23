// versus_sbase_mate_link.cpp -- the script event the interactions with a teammate send and the Core
// vector functions they call, linked in as context for them. Never a unit of its own.
#define VERSUS_ROTATOR_VECTOR_CALLED   // retail calls the copy out of line
#include "versus_core_math.h"

#include "versus_sbase_mine_types.h"
#pragma intrinsic(sqrt)

struct ASMateInteraction_eventReplicateMate_Parms {
    ASBasePawn *TheMate;
};

// ASMateInteraction::eventReplicateMate (0x1b9a70, recorded as
// versus-script-event-replicate-mate-1b9a70)
__declspec(noinline) void ASMateInteraction::eventReplicateMate(ASBasePawn *TheMate)
{
    ASMateInteraction_eventReplicateMate_Parms Parms;
    Parms.TheMate = TheMate;
    ProcessEvent(FindFunctionChecked(NAME_ReplicateMate, 0), &Parms, 0);
}

// FRotator::Vector (0x41330)
__declspec(noinline) FVector FRotator::Vector()
{
    return (GMath.UnitCoords / *this).XAxis;
}

// FVector::Normalize (0x4f7a0)
UBOOL FVector::Normalize()
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum >= 1.e-8f) {
        FLOAT Scale = 1.0f / (FLOAT)sqrt(SquareSum);
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
        return 1;
    }
    return 0;
}

// Their addresses are taken, as in the program, so that they keep the ordinary convention.
void Escape(void *);
void Driver_VectorMembers()
{
    FVector (FVector::*Minus)(const FVector &) const = &FVector::operator-;
    FLOAT (FVector::*Length)() const = &FVector::Size;
    UBOOL (FVector::*Unit)() = &FVector::Normalize;
    FVector (FRotator::*Direction)() = &FRotator::Vector;
    Escape(&Minus);
    Escape(&Length);
    Escape(&Unit);
    Escape(&Direction);
}
