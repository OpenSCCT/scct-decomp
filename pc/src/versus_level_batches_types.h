// versus_level_batches_types.h -- types for preparing the render lists of a level (Versus)
//
// Member names come from the script classes of the retail packages where they list the offset.
// Members this function does not touch are named by offset.
#ifndef VERSUS_LEVEL_BATCHES_TYPES_H
#define VERSUS_LEVEL_BATCHES_TYPES_H

typedef unsigned char BYTE;
typedef unsigned short _WORD;
typedef unsigned short TCHAR;
typedef int INT;
typedef unsigned int size_t;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef DWORD BITFIELD;
typedef float FLOAT;

enum { INDEX_NONE = -1 };

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};

extern FMalloc *GMalloc;

class FArray {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;

    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    ~FArray();
    INT Num() const { return ArrayNum; }
    INT Add(INT Count, INT ElementSize)
    {
        INT Index = ArrayNum;
        if ((ArrayNum += Count) > ArrayMax) {
            ArrayMax = ArrayNum + 3 * ArrayNum / 8 + 32;
            if (Data == 0)
                Data = GMalloc->Malloc(ArrayMax * ElementSize, L"FArray::Add");
            else
                Data = GMalloc->Realloc(Data, ArrayMax * ElementSize, L"FArray");
        }
        return Index;
    }
};

template <class T> class TArray : public FArray {
public:
    TArray() {}
    ~TArray();
    T &operator()(INT i) { return ((T *)Data)[i]; }
    const T &operator()(INT i) const { return ((const T *)Data)[i]; }
    INT AddItem(const T &Item)
    {
        INT Index = Add(1, sizeof(T));
        (*this)(Index) = Item;
        return Index;
    }
};

// Builds an element at the end of an array.
template <class T> inline void *operator new(size_t Size, TArray<T> &Array)
{
    INT Index = Array.Add(1, sizeof(T));
    return &Array(Index);
}

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
};

struct FPlane : public FVector {
    FLOAT W;

    FPlane() {}
};

struct FColor {
    BYTE B, G, R, A;

    FColor(const FPlane &P);
};

FPlane FGetHSV(BYTE H, BYTE S, BYTE V);

class AActor;
class UMaterial;
class FDynamicActor;
class FStaticMeshBatch;

struct FStaticMeshSection {
    BYTE unk_00[0x0a];
    _WORD MinVertexIndex;                     // 0x0a
    _WORD MaxVertexIndex;
    _WORD NumTriangles;
    _WORD NumPrimitives;                      // 0x10
    _WORD unk_12;
};

struct FStaticMeshMaterial {
    UMaterial *Material;
    DWORD unk_04;
    DWORD unk_08;
};

class UStaticMesh {
public:
    BYTE unk_00[0x50];
    TArray<FStaticMeshSection> Sections;      // 0x50
    BYTE unk_5c[0xdc - 0x5c];
    TArray<FStaticMeshMaterial> Materials;    // 0xdc
    BYTE unk_e8[0x148 - 0xe8];
    UBOOL UseVertexColor;                     // 0x148

    UMaterial *GetSkin(AActor *Owner, INT Index);
};

// Where a section of a static mesh actor sits in the batches of its level.
struct FBatchReference {
    INT BatchIndex;
    INT ElementIndex;

    FBatchReference(INT InBatchIndex, INT InElementIndex)
        : BatchIndex(InBatchIndex), ElementIndex(InElementIndex) {}
};

enum { DT_StaticMesh = 8 };

class AActor {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void ProcessEvent();
    virtual void ProcessDelegate();
    virtual void ProcessState();
    virtual void ProcessRemoteFunction();
    virtual void PostLoad();
    virtual void Destroy();
    virtual void Serialize();
    virtual void VirtualSlot11();
    virtual void GotoState();
    virtual void GotoLabel();
    virtual void InitExecution();
    virtual void ShutdownAfterError();
    virtual void PostEditChange();
    virtual void VirtualSlot17();
    virtual void ScriptConsoleExec();
    virtual void Register();
    virtual void LanguageChange();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void GetOptimizedRepList();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void Tick();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void PreRaytrace();
    virtual void PostRaytrace();
    virtual void VirtualSlot34();
    virtual void PreNetReceive();
    virtual void PostNetReceive();
    virtual void VirtualSlot37();
    virtual UMaterial *GetSkin(INT Index);    // slot 38

    BYTE unk_04[0x100 - 0x04];
    UStaticMesh *StaticMesh;                  // 0x100
    BYTE unk_104[0x12c - 0x104];
    FDynamicActor *ActorRenderData;           // 0x12c
    BYTE LightRenderData[4];
    INT RenderRevision;                       // 0x134
    TArray<FBatchReference> StaticSectionBatches; // 0x138
    BYTE unk_144[0x1c4 - 0x144];
    TArray<INT> Leaves;                       // 0x1c4
    BYTE unk_1d0[0x210 - 0x1d0];
    TArray<void *> Projectors;                // 0x210
    BYTE unk_21c[0x2d9 - 0x21c];
    BYTE DrawType;                            // 0x2d9
    BYTE unk_2da[0x2e7 - 0x2da];
    BYTE GlassEffect;                         // 0x2e7
    BITFIELD unk_2e8_b0 : 11;                 // 0x2e8
    BITFIELD bStatic : 1;
    BITFIELD bHidden : 1;
    BITFIELD unk_2e8_b13 : 15;
    BITFIELD bDisableSorting : 1;
    BITFIELD unk_2e8_b29 : 3;
    BYTE unk_2ec[0x2f8 - 0x2ec];

    FDynamicActor *GetActorRenderData();
    void RebuildRenderData();
};

class AZoneInfo : public AActor {
public:
    BYTE unk_2f8[0x314 - 0x2f8];
    FColor m_RefAmbientColor;                 // 0x314
    BYTE AmbientBrightness;                   // 0x318
    BYTE AmbientHue;
    BYTE AmbientSaturation;
};

class UEngine {
public:
    BYTE unk_00[0x40];
    UMaterial *DefaultMaterial;               // 0x40
};

extern UEngine *GEngine;

inline UMaterial *UStaticMesh::GetSkin(AActor *Owner, INT Index)
{
    UMaterial *Skin = Owner->GetSkin(Index);
    if (!Skin)
        Skin = Materials(Index).Material;
    if (!Skin)
        Skin = GEngine->DefaultMaterial;
    return Skin;
}

struct FLeaf {
    DWORD unk_00;
};

struct FZoneProperties {
    AZoneInfo *ZoneActor;
    BYTE unk_04[0x0c];
};

class UModel {
public:
    BYTE unk_00[0xbc];
    TArray<FLeaf> Leaves;                     // 0xbc
    BYTE unk_c8[0x114 - 0xc8];
    TArray<FZoneProperties> Zones;            // 0x114
};

struct FStaticMeshBatchElement {
    AActor *Actor;
    INT SectionIndex;
    INT FirstIndex;
    INT NumPrimitives;
    _WORD MinVertexIndex;
    _WORD MaxVertexIndex;
};

// The engine packs its structures to four bytes.
#pragma pack(push, 4)

class FRenderResource {
public:
    virtual unsigned __int64 GetCacheId() = 0;
    virtual INT GetRevision() = 0;
};

struct FVertexComponent;

class FVertexStream : public FRenderResource {
public:
    virtual INT GetStride() = 0;
    virtual INT GetSize() = 0;
    virtual INT HintDynamic() = 0;
    virtual INT UseNPatches() = 0;
    virtual INT GetComponents(FVertexComponent *Components) = 0;
    virtual void GetStreamData(void *Dest) = 0;
    virtual void GetRawStreamData(void **Dest, INT FirstVertex) = 0;
};

class FIndexBuffer : public FRenderResource {
public:
    virtual INT GetSize() = 0;
    virtual void GetContents(void *Dest) = 0;
};

class FStaticMeshBatchVertexStream : public FVertexStream {
public:
    FStaticMeshBatch *Batch;
    unsigned __int64 CacheId;
    INT Size;
    INT NumUVs;
    INT Stride;
    INT Revision;

    FStaticMeshBatchVertexStream(UMaterial *InMaterial);

    virtual unsigned __int64 GetCacheId();
    virtual INT GetRevision();
    virtual INT GetStride();
    virtual INT GetSize();
    virtual INT HintDynamic();
    virtual INT UseNPatches();
    virtual INT GetComponents(FVertexComponent *Components);
    virtual void GetStreamData(void *Dest);
    virtual void GetRawStreamData(void **Dest, INT FirstVertex);
};

extern unsigned __int64 GCacheCounter;
enum ECacheIDBase { CID_RenderData = 0xe1 };

inline unsigned __int64 MakeCacheID(ECacheIDBase Base)
{
    return GCacheCounter++ * 256 + Base;
}

class FStaticMeshBatchIndexBuffer : public FIndexBuffer {
public:
    FStaticMeshBatch *Batch;
    unsigned __int64 CacheId;
    DWORD Size;

    FStaticMeshBatchIndexBuffer()
    {
        CacheId = MakeCacheID(CID_RenderData);
        Size = 0;
    }

    virtual unsigned __int64 GetCacheId();
    virtual INT GetRevision();
    virtual INT GetSize();
    virtual void GetContents(void *Data);
};

class FStaticMeshBatch {
public:
    UMaterial *Material;
    UBOOL Sorted;
    TArray<FStaticMeshBatchElement> Elements;
    FStaticMeshBatchVertexStream Vertices;    // 0x14
    FStaticMeshBatchIndexBuffer Indices;      // 0x34

    FStaticMeshBatch(UMaterial *InMaterial, UBOOL InDisableSorting);
    INT AddElement(AActor *Actor, INT SectionIndex);
};

#pragma pack(pop)

class ULevel {
public:
    BYTE unk_00[0x2c];
    TArray<AActor *> Actors;                  // 0x2c
    BYTE unk_38[0x13c - 0x38];
    UModel *Model;                            // 0x13c
    BYTE unk_140[0x4a74 - 0x140];
    TArray<FStaticMeshBatch> StaticMeshBatches; // 0x4a74
    TArray<TArray<AActor *> > LeafActors;     // 0x4a80
    TArray<TArray<AActor *> > ZoneAntiPortals; // 0x4a8c
    BYTE unk_4a98[0x4ae0 - 0x4a98];
    UBOOL bRenderDataReady;                   // 0x4ae0

    AZoneInfo *GetLevelInfo() { return (AZoneInfo *)Actors(0); }
    AZoneInfo *GetZoneActor(INT iZone)
    {
        return iZone < Model->Zones.Num() && Model->Zones(iZone).ZoneActor
            ? Model->Zones(iZone).ZoneActor
            : GetLevelInfo();
    }
    void InitRenderData();
};

#endif
