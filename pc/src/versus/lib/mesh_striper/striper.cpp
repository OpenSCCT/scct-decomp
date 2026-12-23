// striper.cpp -- turns triangle lists into triangle strips for the vertex cache

#include "striper.h"
#include "primitive_group.h"
#include "striper_settings.h"
#include "face_set.h"

// GenerateMeshStrips: strips, then one list of the faces that joined no strip.
void GenerateMeshStrips(const unsigned short *InIndices, unsigned int IndexCount,
                        MeshPrimitiveGroup **OutGroups, unsigned short *OutGroupCount)
{
    MeshIndexList Indices;
    Indices.resize(IndexCount);
    unsigned short MaxIndex = 0;
    unsigned int i;
    for (i = 0; i < IndexCount; i++) {
        Indices[i] = InIndices[i];
        if (InIndices[i] > MaxIndex)
            MaxIndex = InIndices[i];
    }

    MeshStripList Strips;
    MeshFaceList Faces;
    MeshStriper Striper;
    Striper.Stripify(Indices, GMeshCacheSize, GMeshMinStripLength, MaxIndex, Strips, Faces);

    MeshVertexList Vertices;
    unsigned int StripCount = 0;
    if (GbMeshListsOnly) {
        *OutGroupCount = 1;
        *OutGroups = new MeshPrimitiveGroup[1];
        MeshPrimitiveGroup *Groups = *OutGroups;

        unsigned int ListCount = 0;
        for (i = 0; i < Strips.size(); i++)
            ListCount += Strips[i]->Faces.size() * 3;
        ListCount += Faces.size() * 3;

        Groups[0].Type = MESH_TriangleList;
        Groups[0].IndexCount = ListCount;
        Groups[0].Indices = new unsigned short[ListCount];

        unsigned int Index = 0;
        for (i = 0; i < Strips.size(); i++) {
            for (unsigned int j = 0; j < Strips[i]->Faces.size(); j++) {
                if (!MeshStriper::IsRepeated(Strips[i]->Faces[j])) {
                    Groups[0].Indices[Index++] = Strips[i]->Faces[j]->V0;
                    Groups[0].Indices[Index++] = Strips[i]->Faces[j]->V1;
                    Groups[0].Indices[Index++] = Strips[i]->Faces[j]->V2;
                } else {
                    Groups[0].IndexCount -= 3;
                }
            }
        }
        for (i = 0; i < Faces.size(); i++) {
            Groups[0].Indices[Index++] = Faces[i]->V0;
            Groups[0].Indices[Index++] = Faces[i]->V1;
            Groups[0].Indices[Index++] = Faces[i]->V2;
        }
    } else {
        Striper.CreateStrips(Strips, Vertices, GbMeshJoinStrips, StripCount);

        *OutGroupCount = StripCount;
        if (Faces.size() != 0)
            (*OutGroupCount)++;
        *OutGroups = new MeshPrimitiveGroup[*OutGroupCount];
        MeshPrimitiveGroup *Groups = *OutGroups;

        int Start = 0;
        for (unsigned int StripIndex = 0; StripIndex < StripCount; StripIndex++) {
            int Length;
            if (!GbMeshJoinStrips) {
                for (i = Start; i < Vertices.size(); i++) {
                    if (Vertices[i] == -1)
                        break;
                }
                Length = i - Start;
            } else {
                Length = Vertices.size();
            }

            Groups[StripIndex].Type = MESH_TriangleStrip;
            Groups[StripIndex].Indices = new unsigned short[Length];
            Groups[StripIndex].IndexCount = Length;
            int Index = 0;
            for (int j = Start; j < Start + Length; j++)
                Groups[StripIndex].Indices[Index++] = Vertices[j];
            Start += Length + 1;
        }

        if (Faces.size() != 0) {
            int List = *OutGroupCount - 1;
            Groups[List].Type = MESH_TriangleList;
            Groups[List].Indices = new unsigned short[Faces.size() * 3];
            Groups[List].IndexCount = Faces.size() * 3;
            int Index = 0;
            for (i = 0; i < Faces.size(); i++) {
                Groups[List].Indices[Index++] = Faces[i]->V0;
                Groups[List].Indices[Index++] = Faces[i]->V1;
                Groups[List].Indices[Index++] = Faces[i]->V2;
            }
        }
    }

    for (i = 0; i < Strips.size(); i++) {
        for (unsigned int j = 0; j < Strips[i]->Faces.size(); j++) {
            delete Strips[i]->Faces[j];
            Strips[i]->Faces[j] = 0;
        }
        delete Strips[i];
        Strips[i] = 0;
    }
    for (i = 0; i < Faces.size(); i++) {
        delete Faces[i];
        Faces[i] = 0;
    }
}

// The triangle list.
template class std::vector<unsigned short>;

// MeshStriper::MeshStriper
MeshStriper::MeshStriper()
{
}

// MeshStriper::~MeshStriper
MeshStriper::~MeshStriper()
{
}

#define max(a, b) (((a) > (b)) ? (a) : (b))

// SwapVertices
inline void SwapVertices(int &A, int &B)
{
    int Swapped = A;
    A = B;
    B = Swapped;
}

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

// MeshStriper::GetOtherFace
MeshFace *MeshStriper::GetOtherFace(MeshEdgeList &Edges, int V0, int V1, const MeshFace *Face)
{
    MeshEdge *Edge = FindEdge(Edges, V0, V1);
    if (!Edge && V0 == V1)
        return 0;
    return Edge->Face0 == Face ? Edge->Face1 : Edge->Face0;
}

// MeshStriper::HasFace: whether Faces holds a face with the vertices of Face.
bool MeshStriper::HasFace(MeshFace *Face, MeshFaceList &Faces)
{
    for (unsigned int i = 0; i < Faces.size(); i++) {
        if (Faces[i]->V0 == Face->V0 && Faces[i]->V1 == Face->V1 && Faces[i]->V2 == Face->V2)
            return true;
    }
    return false;
}

// MeshStriper::FindFirstFace: the index of the face with the fewest neighbors, or -1 when no face
// lies on a border.
int MeshStriper::FindFirstFace(MeshFaceList &Faces, MeshEdgeList &Edges)
{
    int MostMissing = -1;
    int BestIndex = -1;
    for (unsigned int i = 0; i < Faces.size(); i++) {
        MeshFace *Face = Faces[i];
        int Missing = 0;
        if (!GetOtherFace(Edges, Face->V0, Face->V1, Face))
            Missing++;
        if (!GetOtherFace(Edges, Face->V1, Face->V2, Face))
            Missing++;
        if (!GetOtherFace(Edges, Face->V2, Face->V0, Face))
            Missing++;
        if (Missing > MostMissing) {
            MostMissing = Missing;
            BestIndex = i;
        }
    }
    if (MostMissing == 0)
        return -1;
    return BestIndex;
}

// MeshStriper::FindStartFace: the next face that no strip has, from a position that moves on.
MeshFace *MeshStriper::FindStartFace(MeshFaceList &Faces, MeshEdgeList &Edges)
{
    MeshFace *Result = 0;
    int Count = Faces.size();
    int Start;
    if (bFirstStart) {
        Start = FindFirstFace(Faces, Edges);
        bFirstStart = false;
    } else {
        Start = (int)(((float)Count - 1.0f) * StartPosition);
    }
    if (Start == -1)
        Start = (int)(((float)Count - 1.0f) * StartPosition);

    int Index = Start;
    do {
        if (Faces[Index]->StripId < 0) {
            Result = Faces[Index];
            break;
        }
        if (++Index >= Count)
            Index = 0;
    } while (Index != Start);

    StartPosition += 0.1f;
    if (StartPosition > 1.0f)
        StartPosition = 0.05f;
    return Result;
}

// MeshStriper::GetNewVertex: the vertex of Other that Face does not have, or -1.
int MeshStriper::GetNewVertex(MeshFace *Face, MeshFace *Other)
{
    if (Other->V0 != Face->V0 && Other->V0 != Face->V1 && Other->V0 != Face->V2)
        return Other->V0;
    if (Other->V1 != Face->V0 && Other->V1 != Face->V1 && Other->V1 != Face->V2)
        return Other->V1;
    if (Other->V2 != Face->V0 && Other->V2 != Face->V1 && Other->V2 != Face->V2)
        return Other->V2;
    return -1;
}

// MeshStriper::GetSharedVertices
void MeshStriper::GetSharedVertices(MeshFace *Face, MeshFace *Previous, int *First, int *Second)
{
    *First = -1;
    *Second = -1;

    if (Previous->V0 == Face->V0 || Previous->V0 == Face->V1 || Previous->V0 == Face->V2) {
        if (*First == -1) {
            *First = Previous->V0;
        } else {
            *Second = Previous->V0;
            return;
        }
    }
    if (Previous->V1 == Face->V0 || Previous->V1 == Face->V1 || Previous->V1 == Face->V2) {
        if (*First == -1) {
            *First = Previous->V1;
        } else {
            *Second = Previous->V1;
            return;
        }
    }
    if (Previous->V2 == Face->V0 || Previous->V2 == Face->V1 || Previous->V2 == Face->V2) {
        if (*First == -1)
            *First = Previous->V2;
        else
            *Second = Previous->V2;
    }
}

// MeshStrip::Combine
void MeshStrip::Combine(const MeshFaceList &Forward, const MeshFaceList &Backward)
{
    int i;
    for (i = Backward.size() - 1; i >= 0; i--)
        Faces.push_back(Backward[i]);

    int Count = Forward.size();
    for (i = 0; i < Count; i++)
        Faces.push_back(Forward[i]);
}

// MeshStrip::SharesEdge
bool MeshStrip::SharesEdge(const MeshFace *Face, MeshEdgeList &Edges)
{
    MeshEdge *Edge = MeshStriper::FindEdge(Edges, Face->V0, Face->V1);
    if (HasFace(Edge->Face0) || HasFace(Edge->Face1))
        return true;

    Edge = MeshStriper::FindEdge(Edges, Face->V1, Face->V2);
    if (HasFace(Edge->Face0) || HasFace(Edge->Face1))
        return true;

    Edge = MeshStriper::FindEdge(Edges, Face->V2, Face->V0);
    if (HasFace(Edge->Face0) || HasFace(Edge->Face1))
        return true;

    return false;
}

// MeshStriper::CommitStrips
void MeshStriper::CommitStrips(MeshStripList &AllStrips, const MeshStripList &Strips)
{
    int StripCount = Strips.size();
    for (int i = 0; i < StripCount; i++) {
        MeshStrip *Strip = Strips[i];
        Strip->TrialId = -1;
        AllStrips.push_back(Strip);

        const MeshFaceList &Faces = Strips[i]->Faces;
        int FaceCount = Faces.size();
        for (int j = 0; j < FaceCount; j++)
            Strip->MarkFace(Faces[j]);
    }
}

// MeshStriper::FindTraversal: the face and edge from which another strip can run beside Strip.
bool MeshStriper::FindTraversal(MeshFaceList &Faces, MeshEdgeList &Edges, MeshStrip *Strip,
                                MeshStripStart &Start)
{
    int Vertex = Strip->Start.bToV1 ? Strip->Start.Edge->V1 : Strip->Start.Edge->V0;
    MeshFace *Next = 0;
    MeshEdge *Edge = Edges[Vertex];
    while (Edge) {
        MeshFace *Face0 = Edge->Face0;
        MeshFace *Face1 = Edge->Face1;
        if (Face0 && !Strip->HasFace(Face0) && Face1 && !Strip->IsMarked(Face1)) {
            Next = Face1;
            break;
        }
        if (Face1 && !Strip->HasFace(Face1) && Face0 && !Strip->IsMarked(Face0)) {
            Next = Face0;
            break;
        }
        Edge = Edge->V0 == Vertex ? Edge->NextV0 : Edge->NextV1;
    }

    Start.Face = Next;
    Start.Edge = Edge;
    if (Edge) {
        if (Strip->SharesEdge(Next, Edges))
            Start.bToV1 = Edge->V0 == Vertex;
        else
            Start.bToV1 = Edge->V1 == Vertex;
    }
    return Next != 0;
}

// MeshStriper::RemoveShortStrips
void MeshStriper::RemoveShortStrips(MeshStripList &AllStrips, MeshStripList &LongStrips,
                                    MeshFaceList &OutFaces)
{
    OutFaces.clear();
    LongStrips.clear();

    MeshFaceList Faces;
    for (unsigned int i = 0; i < AllStrips.size(); i++) {
        if (AllStrips[i]->Faces.size() < MinStripLength) {
            for (unsigned int j = 0; j < AllStrips[i]->Faces.size(); j++)
                Faces.push_back(AllStrips[i]->Faces[j]);
            delete AllStrips[i];
        } else {
            LongStrips.push_back(AllStrips[i]);
        }
    }

    if (Faces.size()) {
        bool *bTaken = new bool[Faces.size()];
        memset(bTaken, 0, Faces.size() * sizeof(bool));

        MeshVertexCache *Cache = new MeshVertexCache(CacheSize);
        int BestIndex;
        while (true) {
            int BestCount = -1;
            for (unsigned int i = 0; i < Faces.size(); i++) {
                if (bTaken[i])
                    continue;
                int Count = CountCached(Cache, Faces[i]);
                if (Count > BestCount) {
                    BestCount = Count;
                    BestIndex = i;
                }
            }
            if ((float)BestCount == -1.0f)
                break;
            bTaken[BestIndex] = true;
            CacheFace(Cache, Faces[BestIndex]);
            OutFaces.push_back(Faces[BestIndex]);
        }

        delete Cache;
        delete[] bTaken;
    }
}

// MeshStriper::IsEven
bool MeshStriper::IsEven(int Count)
{
    return Count % 2 == 0;
}

// MeshStriper::IsClockwise
bool MeshStriper::IsClockwise(MeshFace *Face, int V0, int V1)
{
    if (Face->V0 == V0)
        return Face->V1 == V1;
    if (Face->V1 == V0)
        return Face->V2 == V1;
    return Face->V0 == V1;
}

// MeshStriper::CreateStrips
void MeshStriper::CreateStrips(const MeshStripList &Strips, MeshVertexList &OutVertices,
                               bool bJoinStrips, unsigned int &OutStripCount)
{
    MeshFace Last(0, 0, 0);
    int StripCount = Strips.size();
    int SeparatorCount = 0;

    for (int i = 0; i < StripCount; i++) {
        MeshStrip *Strip = Strips[i];
        int FaceCount = Strip->Faces.size();

        {
            MeshFace First(Strip->Faces[0]->V0, Strip->Faces[0]->V1, Strip->Faces[0]->V2);
            if (FaceCount > 1) {
                int NewVertex = GetNewVertex(Strip->Faces[1], &First);
                if (NewVertex == First.V1) {
                    SwapVertices(First.V0, First.V1);
                } else if (NewVertex == First.V2) {
                    SwapVertices(First.V0, First.V2);
                }

                if (FaceCount > 2) {
                    if (IsRepeated(Strip->Faces[1])) {
                        int Pivot = Strip->Faces[1]->V1;
                        if (First.V1 == Pivot)
                            SwapVertices(First.V1, First.V2);
                    } else {
                        int Shared0, Shared1;
                        GetSharedVertices(Strip->Faces[2], &First, &Shared0, &Shared1);
                        if (Shared0 == First.V1 && Shared1 == -1)
                            SwapVertices(First.V1, First.V2);
                    }
                }
            }

            if (i == 0 || !bJoinStrips) {
                if (!IsClockwise(Strip->Faces[0], First.V0, First.V1))
                    OutVertices.push_back(First.V0);
            } else {
                OutVertices.push_back(First.V0);
                if (IsEven(OutVertices.size() - SeparatorCount) !=
                    IsClockwise(Strip->Faces[0], First.V0, First.V1))
                    OutVertices.push_back(First.V0);
            }

            OutVertices.push_back(First.V0);
            OutVertices.push_back(First.V1);
            OutVertices.push_back(First.V2);
            Last = First;
        }

        for (int j = 1; j < FaceCount; j++) {
            int NewVertex = GetNewVertex(&Last, Strip->Faces[j]);
            if (NewVertex != -1) {
                OutVertices.push_back(NewVertex);
                Last.V0 = Last.V1;
                Last.V1 = Last.V2;
                Last.V2 = NewVertex;
            } else {
                OutVertices.push_back(Strip->Faces[j]->V2);
                Last.V0 = Strip->Faces[j]->V0;
                Last.V1 = Strip->Faces[j]->V1;
                Last.V2 = Strip->Faces[j]->V2;
            }
        }

        if (bJoinStrips) {
            if (i != StripCount - 1)
                OutVertices.push_back(Last.V2);
        } else {
            OutVertices.push_back(-1);
            SeparatorCount++;
            OutStripCount++;
        }

        Last.V0 = Last.V1;
        Last.V1 = Last.V2;
    }

    if (bJoinStrips)
        OutStripCount = 1;
}

// MeshStriper::Stripify
void MeshStriper::Stripify(const MeshIndexList &InIndices, int InCacheSize, int InMinStripLength,
                           unsigned short MaxIndex, MeshStripList &OutStrips,
                           MeshFaceList &OutFaces)
{
    StartPosition = 0.0f;
    bFirstStart = true;
    CacheSize = max(1, InCacheSize - 6);
    MinStripLength = InMinStripLength;
    Indices = InIndices;

    MeshFaceList Faces;
    MeshEdgeList Edges;
    BuildFaces(Faces, Edges, MaxIndex);

    MeshStripList AllStrips;
    FindAllStrips(AllStrips, Faces, Edges, 10);
    SplitStrips(AllStrips, OutStrips, Edges, OutFaces);

    unsigned int i;
    for (i = 0; i < AllStrips.size(); i++)
        delete AllStrips[i];

    for (i = 0; i < Edges.size(); i++) {
        MeshEdge *Edge = Edges[i];
        while (Edge) {
            MeshEdge *Next = Edge->V0 == i ? Edge->NextV0 : Edge->NextV1;
            Edge->Release();
            Edge = Next;
        }
    }
}

// MeshStriper::IsRepeated
bool MeshStriper::IsRepeated(const MeshFace *Face)
{
    if (Face->V0 == Face->V1)
        return true;
    if (Face->V0 == Face->V2)
        return true;
    if (Face->V1 == Face->V2)
        return true;
    return false;
}

// MeshStriper::IsRepeatedTriangle: whether the triangle names a vertex twice.
bool MeshStriper::IsRepeatedTriangle(unsigned short V0, unsigned short V1, unsigned short V2)
{
    if (V0 == V1)
        return true;
    if (V0 == V2)
        return true;
    if (V1 == V2)
        return true;
    return false;
}

// MeshStriper::SplitStrips
void MeshStriper::SplitStrips(MeshStripList &AllStrips, MeshStripList &OutStrips,
                              MeshEdgeList &Edges, MeshFaceList &OutFaces)
{
    int MaxLength = CacheSize;
    MeshStripList Pieces;
    MeshStrip *Piece;
    int j;

    for (int StripIndex = 0; StripIndex < AllStrips.size(); StripIndex++) {
        MeshStripStart Start(0, 0, false);

        int FaceCount = 0;
        for (int Index = 0; Index < AllStrips[StripIndex]->Faces.size(); Index++) {
            if (!IsRepeated(AllStrips[StripIndex]->Faces[Index]))
                FaceCount++;
        }

        if (FaceCount > MaxLength) {
            int PieceCount = FaceCount / MaxLength;
            int LeftoverCount = FaceCount % MaxLength;
            int RepeatedCount = 0;

            for (j = 0; j < PieceCount; j++) {
                Piece = new MeshStrip(Start, 0, -1);
                int FaceIndex = j * MaxLength + RepeatedCount;
                bool bFirst = true;
                while (FaceIndex < MaxLength + j * MaxLength + RepeatedCount) {
                    if (IsRepeated(AllStrips[StripIndex]->Faces[FaceIndex])) {
                        RepeatedCount++;
                        if ((FaceIndex + 1 != MaxLength + j * MaxLength + RepeatedCount ||
                             (j == PieceCount - 1 && LeftoverCount < 4 && LeftoverCount > 0)) &&
                            !bFirst)
                            Piece->Faces.push_back(AllStrips[StripIndex]->Faces[FaceIndex++]);
                        else
                            FaceIndex++;
                    } else {
                        Piece->Faces.push_back(AllStrips[StripIndex]->Faces[FaceIndex++]);
                        bFirst = false;
                    }
                }

                if (j == PieceCount - 1) {
                    if (LeftoverCount < 4 && LeftoverCount > 0) {
                        int Count = 0;
                        while (Count < LeftoverCount) {
                            if (!IsRepeated(AllStrips[StripIndex]->Faces[FaceIndex])) {
                                Piece->Faces.push_back(AllStrips[StripIndex]->Faces[FaceIndex++]);
                                Count++;
                            } else {
                                Piece->Faces.push_back(AllStrips[StripIndex]->Faces[FaceIndex++]);
                                RepeatedCount++;
                            }
                        }
                        LeftoverCount = 0;
                    }
                }
                Pieces.push_back(Piece);
            }

            int FaceIndex = j * MaxLength + RepeatedCount;
            if (LeftoverCount != 0) {
                Piece = new MeshStrip(Start, 0, -1);
                int Count = 0;
                bool bFirst = true;
                while (Count < LeftoverCount) {
                    if (!IsRepeated(AllStrips[StripIndex]->Faces[FaceIndex])) {
                        Count++;
                        bFirst = false;
                        Piece->Faces.push_back(AllStrips[StripIndex]->Faces[FaceIndex++]);
                    } else if (!bFirst) {
                        Piece->Faces.push_back(AllStrips[StripIndex]->Faces[FaceIndex++]);
                    } else {
                        FaceIndex++;
                    }
                }
                Pieces.push_back(Piece);
            }
        } else {
            Piece = new MeshStrip(Start, 0, -1);
            for (j = 0; j < AllStrips[StripIndex]->Faces.size(); j++)
                Piece->Faces.push_back(AllStrips[StripIndex]->Faces[j]);
            Pieces.push_back(Piece);
        }
    }

    MeshStripList LongStrips;
    RemoveShortStrips(Pieces, LongStrips, OutFaces);
    OutStrips.clear();

    if (LongStrips.size() != 0) {
        MeshVertexCache *Cache = new MeshVertexCache(CacheSize);
        int FirstIndex = 0;
        float LowestCost = 10000.0f;
        int i;
        for (i = 0; i < LongStrips.size(); i++) {
            int NeighborCount = 0;
            for (int Index = 0; Index < LongStrips[i]->Faces.size(); Index++)
                NeighborCount += CountNeighbors(LongStrips[i]->Faces[Index], Edges);
            float Cost = (float)NeighborCount / (float)LongStrips[i]->Faces.size();
            if (Cost < LowestCost) {
                LowestCost = Cost;
                FirstIndex = i;
            }
        }

        CacheStrip(Cache, LongStrips[FirstIndex]);
        OutStrips.push_back(LongStrips[FirstIndex]);
        LongStrips[FirstIndex]->bUsed = true;
        bool bWantClockwise = LongStrips[FirstIndex]->Faces.size() % 2 == 0;

        int BestIndex;
        while (true) {
            float BestHits = -1.0f;
            for (i = 0; i < LongStrips.size(); i++) {
                if (LongStrips[i]->bUsed)
                    continue;
                float Hits = GetCachedPerFace(Cache, LongStrips[i]);
                if (Hits > BestHits) {
                    BestHits = Hits;
                    BestIndex = i;
                } else if (Hits >= BestHits) {
                    MeshStrip *Strip = LongStrips[i];
                    int FaceCount = Strip->Faces.size();
                    MeshFace First(Strip->Faces[0]->V0, Strip->Faces[0]->V1, Strip->Faces[0]->V2);
                    if (FaceCount > 1) {
                        int NewVertex = GetNewVertex(Strip->Faces[1], &First);
                        if (NewVertex == First.V1) {
                            SwapVertices(First.V0, First.V1);
                        } else if (NewVertex == First.V2) {
                            SwapVertices(First.V0, First.V2);
                        }

                        if (FaceCount > 2) {
                            int Shared0, Shared1;
                            GetSharedVertices(Strip->Faces[2], &First, &Shared0, &Shared1);
                            if (Shared0 == First.V1 && Shared1 == -1)
                                SwapVertices(First.V1, First.V2);
                        }
                    }

                    if (bWantClockwise == IsClockwise(Strip->Faces[0], First.V0, First.V1))
                        BestIndex = i;
                }
            }

            if (BestHits == -1.0f)
                break;
            LongStrips[BestIndex]->bUsed = true;
            CacheStrip(Cache, LongStrips[BestIndex]);
            OutStrips.push_back(LongStrips[BestIndex]);
            bWantClockwise =
                LongStrips[BestIndex]->Faces.size() % 2 == 0 ? bWantClockwise : !bWantClockwise;
        }

        delete Cache;
    }
}

// MeshStriper::CacheStrip
void MeshStriper::CacheStrip(MeshVertexCache *Cache, MeshStrip *Strip)
{
    for (unsigned int i = 0; i < Strip->Faces.size(); i++) {
        if (!Cache->Contains(Strip->Faces[i]->V0))
            Cache->Add(Strip->Faces[i]->V0);
        if (!Cache->Contains(Strip->Faces[i]->V1))
            Cache->Add(Strip->Faces[i]->V1);
        if (!Cache->Contains(Strip->Faces[i]->V2))
            Cache->Add(Strip->Faces[i]->V2);
    }
}

// MeshStriper::CacheFace
void MeshStriper::CacheFace(MeshVertexCache *Cache, MeshFace *Face)
{
    if (!Cache->Contains(Face->V0))
        Cache->Add(Face->V0);
    if (!Cache->Contains(Face->V1))
        Cache->Add(Face->V1);
    if (!Cache->Contains(Face->V2))
        Cache->Add(Face->V2);
}

// MeshStriper::GetCachedPerFace
float MeshStriper::GetCachedPerFace(MeshVertexCache *Cache, MeshStrip *Strip)
{
    int CachedCount = 0;
    int FaceCount = 0;
    for (unsigned int i = 0; i < Strip->Faces.size(); i++) {
        if (Cache->Contains(Strip->Faces[i]->V0))
            CachedCount++;
        if (Cache->Contains(Strip->Faces[i]->V1))
            CachedCount++;
        if (Cache->Contains(Strip->Faces[i]->V2))
            CachedCount++;
        FaceCount++;
    }
    return (float)CachedCount / (float)FaceCount;
}

// MeshStriper::CountCached
int MeshStriper::CountCached(MeshVertexCache *Cache, MeshFace *Face)
{
    int CachedCount = 0;
    if (Cache->Contains(Face->V0))
        CachedCount++;
    if (Cache->Contains(Face->V1))
        CachedCount++;
    if (Cache->Contains(Face->V2))
        CachedCount++;
    return CachedCount;
}

// MeshStriper::CountNeighbors
int MeshStriper::CountNeighbors(MeshFace *Face, MeshEdgeList &Edges)
{
    int NeighborCount = 0;
    if (GetOtherFace(Edges, Face->V0, Face->V1, Face))
        NeighborCount++;
    if (GetOtherFace(Edges, Face->V1, Face->V2, Face))
        NeighborCount++;
    if (GetOtherFace(Edges, Face->V2, Face->V0, Face))
        NeighborCount++;
    return NeighborCount;
}

// MeshStriper::GetAverageLength
float MeshStriper::GetAverageLength(const MeshStripList &Strips)
{
    int FaceCount = 0;
    int StripCount = Strips.size();
    for (int i = 0; i < StripCount; i++) {
        MeshStrip *Strip = Strips[i];
        FaceCount += Strip->Faces.size() - Strip->RepeatedFaces;
    }
    float Divisor = (float)StripCount;
    return (float)FaceCount / Divisor;
}

// MeshStrip::HasNewVertex: whether Face has a vertex that no face in Faces has.
bool MeshStrip::HasNewVertex(MeshFaceList &Faces, MeshFace *Face)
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

// MeshStriper::FindAllStrips
void MeshStriper::FindAllStrips(MeshStripList &Strips, MeshFaceList &Faces, MeshEdgeList &Edges,
                                int SampleCount)
{
    int NextStripId = 0;
    int NextTrialId = 0;
    bool bDone = false;

    while (!bDone) {
        MeshStripList *Trials = new MeshStripList[SampleCount * 6];
        int NextTrial = 0;
        MeshFaceSet StartFaces;

        int i;
        for (i = 0; i < SampleCount; i++) {
            MeshFace *Face = FindStartFace(Faces, Edges);
            if (!Face) {
                bDone = true;
                break;
            }
            if (StartFaces.find(Face) != StartFaces.end())
                continue;
            StartFaces.insert(Face);

            MeshEdge *Edge01 = FindEdge(Edges, Face->V0, Face->V1);
            MeshStrip *Strip01 = new MeshStrip(MeshStripStart(Face, Edge01, true),
                                              NextStripId++, NextTrialId++);
            Trials[NextTrial++].push_back(Strip01);

            MeshEdge *Edge10 = FindEdge(Edges, Face->V0, Face->V1);
            MeshStrip *Strip10 = new MeshStrip(MeshStripStart(Face, Edge10, false),
                                              NextStripId++, NextTrialId++);
            Trials[NextTrial++].push_back(Strip10);

            MeshEdge *Edge12 = FindEdge(Edges, Face->V1, Face->V2);
            MeshStrip *Strip12 = new MeshStrip(MeshStripStart(Face, Edge12, true),
                                              NextStripId++, NextTrialId++);
            Trials[NextTrial++].push_back(Strip12);

            MeshEdge *Edge21 = FindEdge(Edges, Face->V1, Face->V2);
            MeshStrip *Strip21 = new MeshStrip(MeshStripStart(Face, Edge21, false),
                                              NextStripId++, NextTrialId++);
            Trials[NextTrial++].push_back(Strip21);

            MeshEdge *Edge20 = FindEdge(Edges, Face->V2, Face->V0);
            MeshStrip *Strip20 = new MeshStrip(MeshStripStart(Face, Edge20, true),
                                              NextStripId++, NextTrialId++);
            Trials[NextTrial++].push_back(Strip20);

            MeshEdge *Edge02 = FindEdge(Edges, Face->V2, Face->V0);
            MeshStrip *Strip02 = new MeshStrip(MeshStripStart(Face, Edge02, false),
                                              NextStripId++, NextTrialId++);
            Trials[NextTrial++].push_back(Strip02);
        }

        int TrialCount = NextTrial;
        for (i = 0; i < TrialCount; i++) {
            Trials[i][0]->Build(Edges, Faces);
            MeshStripStart Start(0, 0, false);
            int TrialId = Trials[i][0]->TrialId;
            MeshStrip *Strip = Trials[i][0];
            while (FindTraversal(Faces, Edges, Strip, Start)) {
                Strip = new MeshStrip(Start, NextStripId++, TrialId);
                Strip->Build(Edges, Faces);
                Trials[i].push_back(Strip);
            }
        }

        int BestTrial = 0;
        double BestValue = 0.0;
        for (i = 0; i < TrialCount; i++) {
            const float LengthWeight = 1.0f;
            const float CountWeight = 0.0f;
            float Length = GetAverageLength(Trials[i]);
            float Count = (float)Trials[i].size();
            float Value = Length * LengthWeight + Count * CountWeight;
            if (Value > BestValue) {
                BestValue = Value;
                BestTrial = i;
            }
        }

        CommitStrips(Strips, Trials[BestTrial]);

        for (i = 0; i < TrialCount; i++) {
            if (i == BestTrial)
                continue;
            int StripCount = Trials[i].size();
            for (int j = 0; j < StripCount; j++) {
                MeshStrip *Strip = Trials[i][j];
                delete Strip;
            }
        }

        delete[] Trials;
    }
}

template class std::set<MeshFace *>;

// CountDistinctFaces -- uses each member of the set the way the striper does (invented: the
// driver; MeshStriper::FindAllStrips is the retail user)
int CountDistinctFaces(MeshFace **Faces, int FaceCount) {
    MeshFaceSet First;
    MeshFaceSet Second;
    MeshFaceSet Third;
    MeshFaceSet Fourth;
    for (int i = 0; i < FaceCount; i++) {
        if (First.find(Faces[i]) == First.end())
            First.insert(Faces[i]);
        else if (Second.find(Faces[i]) == Second.end())
            Second.insert(Faces[i]);
        else if (Third.find(Faces[i]) == Third.end())
            Third.insert(Faces[i]);
        else
            Fourth.insert(Faces[i]);
    }
    Second.erase(Second.begin(), Second.end());
    Third.erase(Third.begin(), Third.end());
    return First.size();
}
