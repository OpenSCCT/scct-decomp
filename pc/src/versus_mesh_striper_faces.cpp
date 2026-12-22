// versus_mesh_striper_faces.cpp -- the face list and the edge lists of the mesh striper

#include "versus_mesh_striper.h"

extern "C" int __cdecl printf(const char *Format, ...);

// FAKEMATCH: the original declares these two methods in MeshStriper itself;
// versus_mesh_striper.h does not have them.
class MeshStriperChecks : public MeshStriper {
public:
    bool IsRepeatedTriangle(unsigned short V0, unsigned short V1, unsigned short V2);
    bool HasFace(MeshFace *Face, MeshFaceList &Faces);
};

// FAKEMATCH: the original gives MeshEdge this constructor; versus_mesh_striper.h does not have it.
struct NewMeshEdge : public MeshEdge {
    NewMeshEdge(int InV0, int InV1)
    {
        V0 = InV0;
        V1 = InV1;
        Face0 = 0;
        Face1 = 0;
        NextV0 = 0;
        NextV1 = 0;
        References = 2;
    }
};

// The three functions before BuildFaces are recorded from other files. The original defined them
// ahead of it in one file: the compiler then knows that calls to them change no memory.

// MeshStriper::FindEdge
MeshEdge *MeshStriper::FindEdge(MeshEdgeList &Edges, int V0, int V1)
{
    MeshEdge *Edge = Edges[V0];
    while (Edge) {
        if (Edge->V0 == V0) {
            if (Edge->V1 == V1)
                return Edge;
            Edge = Edge->NextV0;
        } else {
            if (Edge->V0 == V1)
                return Edge;
            Edge = Edge->NextV1;
        }
    }
    return 0;
}

// MeshStriper::GetOtherFace: the face on the other side of an edge of Face.
MeshFace *MeshStriper::GetOtherFace(MeshEdgeList &Edges, int V0, int V1, const MeshFace *Face)
{
    MeshEdge *Edge = FindEdge(Edges, V0, V1);
    if (!Edge)
        return 0;
    return Edge->Face0 == Face ? Edge->Face1 : Edge->Face0;
}

// MeshStriper::HasFace: whether Faces has a face with the same vertices in the same order.
bool MeshStriperChecks::HasFace(MeshFace *Face, MeshFaceList &Faces)
{
    for (unsigned int i = 0; i < Faces.size(); i++) {
        if (Faces[i]->V0 == Face->V0 && Faces[i]->V1 == Face->V1 && Faces[i]->V2 == Face->V2)
            return true;
    }
    return false;
}

// MeshStriper::BuildFaces: makes a face of every triangle and enters its edges in the lists of their
// two vertices. A triangle that repeats an earlier one is dropped again.
void MeshStriper::BuildFaces(MeshFaceList &Faces, MeshEdgeList &Edges, unsigned short MaxIndex)
{
    MeshStriperChecks *Checks = static_cast<MeshStriperChecks *>(this);
    int TriangleCount = (int)Indices.size() / 3;
    Faces.reserve(TriangleCount);

    Edges.resize(MaxIndex + 1);
    int i;
    for (i = 0; i < MaxIndex + 1; i++)
        Edges[i] = 0;

    int Index = 0;
    for (i = 0; i < TriangleCount; i++) {
        bool bMayExist = true;
        bool bUpdated[3];
        bUpdated[0] = false;
        bUpdated[1] = false;
        bUpdated[2] = false;

        int V0 = Indices[Index++];
        int V1 = Indices[Index++];
        int V2 = Indices[Index++];
        if (Checks->IsRepeatedTriangle(V0, V1, V2))
            continue;

        MeshFace *Face = new MeshFace(V0, V1, V2);

        MeshEdge *Edge01 = FindEdge(Edges, V0, V1);
        if (!Edge01) {
            bMayExist = false;
            Edge01 = new NewMeshEdge(V0, V1);
            Edge01->NextV0 = Edges[V0];
            Edge01->NextV1 = Edges[V1];
            Edges[V0] = Edge01;
            Edges[V1] = Edge01;
            Edge01->Face0 = Face;
        } else {
            if (Edge01->Face1) {
                printf("BuildStripifyInfo: > 2 triangles on an edge... uncertain consequences\n");
            } else {
                Edge01->Face1 = Face;
                bUpdated[0] = true;
            }
        }

        MeshEdge *Edge12 = FindEdge(Edges, V1, V2);
        if (!Edge12) {
            bMayExist = false;
            Edge12 = new NewMeshEdge(V1, V2);
            Edge12->NextV0 = Edges[V1];
            Edge12->NextV1 = Edges[V2];
            Edges[V1] = Edge12;
            Edges[V2] = Edge12;
            Edge12->Face0 = Face;
        } else {
            if (Edge12->Face1) {
                printf("BuildStripifyInfo: > 2 triangles on an edge... uncertain consequences\n");
            } else {
                Edge12->Face1 = Face;
                bUpdated[1] = true;
            }
        }

        MeshEdge *Edge20 = FindEdge(Edges, V2, V0);
        if (!Edge20) {
            bMayExist = false;
            Edge20 = new NewMeshEdge(V2, V0);
            Edge20->NextV0 = Edges[V2];
            Edge20->NextV1 = Edges[V0];
            Edges[V2] = Edge20;
            Edges[V0] = Edge20;
            Edge20->Face0 = Face;
        } else {
            if (Edge20->Face1) {
                printf("BuildStripifyInfo: > 2 triangles on an edge... uncertain consequences\n");
            } else {
                Edge20->Face1 = Face;
                bUpdated[2] = true;
            }
        }

        if (bMayExist) {
            if (!Checks->HasFace(Face, Faces)) {
                Faces.push_back(Face);
            } else {
                delete Face;
                if (bUpdated[0])
                    Edge01->Face1 = 0;
                if (bUpdated[1])
                    Edge12->Face1 = 0;
                if (bUpdated[2])
                    Edge20->Face1 = 0;
            }
        } else {
            Faces.push_back(Face);
        }
    }
}
