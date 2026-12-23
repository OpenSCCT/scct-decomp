// view_frustum.cpp -- FConvexVolume: the planes of a view

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/mem_stack.h"
#include "../math/core_math.h"

// ---- FMemStack (from pc/src/versus_vd3_item_0234.cpp) ----

// New
template <class T>
__declspec(noinline) T *New(FMemStack &Mem, INT Count, INT Align)
{
    return (T *)Mem.PushBytes(Count * sizeof(T), Align);
}

// FVector::SafeNormalInPlace

// FVector::SafeNormalInPlace
FVector FVector::SafeNormalInPlace()
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum >= 1.e-8f)
    {
        FLOAT Scale = 1.0f / appSqrt(SquareSum);
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
        return *this;
    }
    return GMath_Zero;
}

// Scaffolding for the link, not part of the unit.

void Escape(void *);
inline void *operator new(unsigned int, void *Mem) { return Mem; }

DWORD *Driver_140910(FMemStack *Mem, INT Count, INT Align)
{
    Escape(&GMalloc);
    Escape(&FMemStack::UnusedChunks);
    DWORD *A = New<DWORD>(*Mem, Count, Align);
    DWORD *B = New<DWORD>(*Mem, Count + 1, Align);
    Escape(A);
    return B;
}

void Driver_140e00(FVector *V, FVector *Out)
{
    Out[0] = V[0].SafeNormalInPlace();
    Out[1] = V[1].SafeNormalInPlace();
}
