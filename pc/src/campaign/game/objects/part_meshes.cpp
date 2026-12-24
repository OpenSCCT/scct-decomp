// part_meshes.cpp -- the meshes that the parts of an object use
#include "part_meshes.h"

// AEGameplayObject::CollectStaticMeshes: adds the mesh of a part to the list. Returns whether the part has a
// mesh.
UBOOL AEGameplayObject::CollectStaticMeshes(FsPartInfo &Part, TArray<UStaticMesh *> &Meshes)
{
    AddUsedMesh(Part.PartMesh, Meshes);
    return Part.PartMesh != 0;
}
