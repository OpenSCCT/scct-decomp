// versus_vertex_mesh_archive.cpp -- serialization of a vertex mesh
#include "versus_vertex_mesh_archive_types.h"

// UVertMesh::Serialize. The section lists are rebuilt from the mesh when a package is loaded.
void UVertMesh::Serialize(FArchive &Ar)
{
    ULodMesh::Serialize(Ar);
    Ar << VertexStream;
    Ar << Verts;
    Ar << unk_10c;
    Ar << AnimSeqs;
    Ar << Normals;
    Ar << FrameVerts;
    Ar << AnimFrames;
    Ar << BoundingBoxes;
    Ar << BoundingSpheres;
    if (!Ar.IsPersistent()) {
        Ar << unk_170[0];
        Ar << unk_170[1];
        Ar << unk_170[2];
        Ar << unk_170[3];
    }
}
