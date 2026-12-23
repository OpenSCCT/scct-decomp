// model_array_destructors_arrays_2.cpp -- TArray<FLightBitmap>::~TArray<FLightBitmap>
// model_array_destructors_arrays_2.cpp --
// TArray<FLightBitmap>::~TArray<FLightBitmap>
// TArray<T>::~TArray and TArray<T>::Remove for a 0x34-byte element.

#include "../build.h"
#include "../core/memory_allocator.h"
#include "../core/containers.h"
#include "../core/array_free.h"
#include "../core/array_destroy.h"

// template  void TArray::Remove
template <class T> __declspec(noinline) void TArray<T>::Remove(INT Index, INT Count)
{
    for (INT i = Index; i < Index + Count; i++)
        (&(*this)(i))->~T();
    FArray::Remove(Index, Count, sizeof(T));
}

// FLightBitmap
class FLightBitmap
{
public:
    INT unk_0[13];
    ~FLightBitmap();
};

// This is TArray<FLightBitmap>::~TArray, is TArray<FLightBitmap>::Remove.
template class TArray<FLightBitmap>;

// Scaffolding for the link, not part of the units.
void Escape(void *);
void Driver_a9060(TArray<FLightBitmap> *A)
{
    Escape(&GMalloc);
    A->~TArray();
}
