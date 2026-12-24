// part_meshes.h -- the meshes that the parts of an object use
#ifndef CAMPAIGN_GAME_OBJECTS_PART_MESHES_H
#define CAMPAIGN_GAME_OBJECTS_PART_MESHES_H

#include "../../mesh/static_mesh.h"
#include "gameplay_object.h"

// Adds a mesh to the list unless it is there; the name is invented.
inline void AddUsedMesh(UStaticMesh *Mesh, TArray<UStaticMesh *> &Meshes)
{
    if (Mesh && Mesh->unk_1d0) {
        UStaticMesh *Used = Mesh;
        Meshes.AddUniqueItem(Used);
    }
}
// Adds the mesh of a part to the list. Returns whether the part has a mesh; the name is invented.         0x2ee990
UBOOL AddPartMesh(const FsPartInfo &Part, TArray<UStaticMesh *> &Meshes);

#endif // CAMPAIGN_GAME_OBJECTS_PART_MESHES_H
