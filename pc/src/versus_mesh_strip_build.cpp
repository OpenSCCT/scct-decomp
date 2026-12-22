// versus_mesh_strip_build.cpp -- grows one strip of the mesh striper from its first face

#include "versus_mesh_strip_checks.h"

extern "C" int __cdecl printf(const char *Format, ...);

// The three functions before IsMarked are recorded from other files. The original defined them
// ahead of Build in one file: the compiler then knows that calls to them change no memory.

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

// MeshStrip::HasNewVertex: whether Face has a vertex that no face in Faces has.
bool MeshStripChecks::HasNewVertex(MeshFaceList &Faces, MeshFace *Face)
{
    bool bV2 = false;
    bool bV1 = false;
    bool bV0 = false;
    for (unsigned int i = 0; i < Faces.size(); i++) {
        if (!bV0) {
            if (Faces[i]->V0 == Face->V0 || Faces[i]->V1 == Face->V0 || Faces[i]->V2 == Face->V0)
                bV0 = true;
        }
        if (!bV1) {
            if (Faces[i]->V0 == Face->V1 || Faces[i]->V1 == Face->V1 || Faces[i]->V2 == Face->V1)
                bV1 = true;
        }
        if (!bV2) {
            if (Faces[i]->V0 == Face->V2 || Faces[i]->V1 == Face->V2 || Faces[i]->V2 == Face->V2)
                bV2 = true;
        }
        if (bV0 && bV1 && bV2)
            return false;
    }
    return true;
}

// IsMarked: whether a strip already has Face, or this trial has.
static inline bool IsMarked(const MeshStrip &Strip, const MeshFace *Face)
{
    return Face->StripId >= 0 || (Strip.TrialId >= 0 && Face->TrialId == Strip.TrialId);
}

// GetNextIndex: the vertex of Face that is not one of the last two in Vertices.
static inline int GetNextIndex(const MeshIndexList &Vertices, const MeshFace *Face)
{
    int Count = Vertices.size();
    int V0 = Vertices[Count - 2];
    int V1 = Vertices[Count - 1];
    int FaceV0 = Face->V0;
    int FaceV1 = Face->V1;
    int FaceV2 = Face->V2;

    if (FaceV0 != V0 && FaceV0 != V1) {
        if ((FaceV1 != V0 && FaceV1 != V1) || (FaceV2 != V0 && FaceV2 != V1)) {
            printf("GetNextIndex: Triangle doesn't have all of its vertices\n");
            printf("GetNextIndex: Duplicate triangle probably got us derailed\n");
        }
        return FaceV0;
    }
    if (FaceV1 != V0 && FaceV1 != V1) {
        if ((FaceV0 != V0 && FaceV0 != V1) || (FaceV2 != V0 && FaceV2 != V1)) {
            printf("GetNextIndex: Triangle doesn't have all of its vertices\n");
            printf("GetNextIndex: Duplicate triangle probably got us derailed\n");
        }
        return FaceV1;
    }
    if (FaceV2 != V0 && FaceV2 != V1) {
        if ((FaceV0 != V0 && FaceV0 != V1) || (FaceV1 != V0 && FaceV1 != V1)) {
            printf("GetNextIndex: Triangle doesn't have all of its vertices\n");
            printf("GetNextIndex: Duplicate triangle probably got us derailed\n");
        }
        return FaceV2;
    }

    if (FaceV0 == FaceV1 || FaceV0 == FaceV2)
        return FaceV0;
    else if (FaceV1 == FaceV0 || FaceV1 == FaceV2)
        return FaceV1;
    else if (FaceV2 == FaceV0 || FaceV2 == FaceV1)
        return FaceV2;
    else
        return -1;
}

// MeshStrip::Build: follows the shared edges forward, then backward, from the first face.
void MeshStrip::Build(MeshEdgeList &Edges, MeshFaceList &)
{
    MeshIndexList Vertices;
    MeshFaceList Forward;
    MeshFaceList Backward;

    Forward.push_back(Start.Face);
    MarkFace(Start.Face);

    int V0 = Start.bToV1 ? Start.Edge->V0 : Start.Edge->V1;
    int V1 = Start.bToV1 ? Start.Edge->V1 : Start.Edge->V0;
    Vertices.push_back(V0);
    Vertices.push_back(V1);
    int V2 = GetNextIndex(Vertices, Start.Face);
    Vertices.push_back(V2);

    int Last0 = V1;
    int Last1 = V2;
    MeshFace *Next = MeshStriper::GetOtherFace(Edges, Last0, Last1, Start.Face);
    while (Next && !IsMarked(*this, Next)) {
        int New0 = Last1;
        int New1 = GetNextIndex(Vertices, Next);
        MeshFace *After = MeshStriper::GetOtherFace(Edges, New0, New1, Next);
        if (!After || IsMarked(*this, After)) {
            MeshFace *Turned = MeshStriper::GetOtherFace(Edges, Last0, New1, Next);
            if (Turned && !IsMarked(*this, Turned)) {
                MeshFace *Repeated = new MeshFace(Last0, Last1, Last0);
                Forward.push_back(Repeated);
                MarkFace(Repeated);
                Vertices.push_back(Last0);
                New0 = Last0;
                RepeatedFaces++;
            }
        }
        Forward.push_back(Next);
        MarkFace(Next);
        Vertices.push_back(New1);
        Last0 = New0;
        Last1 = New1;
        Next = MeshStriper::GetOtherFace(Edges, Last0, Last1, Next);
    }

    MeshFaceList AllFaces;
    for (unsigned int i = 0; i < Forward.size(); i++)
        AllFaces.push_back(Forward[i]);

    Vertices.resize(0);
    Vertices.push_back(V2);
    Vertices.push_back(V1);
    Vertices.push_back(V0);
    Last0 = V1;
    Last1 = V0;
    Next = MeshStriper::GetOtherFace(Edges, Last0, Last1, Start.Face);
    while (Next && !IsMarked(*this, Next) && static_cast<MeshStripChecks *>(this)->HasNewVertex(AllFaces, Next)) {
        int New0 = Last1;
        int New1 = GetNextIndex(Vertices, Next);
        MeshFace *After = MeshStriper::GetOtherFace(Edges, New0, New1, Next);
        if (!After || IsMarked(*this, After)) {
            MeshFace *Turned = MeshStriper::GetOtherFace(Edges, Last0, New1, Next);
            if (Turned && !IsMarked(*this, Turned)) {
                MeshFace *Repeated = new MeshFace(Last0, Last1, Last0);
                Backward.push_back(Repeated);
                MarkFace(Repeated);
                Vertices.push_back(Last0);
                New0 = Last0;
                RepeatedFaces++;
            }
        }
        Backward.push_back(Next);
        AllFaces.push_back(Next);
        MarkFace(Next);
        Vertices.push_back(New1);
        Last0 = New0;
        Last1 = New1;
        Next = MeshStriper::GetOtherFace(Edges, Last0, Last1, Next);
    }

    Combine(Forward, Backward);
}
