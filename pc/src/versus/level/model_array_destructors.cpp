// model_array_destructors.cpp -- destructors of the arrays that a UModel holds
// The compiler inlines the Remove of the node array into its destructor; retail keeps the call.

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../object/object.h"
#include "../object/object_destroy.h"
#include "../core/containers.h"
#include "../core/array_free.h"
#include "../core/array_remove.h"
#include "primitive.h"

typedef unsigned short WORD;

template <class T> TArray<T>::~TArray() { Remove(0, ArrayNum); }

// Array class at UModel+0x114 (Data and ArrayNum only); its destructor uses its own Remove.
class FArray114
{
public:
    void *Data;
    INT ArrayNum;
    ~FArray114()
    {
        if (Data)
        {
            GMalloc->Free(Data);
            Data = 0;
        }
        ArrayNum = 0;
    }
    void Remove(INT Index, INT Count, INT ElementSize);
};
class TArray114 : public FArray114
{
public:
    ~TArray114() { Remove(0, ArrayNum, 16); }
};

// Element types (sizes from the Remove strides).
struct FBspSurf                         // 0x2c
{
    INT unk_0[8];
    void *Buffer;                              // +0x20, freed by the destructor
    INT unk_24[2];
    ~FBspSurf()
    {
        if (Buffer)
            GMalloc->Free(Buffer);
    }
};
struct FBspNode                         // 0x5c
{
    INT unk_0[16];
    TArray<INT> Items;                         // +0x40
    INT unk_4c[4];
    __declspec(noinline) ~FBspNode() {}
};
struct FBspSection                         // 0x38
{
    TArray<INT> Items;
    INT unk_c[11];
    __declspec(noinline) ~FBspSection() {}
};
struct FLightMapTexture                         // 0x70
{
    TArray<INT> Items;
    INT unk_c[25];
    __declspec(noinline) ~FLightMapTexture() {}
};
struct FLightMap                         // 0xa4
{
    TArray<INT> Items;
    INT UnknownC[38];
    __declspec(noinline) ~FLightMap() {}
};

class UModel : public UPrimitive
{
public:
    class UPolys *Polys;                    // 0x50
    TArray<FBspNode> Nodes;    // 0x54
    INT unk_60;
    TArray<WORD> Words;                    // 0x64
    INT unk_70;
    TArray<FVector> Vectors;          // 0x74
    INT unk_80;
    TArray<FVector> Points;           // 0x84
    INT unk_90;
    TArray<FBspSurf> Surfs;    // 0x94
    INT unk_a0;
    TArray<FBox> Bounds;    // 0xa4
    TArray<UObject *> ObjectsB0;           // 0xb0
    TArray<INT> IntsBC;                    // 0xbc
    TArray<INT> IntsC8;                    // 0xc8
    TArray<FBspSection> Sections;    // 0xd4
    TArray<FLightMapTexture> LightMapTextures;    // 0xe0
    TArray<FLightMap> LightMaps;    // 0xec
    TArray<UObject *> ObjectsF8;           // 0xf8
    INT unk_104[4];
    TArray114 unk_114;                    // 0x114
    virtual ~UModel();
};

UModel::~UModel()
{
    ConditionalDestroy();
}

// Scaffolding for the link, not part of the units.
void Driver_a8830(UModel *M) { M->UModel::~UModel(); }
// Other retail users of the element arrays (UModel's empty/rebuild paths).
void Driver_a89f0(UModel *M, INT Index, INT Count)
{
    M->Nodes.Remove(Index, Count);
    M->Surfs.Remove(Index, Count);
}
