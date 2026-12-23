// vector.cpp -- FVector: products, lengths and axes
//
// The kept copies of the FVector arithmetic members (UE2 UnMath.h).
//
// The bodies are the inline ones of math/core_math.h. The link chose the registers to

#include "core_math.h"

// Scaffolding for the link, not part of the units.
// Nothing is expanded here, so each call needs the copy.
#pragma inline_depth(0)
void Escape(void *);        // name invented
void Driver_40660(FVector *R, const FVector *A) { *R = -*A; Escape(R); }
void Driver_40680(FVector *A, const FVector *B) { *A += *B; }
void Driver_406b0(FVector *A, const FVector *B) { *A -= *B; }
void Driver_406e0(FVector *A, FLOAT S) { *A *= S; }
void Driver_40710(FVector *A, FLOAT S) { *A /= S; }
FLOAT Driver_40750(const FVector *A) { return A->Size(); }
#pragma inline_depth()
