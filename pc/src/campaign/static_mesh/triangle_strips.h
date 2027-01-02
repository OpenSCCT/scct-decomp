// triangle_strips.h -- turns a list of triangles into strips that suit the vertex cache of a graphics card
//
// Nothing in the binary names this code, so all names are invented. It uses neither strings nor engine types.
#ifndef CAMPAIGN_STATIC_MESH_TRIANGLE_STRIPS_H
#define CAMPAIGN_STATIC_MESH_TRIANGLE_STRIPS_H

typedef int            INT;
typedef unsigned int   DWORD;
typedef unsigned short _WORD;
typedef unsigned char  BYTE;
typedef float          FLOAT;
typedef int            UBOOL;

void *operator new[](unsigned int Size);
void operator delete[](void *Memory);

enum {
    STRIP_MaxTriangles = 1024,
    STRIP_CacheSize = 18
};

// One strip: 0x18 bytes
class FStrip {
public:
    UBOOL  bFlip;                   // 0x00, whether the first triangle is turned over
    INT    NumTriangles;            // 0x04
    INT   *Triangles;               // 0x08
    DWORD  NumIndices;              // 0x0c
    _WORD *Indices;                 // 0x10
    DWORD  NumNeighbors;            // 0x14, of all its triangles

    FStrip(INT InNumTriangles, DWORD InNumIndices)                      // 0x1ca420
        : NumTriangles(InNumTriangles), Triangles(new INT[InNumTriangles]), NumIndices(InNumIndices),
          Indices(new _WORD[InNumIndices]) {}
    ~FStrip()                                                           // 0x1ca460
    {
        delete[] Triangles;
        delete[] Indices;
    }

    // Lets the strip run the other way.
    void Reverse()
    {
        for (INT First = 0, Last = NumIndices - 1; First < Last; First++, Last--) {
            _WORD Index = Indices[First];
            Indices[First] = Indices[Last];
            Indices[Last] = Index;
        }
    }
};

// The strips that have no place yet: 8 bytes
class FStripList {
public:
    FStrip **Strips;                // 0x00
    DWORD    Num;                   // 0x04

    FStripList(INT Max) : Strips(new FStrip *[Max]), Num(0) {}          // 0x1ca4b0
    ~FStripList();                                                      // 0x1cb2d0

    void Add(FStrip *Strip)                                             // 0x1ca490
    {
        Strips[Num] = Strip;
        Num++;
    }
    FStrip **GetFirst() { return Num ? Strips : 0; }
    void Remove(FStrip **Place);                                        // 0x1cb240
};

// What the vertex cache of a graphics card holds: 0x88 bytes
class FVertexCache {
public:
    INT   Hits;                                 // 0x00
    _WORD Indices[STRIP_CacheSize];             // 0x04
    INT   Users[STRIP_CacheSize];               // 0x28, who used a vertex last
    INT   Next;                                 // 0x70, the oldest place
    BYTE  bShared[STRIP_CacheSize];             // 0x74, whether a second user found the vertex

    FVertexCache() { Reset(); }                                         // 0x1cb320
    void Reset();                                                       // 0x1ca540
    INT Use(INT User, INT Index);                                       // 0x1cafa0
};

// The triangles with their neighbors: 0x10 bytes
class FStripMaker {
public:
    INT         NumTriangles;       // 0x00
    _WORD      *Indices;            // 0x04
    INT        *Neighbors;          // 0x08, six numbers a triangle: what lies behind its edges, then which edge that is
    INT        *Used;               // 0x0c

    FStripMaker(INT InNumTriangles, _WORD *InIndices);                  // 0x1caea0
    ~FStripMaker()                                                      // 0x1caf70
    {
        delete[] Used;
        Used = 0;
        delete[] Neighbors;
        Neighbors = 0;
    }

    INT CountFreeNeighbors(INT Triangle);                               // 0x1ca580
    INT FollowStrip(INT Triangle, INT Edge, INT MaxLength, INT *NumSwaps, UBOOL bLookAhead, UBOOL bSwap, UBOOL bFlip,
                    INT *Triangles);                                    // 0x1ca5f0
    INT GetStripIndices(UBOOL bFlip, INT Num, INT *Triangles, _WORD *Result);                           // 0x1ca8c0
    void FindStrips(FStripList *List, INT MaxLength, UBOOL bLookAhead, UBOOL bSwap, UBOOL bAlternate);  // 0x1caab0
    void FindNeighbor(INT Triangle, INT Edge);                          // 0x1cad80
    FStrip **FindNextPiece(FStripList *List, FVertexCache *Cache);      // 0x1cb580
    DWORD WriteLists(FStripList *List, _WORD **Result);                 // 0x1cb7b0
    DWORD JoinStrips(FStripList *List, _WORD **Result);                 // 0x1cb8f0
    DWORD JoinPieces(FStripList *List, _WORD **Result);                 // 0x1cbcd0
};

DWORD StripToTriangles(DWORD Num, const _WORD *Strip, _WORD *Triangles);                                // 0x1cb040
FStrip **FindNextStrip(FStripList *List, FVertexCache *Cache);                                          // 0x1cb350
DWORD CountCacheMisses(DWORD Num, const _WORD *Strip);                                                  // 0x1cbad0
DWORD MakeTriangleStrips(DWORD NumTriangles, _WORD *Indices, DWORD *NumResult, _WORD **Result, DWORD Flags);    // 0x1cc050

#endif // CAMPAIGN_STATIC_MESH_TRIANGLE_STRIPS_H
