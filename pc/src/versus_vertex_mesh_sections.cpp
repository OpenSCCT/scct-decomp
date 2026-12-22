// versus_vertex_mesh_sections.cpp -- splitting a vertex mesh into runs of one material
#include "versus_vertex_mesh.h"

// Invented accessors.
// FAKEMATCH: the original most likely reads Wedge.U and Wedge.V directly; reading them through a
// function's result gives the floating-point copy that the executable has.
inline FLOAT WedgeU(const FMeshWedge &Wedge) { return Wedge.U; }
inline FLOAT WedgeV(const FMeshWedge &Wedge) { return Wedge.V; }

// UVertMesh::BuildSections
INT UVertMesh::BuildSections()
{
    if (Sections.Num())
        return 0;

    VertexStream.Vertices.Empty();
    VertexStream.Vertices.Add(Wedges.Num());
    VertexStream.Revision++;
    for (INT i = 0; i < Wedges.Num(); i++) {
        FStreamVertex &Vertex = VertexStream.Vertices(i);
        Vertex.U = WedgeU(Wedges(i));
        Vertex.V = WedgeV(Wedges(i));
    }

    FSmoothSection *Section = 0;
    for (INT FaceIndex = 0; FaceIndex < Faces.Num(); FaceIndex++) {
        FMeshFace Face = Faces(FaceIndex);
        if (!Section || Face.MaterialIndex != Section->MaterialIndex) {
            Section = new(Sections) FSmoothSection;
            Section->FirstFace = FaceIndex;
            Section->MaterialIndex = Face.MaterialIndex;
            Section->MinIndex = 0;
            Section->MaxIndex = Wedges.Num() - 1;
            Section->NumFaces = 0;
        }
        Section->NumFaces++;
    }
    return 1;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
INT Driver_Sections(UVertMesh *Mesh)
{
    Escape(&GMalloc);
    return Mesh->BuildSections();
}
