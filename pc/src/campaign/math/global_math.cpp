// global_math.cpp -- the constants and tables that all math code shares
#include "core_math.h"

// FGlobalMath::FGlobalMath: fills in the frames, a sine for every fourth angle and a square root for
// every 1/16384 from 0 to 1.
FGlobalMath::FGlobalMath()
    : WorldMin(-32700.f, -32700.f, -32700.f), WorldMax(32700.f, 32700.f, 32700.f),
      UnitCoords(GDefaultVector, FVector(1.f, 0.f, 0.f), FVector(0.f, 1.f, 0.f), FVector(0.f, 0.f, 1.f)),
      UnitScale(FVector(1.f, 1.f, 1.f), 0.f, SHEER_ZX),
      ViewCoords(GDefaultVector, FVector(0.f, 1.f, 0.f), FVector(0.f, 0.f, -1.f), FVector(1.f, 0.f, 0.f))
{
    for (INT i = 0; i < NUM_ANGLES; i++)
        TrigFLOAT[i] = (FLOAT)appSin((FLOAT)i * 2.f * PI / (FLOAT)NUM_ANGLES);
    for (INT i = 0; i < NUM_SQRTS; i++)
        SqrtFLOAT[i] = (FLOAT)appSqrt((FLOAT)i / (FLOAT)NUM_SQRTS);
}
