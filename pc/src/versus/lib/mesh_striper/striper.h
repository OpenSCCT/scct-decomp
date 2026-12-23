#ifndef VERSUS_LIB_MESH_STRIPER_STRIPER_H
#define VERSUS_LIB_MESH_STRIPER_STRIPER_H

// The library that turns a list of triangles into triangle strips for the vertex cache.
// No name of it is in the program: every name here is invented.

#pragma warning(disable : 4786)

#include <set>
#include <string.h>
#include <vector>

struct MeshFace {
    MeshFace(int InV0, int InV1, int InV2)
        : V0(InV0), V1(InV1), V2(InV2), StripId(-1), TrialStripId(-1), TrialId(-1)
    {
    }

    int V0, V1, V2;
    int StripId;
    int TrialStripId;
    int TrialId;
};

struct MeshEdge {
    MeshEdge(int InV0, int InV1)
    {
        V0 = InV0;
        V1 = InV1;
        Face0 = 0;
        Face1 = 0;
        NextV0 = 0;
        NextV1 = 0;
        References = 2;
    }

    void Release()
    {
        if (--References == 0)
            delete this;
    }

    unsigned int References;
    MeshFace *Face0, *Face1;
    int V0, V1;
    MeshEdge *NextV0, *NextV1;
};

typedef std::vector<unsigned short> MeshIndexList;
typedef std::vector<int> MeshVertexList;
typedef std::vector<MeshFace *> MeshFaceList;
typedef std::vector<MeshEdge *> MeshEdgeList;

// The most recent vertices of a simulated vertex cache.
class MeshVertexCache {
public:
    MeshVertexCache(int Size)
    {
        EntryCount = Size;
        Entries = new int[EntryCount];
        for (int i = 0; i < EntryCount; i++)
            Entries[i] = -1;
    }

    ~MeshVertexCache()
    {
        delete[] Entries;
        Entries = 0;
    }

    bool Contains(int Vertex)
    {
        for (int i = 0; i < EntryCount; i++) {
            if (Entries[i] == Vertex)
                return true;
        }
        return false;
    }

    void Add(int Vertex)
    {
        for (int i = EntryCount - 2; i >= 0; i--)
            Entries[i + 1] = Entries[i];
        Entries[0] = Vertex;
    }

private:
    int *Entries;
    int EntryCount;
};

// Where a strip starts: a face, one of its edges and the direction along the edge.
struct MeshStripStart {
    MeshStripStart(MeshFace *InFace, MeshEdge *InEdge, bool bInToV1)
        : Face(InFace), Edge(InEdge), bToV1(bInToV1)
    {
    }

    MeshFace *Face;
    MeshEdge *Edge;
    bool bToV1;
};

class MeshStrip {
public:
    MeshStrip(const MeshStripStart &InStart, int InStripId, int InTrialId = -1)
        : Start(InStart), StripId(InStripId), TrialId(InTrialId), bUsed(false), RepeatedFaces(0)
    {
    }

    bool HasFace(const MeshFace *Face)
    {
        if (!Face)
            return false;
        if (TrialId >= 0)
            return Face->TrialStripId == StripId;
        return Face->StripId == StripId;
    }

    void MarkFace(MeshFace *Face)
    {
        if (TrialId >= 0) {
            Face->TrialId = TrialId;
            Face->TrialStripId = StripId;
        } else {
            Face->TrialId = -1;
            Face->StripId = StripId;
        }
    }

    // Whether a strip already has Face, or this trial has.
    bool IsMarked(const MeshFace *Face)
    {
        return Face->StripId >= 0 || (TrialId >= 0 && Face->TrialId == TrialId);
    }

    bool SharesEdge(const MeshFace *Face, MeshEdgeList &Edges);
    bool HasNewVertex(MeshFaceList &Faces, MeshFace *Face);
    void Build(MeshEdgeList &Edges, MeshFaceList &Faces);
    void Combine(const MeshFaceList &Forward, const MeshFaceList &Backward);

    MeshStripStart Start;
    MeshFaceList Faces;
    int StripId;
    int TrialId;
    bool bUsed;
    int RepeatedFaces;
};

typedef std::vector<MeshStrip *> MeshStripList;

class MeshStriper {
public:
    MeshStriper();
    ~MeshStriper();
    void Stripify(const MeshIndexList &InIndices, int InCacheSize, int InMinStripLength,
                  unsigned short MaxIndex, MeshStripList &OutStrips, MeshFaceList &OutFaces);
    void CreateStrips(const MeshStripList &Strips, MeshVertexList &OutVertices, bool bJoinStrips,
                      unsigned int &OutStripCount);

    static MeshEdge *FindEdge(MeshEdgeList &Edges, int V0, int V1);
    static MeshFace *GetOtherFace(MeshEdgeList &Edges, int V0, int V1, const MeshFace *Face);
    static bool IsRepeated(const MeshFace *Face);
    static int GetNewVertex(MeshFace *Face, MeshFace *Other);
    static void GetSharedVertices(MeshFace *Face, MeshFace *Previous, int *First, int *Second);

private:
    void BuildFaces(MeshFaceList &Faces, MeshEdgeList &Edges, unsigned short MaxIndex);
    void FindAllStrips(MeshStripList &Strips, MeshFaceList &Faces, MeshEdgeList &Edges,
                       int SampleCount);
    bool IsRepeatedTriangle(unsigned short V0, unsigned short V1, unsigned short V2);
    bool HasFace(MeshFace *Face, MeshFaceList &Faces);
    int FindFirstFace(MeshFaceList &Faces, MeshEdgeList &Edges);
    MeshFace *FindStartFace(MeshFaceList &Faces, MeshEdgeList &Edges);
    bool FindTraversal(MeshFaceList &Faces, MeshEdgeList &Edges, MeshStrip *Strip,
                       MeshStripStart &Start);
    void CommitStrips(MeshStripList &AllStrips, const MeshStripList &Strips);
    float GetAverageLength(const MeshStripList &Strips);
    void SplitStrips(MeshStripList &AllStrips, MeshStripList &OutStrips, MeshEdgeList &Edges,
                     MeshFaceList &OutFaces);
    void RemoveShortStrips(MeshStripList &AllStrips, MeshStripList &LongStrips,
                           MeshFaceList &OutFaces);
    void CacheFace(MeshVertexCache *Cache, MeshFace *Face);
    void CacheStrip(MeshVertexCache *Cache, MeshStrip *Strip);
    int CountCached(MeshVertexCache *Cache, MeshFace *Face);
    float GetCachedPerFace(MeshVertexCache *Cache, MeshStrip *Strip);
    int CountNeighbors(MeshFace *Face, MeshEdgeList &Edges);
    bool IsClockwise(MeshFace *Face, int V0, int V1);
    bool IsEven(int Count);

    MeshIndexList Indices;
    int CacheSize;
    int MinStripLength;
    float StartPosition;
    bool bFirstStart;
};

#endif
