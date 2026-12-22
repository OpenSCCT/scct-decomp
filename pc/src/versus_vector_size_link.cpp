// versus_vector_size_link.cpp -- FVector::Size as link context, defined inside its class: its
// callers then expect it to use the scratch registers
#include "versus_build.h"
#include "unreal_types.h"

extern "C" double __cdecl sqrt(double Value);
#pragma intrinsic(sqrt)

struct FVector {
    FLOAT X, Y, Z;

    __declspec(noinline) FLOAT Size() const { return (FLOAT)sqrt(X * X + Y * Y + Z * Z); }
};

FLOAT KeepSize(FVector *V) { return V->Size(); }
