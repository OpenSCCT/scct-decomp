// versus_skeletal_mesh_post_load.cpp -- finishing a skeletal mesh once its package is loaded
#include "versus_build.h"
#include "versus_core_names.h"

// UObject::ObjectFlags bits, by the names their tests and error messages suggest.
enum {
    RF_PerObjectLocalized = 0x00000100,
    RF_DebugPostLoad = 0x20000000
};

// Core.Object, with the members loading uses.
class UObject {
public:
    virtual DWORD __stdcall QueryInterface(const struct FGuid &RefIID, void **InterfacePtr);
    virtual DWORD __stdcall AddRef();
    virtual DWORD __stdcall Release();
    virtual ~UObject();
    virtual void ProcessEvent(class UFunction *Function, void *Parms, void *Result);
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void PostLoad();

    void LoadLocalized();

    INT Index;
    UObject *HashNext;
    class FStateFrame *StateFrame;
    class ULinkerLoad *Linker;
    INT LinkerIndex;
    UObject *Outer;
    DWORD ObjectFlags;
    FName Name;
    class UClass *Class;
};

inline void UObject::PostLoad()
{
    ObjectFlags |= RF_DebugPostLoad;
    if (ObjectFlags & RF_PerObjectLocalized)
        LoadLocalized();
}

class USkeletalMesh : public UObject {
public:
    virtual void PostLoad();
    void GenerateLodModel(INT Lod, FLOAT Reduction, FLOAT DistanceFactor, INT MaxInfluences,
                          UBOOL bSwitchReference);          // 0x1443e0, descriptive name

    BYTE unk_28[0x54 - 0x28];
    INT InternalVersion;
    BYTE unk_58[0x1ac - 0x58];
    void *LODModels;
    INT NumLODModels;
};

// ReconstructRawMesh (descriptive name): 0x144c40, rebuilds the raw lists of an old package.
// FAKEMATCH: the original is an ordinary member function; the link passes its
// object on the stack, which __stdcall imitates here.
void __stdcall ReconstructRawMesh(USkeletalMesh *Mesh);

// USkeletalMesh::PostLoad: upgrades old meshes and builds missing detail levels.
void USkeletalMesh::PostLoad()
{
    UObject::PostLoad();
    if (InternalVersion < 2)
        ReconstructRawMesh(this);
    if (!NumLODModels) {
        GenerateLodModel(0, 1.f, 1.f, 4, 0);
        GenerateLodModel(1, 0.7f, 0.5f, 1, 0);
        GenerateLodModel(2, 0.35f, 0.3f, 1, 0);
        GenerateLodModel(3, 0.1f, 0.17f, 1, 0);
    }
}

// Scaffolding for the link, not part of the unit.
struct FLazyList {
    virtual void Load();
};
INT AddLodModel(void *List, INT Count, INT ElementSize);
void __stdcall ConstructLodModel(BYTE *Model);
void EmptyList(void *List);
// FAKEMATCH: 0x144240, which empties one detail level.
__declspec(noinline) void ClearLodModel(BYTE *Model)
{
    EmptyList(Model + 0x1c);
    EmptyList(Model + 0x28);
    EmptyList(Model + 0xbc);
    *(INT *)(Model + 0xf8) = 0;
}
INT RoundIndex(FLOAT Value);
void RemoveItems(void *List, INT Index, INT Count, INT ElementSize);
void DestroyLodModel(BYTE *Model);
// FAKEMATCH: TArray<FStaticLODModel>::Remove, 0xa6050.
__declspec(noinline) void RemoveLodModels(BYTE **List, INT Index, INT Count)
{
    for (INT i = Index; i < Index + Count; i++)
        DestroyLodModel(*List + i * 0x110);
    RemoveItems(List, Index, Count, 0x110);
}
// FAKEMATCH: 0x1443e0, which builds one reduced detail level. This stand-in follows only its
// opening, which decides the argument registers.
__declspec(noinline) void USkeletalMesh::GenerateLodModel(INT Lod, FLOAT Reduction,
                                                          FLOAT DistanceFactor,
                                                          INT MaxInfluences,
                                                          UBOOL bSwitchReference)
{
    if (Lod > 8 || Lod < 0)
        return;
    ((FLazyList *)(unk_58 + 0xf4 - 0x58))->Load();
    ((FLazyList *)(unk_58 + 0x10c - 0x58))->Load();
    ((FLazyList *)(unk_58 + 0x124 - 0x58))->Load();
    *(INT *)(unk_58 + 0x11c - 0x58) = 0;
    if (*(void **)(unk_58 + 0x118 - 0x58)) {
        ClearLodModel(*(BYTE **)(unk_58 + 0x118 - 0x58));
        *(void **)(unk_58 + 0x118 - 0x58) = 0;
        *(INT *)(unk_58 + 0x120 - 0x58) = 0;
    }
    if (Reduction == 0.f) {
        if (Lod == NumLODModels - 1)
            RemoveLodModels((BYTE **)&LODModels, Lod, 1);
        return;
    }
    while (Lod >= NumLODModels) {
        BYTE *Model = (BYTE *)LODModels + AddLodModel(&LODModels, 1, 0x110) * 0x110;
        if (Model)
            ConstructLodModel(Model);
    }
    BYTE *Model = (BYTE *)LODModels + Lod * 0x110;
    ClearLodModel(Model);
    *(FLOAT *)(Model + 0xf8) = DistanceFactor;
    if (Reduction != 1.f) {
        INT Limit = RoundIndex(InternalVersion * Reduction);
        for (INT i = 0; i < InternalVersion; i++)
            if (unk_58[i] <= Limit)
                ConstructLodModel(Model + i);
    }
    *(INT *)(Model + 0xfc) = MaxInfluences + bSwitchReference;
}
void Driver_PostLoad(USkeletalMesh *Mesh)
{
    Mesh->USkeletalMesh::PostLoad();
    Mesh->USkeletalMesh::PostLoad();
}
