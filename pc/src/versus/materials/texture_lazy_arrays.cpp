// texture_lazy_arrays.cpp -- mip data that is loaded when it is needed: unloading, and a
// texture's construction and end
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/archive.h"
#include "../math/core_math.h"
#include "../object/cache_ids.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "../core/array_count.h"
#include "../core/lazy_array.h"
#include "static_textures.h"

inline void *operator new(unsigned int Size, const TCHAR *Tag) { return GMalloc->Malloc(Size, Tag); }
inline void *operator new(unsigned int, void *Mem) { return Mem; }

#define AR_INDEX(intref) (*(FCompactIndex *)&(intref))

inline FArchive &operator<<(FArchive &Ar, FColor &Color)
{
    return Ar << Color.R << Color.G << Color.B << Color.A;
}

// Recorded from another file. This copy is here for the link.
FArchive &operator<<(FArchive &Ar, FCompactIndex &I)
{
    if (!Ar.IsLoading() && !Ar.IsSaving()) {
        Ar.Serialize(&I.Value, 4);
    } else {
        INT Original = I.Value;
        DWORD V = Original >= 0 ? Original : -Original;
        BYTE B0 = ((I.Value >= 0) ? 0 : 0x80) + ((V < 0x40) ? V : ((V & 0x3f) + 0x40));
        I.Value = 0;
        Ar << B0;
        if (B0 & 0x40) {
            V >>= 6;
            BYTE B1 = (V < 0x80) ? V : ((V & 0x7f) + 0x80);
            Ar << B1;
            if (B1 & 0x80) {
                V >>= 7;
                BYTE B2 = (V < 0x80) ? V : ((V & 0x7f) + 0x80);
                Ar << B2;
                if (B2 & 0x80) {
                    V >>= 7;
                    BYTE B3 = (V < 0x80) ? V : ((V & 0x7f) + 0x80);
                    Ar << B3;
                    if (B3 & 0x80) {
                        V >>= 7;
                        BYTE B4 = V;
                        Ar << B4;
                        I.Value = B4;
                    }
                    I.Value = (I.Value << 7) + (B3 & 0x7f);
                }
                I.Value = (I.Value << 7) + (B2 & 0x7f);
            }
            I.Value = (I.Value << 7) + (B1 & 0x7f);
        }
        I.Value = (I.Value << 6) + (B0 & 0x3f);
        if (B0 & 0x80)
            I.Value = -I.Value;
    }
    return Ar;
}

// How an array of colours is saved.
FArchive &operator<<(FArchive &Ar, TArray<FColor> &A)
{
    A.CountBytes(Ar);
    if (Ar.IsLoading()) {
        INT NewNum;
        Ar << AR_INDEX(NewNum);
        A.FArray::Empty(sizeof(FColor), NewNum);
        for (INT i = 0; i < NewNum; i++)
            Ar << *new(&((FColor *)A.Data)[A.FArray::Add(1, sizeof(FColor))]) FColor;
    } else {
        Ar << AR_INDEX(A.ArrayNum);
        for (INT i = 0; i < A.ArrayNum; i++)
            Ar << A(i);
    }
    return Ar;
}

// 0x28-byte element with an out-of-line destructor.
struct FElement28
{
    ~FElement28();
    INT Fields[10];
};

class FElement28Array : public TArray<FElement28>
{
public:
    // The callers are in other files; noinline stands for them.
    __declspec(noinline) void Empty(INT Slack);
};
void FElement28Array::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~FElement28();
    FArray::Empty(sizeof(FElement28), Slack);
}

// The callers are in other files; noinline stands for them.
template <class T> __declspec(noinline) void TLazyArray<T>::Unload()
    {
        if (SavedPos < 0) {
            this->ArrayNum = 0;
            if (this->Data) {
                GMalloc->Free(this->Data);
                this->Data = 0;
                this->ArrayMax = 0;
            }
            SavedPos *= -1;
        }
}
template void TLazyArray<BYTE>::Unload();

// The texture class below is not identified. Its Destroy calls UObject::Destroy.

// Recorded from another file. This copy is here for the link.
#pragma pack(push, 4)
#pragma pack(pop)

// Recorded from another file. This copy is here for the link.
class UTexture : public UObject
{
public:
    __declspec(noinline) UTexture();
    BYTE unk_28[0x6c - 0x28];
    FStaticCubemap *RenderInterface;            // +0x6c
    BYTE BaseData2[0xd8 - 0x70];
};

class UCubemap : public UTexture
{
public:
    __declspec(noinline) UCubemap();
    void Destroy();
    FStaticCubemap *RenderCubemap;            // +0xd8
};

// Recorded from materials/shadow_bitmap_material.cpp. This copy is here for the link.
__declspec(noinline) FStaticCubemap::FStaticCubemap(UCubemap *InOwner)
    : Owner(InOwner)
{
    CacheId = MakeCacheID(CID_RenderTexture);
    Revision = 1;
}

// UCubemap::UCubemap
UCubemap::UCubemap()
{
    RenderCubemap = new(L"new") FStaticCubemap((UCubemap *)this);
}

// UCubemap::Destroy
void UCubemap::Destroy()
{
    GMalloc->Free(RenderCubemap);
    RenderCubemap = 0;
    GMalloc->Free(RenderInterface);
    RenderInterface = 0;
    UObject::Destroy();
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_48e0(FArchive *Ar, TArray<FColor> *A) { Escape(&GMalloc); *Ar << *A; }
void Driver_48a0(FElement28Array *A, FElement28Array *B, INT Slack)
{
    Escape(&GMalloc);
    A->Empty(Slack); Escape(A); B->Empty(Slack); Escape(B); A->Empty(0); Escape(A); B->Empty(0);
}
void Driver_4860(TLazyArray<BYTE> *A, TLazyArray<BYTE> *B, TLazyArray<BYTE> *C, TLazyArray<BYTE> *D)
{
    Escape(&GMalloc);
    A->Unload(); Escape(A); B->Unload(); Escape(B); C->Unload(); Escape(C); D->Unload(); Escape(D);
    A->Unload(); B->Unload(); C->Unload(); D->Unload();
}
UTexture::UTexture()
{
    RenderInterface = new(L"new") FStaticCubemap((UCubemap *)this);
}
void Driver_47a0(void *Mem, void *Mem2)
{
    Escape(&GMalloc); Escape(&GCacheIdCounter);
    UCubemap *A = new(Mem) UCubemap;
    Escape(A);
    UCubemap *B = new(Mem2) UCubemap;
    Escape(B);
    A->Destroy();
}
