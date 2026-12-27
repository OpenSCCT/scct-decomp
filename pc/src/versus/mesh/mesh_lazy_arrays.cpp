// mesh_lazy_arrays.cpp -- the lazy arrays of a skinned mesh and of its levels of detail
#include "skeletal_mesh.h"
#include "../core/array_destroy.h"
#include "../core/array_free.h"
#include "../core/array_remove.h"
#include "../core/lazy_array_load.h"

template<class T> TLazyArray<T>::~TLazyArray()
{
    if (SavedAr)
        SavedAr->DetachLazyLoader(this);
}

template<class T> FArchive &operator<<(FArchive &Ar, TArray<T> &Array);

template TLazyArray<FVector>::~TLazyArray();
template TLazyArray<DWORD>::~TLazyArray();
template TLazyArray<FMeshWedge>::~TLazyArray();
template TLazyArray<FMeshTriangle>::~TLazyArray();
template TLazyArray<FSkeletalVertexInfluence>::~TLazyArray();
template TLazyArray<_WORD>::~TLazyArray();
template TLazyArray<FMeshFace>::~TLazyArray();

template TArray<FVector>::~TArray();
template TArray<FSkeletalVertexInfluence>::~TArray();

template void TLazyArray<FVector>::Load();
template void TLazyArray<DWORD>::Load();
template void TLazyArray<FMeshWedge>::Load();
template void TLazyArray<FMeshTriangle>::Load();
template void TLazyArray<FSkeletalVertexInfluence>::Load();
template void TLazyArray<_WORD>::Load();
template void TLazyArray<FMeshFace>::Load();

// Scaffolding for the link, not part of the units.
inline void *operator new(unsigned int, void *Mem) { return Mem; }

FLazyLoader *Driver_MeshLazyLoad(void **Storage, INT Kind)
{
    switch (Kind) {
    case 0: return new (Storage[0]) TLazyArray<FVector>;
    case 1: return new (Storage[1]) TLazyArray<DWORD>;
    case 2: return new (Storage[2]) TLazyArray<FMeshWedge>;
    case 3: return new (Storage[3]) TLazyArray<FMeshTriangle>;
    case 4: return new (Storage[4]) TLazyArray<FSkeletalVertexInfluence>;
    case 5: return new (Storage[5]) TLazyArray<_WORD>;
    default: return new (Storage[6]) TLazyArray<FMeshFace>;
    }
}

void Driver_MeshLazyDestroy(FStaticLODModel *Model, USkeletalMesh *Mesh)
{
    for (INT i = 0; i < 2; i++) {
        Mesh[i].Points.~TLazyArray();
        Mesh[i].unk_10c.~TLazyArray();
        Mesh[i].RawWedges.~TLazyArray();
        Mesh[i].Triangles.~TLazyArray();
        Mesh[i].Influences.~TLazyArray();
        Mesh[i].CollapseMap.~TLazyArray();
        Model[i].Faces.~TLazyArray();
        ((TArray<FSkeletalVertexInfluence> &)Mesh[i].Influences).~TArray();
        ((TArray<FVector> &)Mesh[i].Points).~TArray();
    }
}
