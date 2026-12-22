// versus_vector_exchange.cpp -- Exchange<FVector>
#include "versus_engine_math.h"

template void Exchange<FVector>(FVector &A, FVector &B);

// Scaffolding for the link, not part of the unit.
void Driver_Exchange(FVector *V)
{
    Exchange(V[0], V[1]);
    Exchange(V[2], V[3]);
    Exchange(V[4], V[5]);
}
