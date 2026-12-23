// model_render_sections.h -- the model classes that take part in building render sections
//
// Class and member names other than UModel's say what this code uses them for; they are inferred,
// not read from the executable. Members this code does not touch are named by offset.
#ifndef VERSUS_RENDER_MODEL_RENDER_SECTIONS_H
#define VERSUS_RENDER_MODEL_RENDER_SECTIONS_H

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/integer_types.h"
#include "../core/memory_allocator.h"
#include "../object/cache_ids.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "../core/array_add.h"
#include "../core/array_empty_all.h"
#include "../level/model_vertex.h"
#include "../level/primitive.h"

typedef unsigned short WORD;
typedef unsigned __int64 QWORD;

enum { INDEX_NONE = -1 };

extern "C" __declspec(dllimport) double __cdecl floor(double);
inline INT appFloor(FLOAT Value) { return (INT)floor(Value); }

// Constructs an element at the end of an array.
template <class T> inline void *operator new(unsigned int Size, TArray<T> &Array)
{
    INT Index = Array.Add(1);
    return &Array(Index);
}

// An array that also records the object it belongs to.
template <class T> class TTransArray : public TArray<T> {
public:
    UObject *Owner;
};

// Facts about the machine.
struct FPlatformInfo {
    BYTE unk_0[0x78];
    INT unk_78;
};
extern FPlatformInfo *GPlatformInfo;

class UMaterial : public UObject {
public:
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual INT MaterialUSize();
    virtual INT MaterialVSize();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual UBOOL Slot32();
};

class UEngine : public UObject {
public:
    BYTE unk_28[0x40 - 0x28];
    UMaterial *DefaultMaterial;
};
extern UEngine *GEngine;

class URenderDevice : public UObject {
public:
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void FlushResource(QWORD CacheId);
};

struct FBspNode {
    FPlane Plane;
    BYTE unk_10[0x28 - 0x10];
    INT iVertPool;
    INT iSurf;
    BYTE unk_30[0x3c - 0x30];
    INT iLightMap;
    BYTE unk_40[0x50 - 0x40];
    SWORD iSection;
    SWORD iFirstVertex;
    BYTE unk_54[0x5a - 0x54];
    BYTE NumVertices;
    BYTE NodeFlags;
};

struct FBspSurf {
    BYTE unk_0[0x10];
    UMaterial *Material;
    DWORD PolyFlags;
    WORD pBase;
    WORD vNormal;
    WORD vTextureU;
    WORD vTextureV;
    BYTE unk_20[0x2c - 0x20];
};

class FLightMap {
public:
    BYTE unk_0[0x8];
    INT iTexture;
    BYTE unk_c[0x4];
    INT unk_10;
    INT OffsetX;
    INT OffsetY;
    BYTE unk_1c[0x28 - 0x1c];
    FMatrix WorldToLightMap;
    BYTE unk_68[0xa4 - 0x68];
};

// guess: the edge of the texture that light maps are packed into.
#define LIGHTMAP_TEXTURE_SIZE 512

struct FBspVertex {
    FVector Position;
    FVector Normal;
    FLOAT U, V;
    FLOAT U2, V2;
};

#pragma pack(push, 4)
// The vertices of the nodes that are drawn together.
class FBspVertexStream {
public:
    FBspVertexStream();
    virtual INT GetComponents(struct FVertexComponent *Components);

    TArray<FBspVertex> Vertices;
    QWORD CacheId;
    INT Revision;
};

// An array without a capacity field.
class FByteArray {
public:
    FByteArray() : Data(0), ArrayNum(0) {}
    ~FByteArray();

    void *Data;
    INT ArrayNum;
};

class __declspec(novtable) FBspSection : public FBspVertexStream {
public:
    FBspSection(UMaterial *InMaterial, DWORD InPolyFlags, INT InLightMapTexture, INT In2c);
    ~FBspSection();

    INT NumNodes;
    UMaterial *Material;
    DWORD PolyFlags;
    INT iLightMapTexture;
    INT unk_2c;
    FByteArray unk_30;
};
#pragma pack(pop)

class UModel : public UPrimitive {
public:
    void ClearRenderData(URenderDevice *RenDev);
    void BuildRenderData();

    UObject *Polys;
    TTransArray<FBspNode> Nodes;
    TTransArray<FVert> Verts;
    TTransArray<FVector> Vectors;
    TTransArray<FVector> Points;
    TTransArray<FBspSurf> Surfs;
    BYTE unk_a4[0xd4 - 0xa4];
    TArray<FBspSection> Sections;
    BYTE unk_e0[0xec - 0xe0];
    TArray<FLightMap> LightMaps;
};

#endif
