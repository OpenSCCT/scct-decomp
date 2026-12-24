// part_meshes.cpp -- the meshes that the parts of an object use
#include "part_meshes.h"

// AddPartMesh: adds the mesh of a part to the list. Returns whether the part has a mesh; the name
// is invented.
UBOOL AddPartMesh(const FsPartInfo &Part, TArray<UStaticMesh *> &Meshes)
{
    AddUsedMesh(Part.PartMesh, Meshes);
    return Part.PartMesh != 0;
}
