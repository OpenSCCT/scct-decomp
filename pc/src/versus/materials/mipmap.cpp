// Work item 0256 (RVA 0xf4c20-0xf4d94): FMipmap constructors and
// TArray<FMipmap>::~TArray (UE2 UnTex.h / UnTemplate.h). VC7.0 /O2 /Gy /GX /GL, /LTCG. The array destructor and Remove use /Ob1.
//
// FMipmap layout: FMipmapBase 0x00-0x0d (DataPtr, USize, VSize, UBits, VBits),
// TLazyArray<BYTE> DataArray at 0x10 (FLazyLoader vtable 0x10, SavedAr 0x14,
// SavedPos 0x18, TArray<BYTE> Data/ArrayNum/ArrayMax at 0x1c/0x20/0x24).
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/containers.h"
#include "../core/array_construct.h"
#include "../core/array_free.h"
#include "../core/lazy_array.h"
#include "mipmap.h"

class FArchive;

// 0xf4d10
FMipmap::FMipmap()
{
}

// 0xf4c20
FMipmap::FMipmap(BYTE InUBits, BYTE InVBits)
    : FMipmapBase(InUBits, InVBits), DataArray(USize * VSize)
{
}

// 0xf4ca0
FMipmap::FMipmap(BYTE InUBits, BYTE InVBits, INT InSize)
    : FMipmapBase(InUBits, InVBits), DataArray(InSize)
{
}

// 0xf4da0 TArray<FMipmap>::Remove
template <class T> void TArray<T>::Remove(INT Index, INT Count)
{
    for (INT i = Index; i < Index + Count; i++)
        ((T *)Data)[i].~T();
    FArray::Remove(Index, Count, sizeof(T));
}

// 0xf4d30
template <class T> TArray<T>::~TArray()
{
    Remove(0, ArrayNum);
}

// Scaffolding for the LTCG link, not part of the unit.
void Escape(void *);
inline void *operator new(unsigned int, void *P) { return P; }
void Driver_f4c20(FMipmap *M, BYTE U, BYTE V, INT S, TArray<FMipmap> *A)
{
    Escape(&GMalloc);
    new (M) FMipmap(U, V);
    new (M + 1) FMipmap(U, V, S);
    new (M + 2) FMipmap;
    A->~TArray();
}
