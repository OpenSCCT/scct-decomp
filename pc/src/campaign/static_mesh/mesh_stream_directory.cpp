// mesh_stream_directory.cpp -- the directory of a file with the vertices of static meshes
#include "mesh_stream_views.h"
#include "mesh_stream_maps.h"

// VIEW: the directory, to be joined with USMStreamer in engine/resource_streamers.h
class USMStreamer {
public:
    INT AddMesh(UStaticMesh *Mesh);
    INT AddMeshes(TArray<UStaticMesh *> &List);

    BYTE                             unk_0[0x38];
    TMap<FName, UStaticMesh *>       Meshes;            // 0x38
    TArray<FName>                    unk_4c;
    TArray<TArray<UStaticMesh *> >   ZoneMeshes;        // 0x58
};

// USMStreamer::AddMesh: notes the mesh under its name. The name of the function is invented.
INT USMStreamer::AddMesh(UStaticMesh *Mesh)
{
    Meshes.Set(Mesh->GetFName(), Mesh);
    return 1;
}

// USMStreamer::AddMeshes: notes all meshes of a list. The name of the function is invented.
INT USMStreamer::AddMeshes(TArray<UStaticMesh *> &List)
{
    for (INT i = 0; i < List.Num(); i++) {
        UStaticMesh *Mesh = List(i);
        Meshes.Set(Mesh->GetFName(), Mesh);
    }
    return 1;
}

typedef TArray<UStaticMesh *> MeshList;

// TArray<MeshList>::AddItem: a further list of meshes at the end; a cleared element is filled by assignment. The
// array is the one at 0x58.
template<> INT TArray<MeshList>::AddItem(const MeshList &Item)
{
    INT Index = AddZeroed();
    (*this)(Index) = Item;
    return Index;
}

// TArray<MeshList>::operator=: a copy of all lists of an array of lists of meshes
template TArray<MeshList> &TArray<MeshList>::operator=(const TArray<MeshList> &);
