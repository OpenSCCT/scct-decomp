// versus_beam_emitter_spawn_particle_link.cpp -- functions a new beam calls
//
// Link context: these bodies give the calls their register conventions. Each one is recorded in a
// unit of its own at the RVA given above it.
#include "versus_beam_emitter_types.h"

extern "C" __declspec(dllimport) int __cdecl rand(void);
inline FLOAT appFrand() { return rand() * (1.0f / 32767.0f); }

// RVA 0xaf050
__declspec(noinline) FVector FRangeVector::GetRand()
{
    FLOAT RandomZ = appFrand();
    FLOAT RandomY = appFrand();
    FLOAT RandomX = appFrand();
    return FVector(X.Min + (X.Max - X.Min) * RandomX, Y.Min + (Y.Max - Y.Min) * RandomY,
                   Z.Min + (Z.Max - Z.Min) * RandomZ);
}

struct FStateFrame {
    BYTE unk_0[0x1c];
    unsigned __int64 ProbeMask;
};

class AActor : public UObject {
public:
    // Its name in the executable is known only by its index.
    void UnkEvent_109b2a60(AActor *Other, INT EventInstigator);
};

struct FUnkEventParms {
    AActor *Other;
    INT EventInstigator;
};

// RVA 0xb2a60
__declspec(noinline) void AActor::UnkEvent_109b2a60(AActor *Other, INT EventInstigator)
{
    if (!StateFrame || (StateFrame->ProbeMask & 0x40)) {
        FUnkEventParms Parms;
        Parms.Other = Other;
        Parms.EventInstigator = EventInstigator;
        ProcessEvent(FindFunctionChecked(FName((EName)0x132), 0), &Parms, 0);
    }
}

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)

// RVA 0x4f7a0
__declspec(noinline) UBOOL FVector::Normalize()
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

// Keeps Normalize in its ordinary convention, as its other callers in retail do.
void EscapeM1(UBOOL (FVector::*)());
void Driver_Keep()
{
    EscapeM1(&FVector::Normalize);
}
