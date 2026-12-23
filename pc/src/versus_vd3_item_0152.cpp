// Work item 0152: the kept copies of the FVector arithmetic members (UE2 UnMath.h).
//
// The bodies are the inline ones of versus_core_math.h. 0x40660 and 0x40750 come from an object
// compiled without /GL and keep the ordinary convention. The link chose the registers of 0x40680 to
// 0x40710 (this in ECX, vector argument in EDX, result in EAX).
#include "versus_core_math.h"

// Scaffolding, not part of the units: one caller for each function. Nothing is expanded here, so
// each call needs the copy.
#pragma inline_depth(0)
void Escape(void *);        // name invented
void Driver_40660(FVector *R, const FVector *A) { *R = -*A; Escape(R); }
void Driver_40680(FVector *A, const FVector *B) { *A += *B; }
void Driver_406b0(FVector *A, const FVector *B) { *A -= *B; }
void Driver_406e0(FVector *A, FLOAT S) { *A *= S; }
void Driver_40710(FVector *A, FLOAT S) { *A /= S; }
FLOAT Driver_40750(const FVector *A) { return A->Size(); }
#pragma inline_depth()
