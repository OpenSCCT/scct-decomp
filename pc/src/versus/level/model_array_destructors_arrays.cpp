// model_array_destructors_arrays.cpp -- TArray<FBspSection>::~TArray<FBspSection>, TArray<FLightMapTexture>::~TArray<FLightMapTexture>
//
// Earlier notes cite Unreal Engine 2, UnTemplate.h.
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/containers.h"
#include "../core/array_free.h"
#include "../core/array_destroy.h"

class UObject;

template<class T> __declspec(noinline) void TArray<T>::Remove(INT Index, INT Count)
{
    for (INT i = Index; i < Index + Count; i++)
        (&(*this)(i))->~T();
    FArray::Remove(Index, Count, sizeof(T));
}

// Versus array without a capacity field.
class FSimpleArray
{
public:
    void *Data;
    INT ArrayNum;
};
template<class T> class TSimpleArray : public FSimpleArray
{
public:
    ~TSimpleArray();
};

struct FBspVertexArray { INT Fields[4]; ~FBspVertexArray(); };

struct FBspSection
{
    INT unk_0;
    TArray<FBspVertexArray> Items;      /* +0x04 */
    INT Fields10[8];                /* +0x10 */
    TSimpleArray<BYTE> Bytes;       /* +0x30 */
};

struct FLightMapMip
{
    INT Fields[6];
    ~FLightMapMip();
};

struct FLightMapTexture
{
    INT Fields0[2];
    TArray<UObject *> Objects;      /* +0x08 */
    INT unk_14;
    FLightMapMip Pairs[2];            /* +0x18 */
    INT Fields48[10];
};

template class TArray<FBspSection>;
template class TArray<FLightMapTexture>;

// Scaffolding for the link, not part of the units.
void Escape(void *);
void Driver_a8bb0(TArray<FBspSection> *A, TArray<FBspSection> *B)
{
    Escape(&GMalloc);
    A->~TArray<FBspSection>();
    B->~TArray<FBspSection>();
}
void Driver_a8cd0(TArray<FLightMapTexture> *A, TArray<FLightMapTexture> *B)
{
    Escape(&GMalloc);
    A->~TArray<FLightMapTexture>();
    B->~TArray<FLightMapTexture>();
}
