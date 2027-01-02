// mesh_stream_directory.cpp -- the directory of a file with the vertices of static meshes
#include "mesh_stream_views.h"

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

// USMStreamer::CollectZoneMeshes: makes the lists of the meshes of all zones from the names. The name of the function is
// invented.
void USMStreamer::CollectZoneMeshes()
{
    ZoneMeshes.Empty();
    for (INT i = 0; i < ZoneNames.Num(); i++) {
        TArray<FName> &Names = ZoneNames(i);
        TArray<UStaticMesh *> List;
        for (INT j = 0; j < Names.Num(); j++) {
            FName Name = Names(j);
            UStaticMesh *Mesh = Meshes.FindRef(Name);
            if (Mesh && Mesh != (UStaticMesh *)0xdeadf00f)
                List.AddItem(Mesh);
        }
        INT Index = ZoneMeshes.AddZeroed();
        ZoneMeshes(Index) = List;
    }
}

// USMStreamer::operator=: a copy of the whole directory
USMStreamer &USMStreamer::operator=(const USMStreamer &Other)
{
    FStreamDirectory::operator=(Other);
    Meshes = Other.Meshes;
    ZoneNames = Other.ZoneNames;
    ZoneMeshes = Other.ZoneMeshes;
    return *this;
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
