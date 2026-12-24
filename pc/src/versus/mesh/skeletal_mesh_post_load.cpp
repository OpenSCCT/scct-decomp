// skeletal_mesh_post_load.cpp -- finishing a skeletal mesh once its package is loaded
#include "../build.h"
#include "../core/name.h"
#include "../object/object.h"

// UObject::ObjectFlags bits, by the names their tests and error messages suggest.

inline void UObject::PostLoad()
{
    ObjectFlags |= RF_DebugPostLoad;
    if (ObjectFlags & RF_PerObjectLocalized)
        LoadLocalized();
}

class USkeletalMesh : public UObject {
public:
    virtual void PostLoad();
    void ReconstructRawMesh();                              // 0x144c40, descriptive name
    void GenerateLodModel(INT Lod, FLOAT Reduction, FLOAT DistanceFactor, INT MaxInfluences,
                          UBOOL bSwitchReference);          // 0x1443e0, descriptive name

    BYTE unk_28[0x54 - 0x28];
    INT InternalVersion;
    BYTE unk_58[0x1ac - 0x58];
    void *LODModels;
    INT NumLODModels;
};

// USkeletalMesh::PostLoad: upgrades old meshes and builds missing detail levels.
void USkeletalMesh::PostLoad()
{
    UObject::PostLoad();
    if (InternalVersion < 2)
        ReconstructRawMesh();
    if (!NumLODModels) {
        GenerateLodModel(0, 1.f, 1.f, 4, 0);
        GenerateLodModel(1, 0.7f, 0.5f, 1, 0);
        GenerateLodModel(2, 0.35f, 0.3f, 1, 0);
        GenerateLodModel(3, 0.1f, 0.17f, 1, 0);
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_PostLoad(USkeletalMesh *Mesh)
{
    Mesh->USkeletalMesh::PostLoad();
    Mesh->USkeletalMesh::PostLoad();
}
