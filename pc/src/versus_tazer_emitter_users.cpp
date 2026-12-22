// versus_tazer_emitter_users.cpp -- an ordinary user of the vector operators, linked in as context
// for ASTazerEmitter::Tick
//
// Never a unit of its own. Compiled without /GL, so the link keeps these functions on the ordinary
// conventions, as in retail.
#include "versus_sbase_defense_layout.h"

void Escape(void *);

FLOAT UseVectorOperators(const FVector &A, const FVector &B)
{
    FVector (FVector::*Minus)(const FVector &) const = &FVector::operator-;
    FVector (*Times)(FLOAT, const FVector &) = &operator*;
    FLOAT (FVector::*Length)() const = &FVector::Size;
    Escape(&Minus);
    Escape(&Times);
    Escape(&Length);
    return (A - 2.0f * B).Size();
}
