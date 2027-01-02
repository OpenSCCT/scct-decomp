// triangle_strips.cpp -- FStripMaker: finds strips of triangles and joins them in an order that suits the vertex cache
//
// Nothing in the binary names this code, so all names are invented.
#include "triangle_strips.h"
#include <string.h>

// FVertexCache::Reset: an empty cache
void FVertexCache::Reset()
{
    Next = 0;
    Hits = 0;
    memset(Indices, 0xff, sizeof(Indices));
}

// FStripMaker::CountFreeNeighbors: how many neighbors of a triangle are in no strip yet
INT FStripMaker::CountFreeNeighbors(INT Triangle)
{
    INT Count = 0;
    for (INT Edge = 0; Edge < 3; Edge++)
        Count += Neighbors[Triangle * 6 + Edge] != -1 && !Used[Neighbors[Triangle * 6 + Edge]];
    return Count;
}

// FStripMaker::FollowStrip: the triangles of the strip that starts at an edge of a triangle
INT FStripMaker::FollowStrip(INT Triangle, INT Edge, INT MaxLength, INT *NumSwaps, UBOOL bLookAhead, UBOOL bSwap,
                             UBOOL bFlip, INT *Triangles)
{
    *NumSwaps = 0;
    if (Used[Triangle])
        return 0;
    INT Swaps = 0;
    Used[Triangle] = 1;
    Triangles[0] = Triangle;
    INT Num = 1;
    bFlip = !bFlip;
    INT Exit = (bFlip ? Edge + 2 : Edge + 1) % 3;
    INT Next = Neighbors[Triangle * 6 + Exit];
    INT NextEdge = Neighbors[Triangle * 6 + Exit + 3];
    for (INT Length = 3; Length < MaxLength; Length++) {
        if (Next == -1 || Used[Next])
            break;
        bFlip = !bFlip;
        Triangle = Next;
        Edge = NextEdge;
        Exit = (bFlip ? Edge + 2 : Edge + 1) % 3;
        Next = Neighbors[Triangle * 6 + Exit];
        NextEdge = Neighbors[Triangle * 6 + Exit + 3];
        UBOOL bTurn = Next == -1 || Used[Next];
        if (!bTurn && bLookAhead) {
            INT OtherExit = (bFlip ? Edge + 1 : Edge + 2) % 3;
            INT Other = Neighbors[Triangle * 6 + OtherExit];
            INT OtherEdge = Neighbors[Triangle * 6 + OtherExit + 3];
            if (Other != -1 && !Used[Other]) {
                if (CountFreeNeighbors(Other) < CountFreeNeighbors(Next)) {
                    bTurn = 1;
                } else if (CountFreeNeighbors(Other) == CountFreeNeighbors(Next)) {
                    INT AfterOther = Neighbors[Other * 6 + (bFlip ? OtherEdge + 2 : OtherEdge + 1) % 3];
                    INT AfterNext = Neighbors[Next * 6 + (bFlip ? NextEdge + 1 : NextEdge + 2) % 3];
                    if (AfterNext == -1 || Used[AfterNext])
                        bTurn = 1;
                    else if (AfterOther != -1 && !Used[AfterOther]) {
                        INT Free = CountFreeNeighbors(AfterNext);
                        if (CountFreeNeighbors(AfterOther) < Free)
                            bTurn = 1;
                    }
                }
            }
        }
        if (bTurn && bSwap) {
            INT OtherExit = (bFlip ? Edge + 1 : Edge + 2) % 3;
            Next = Neighbors[Triangle * 6 + OtherExit];
            NextEdge = Neighbors[Triangle * 6 + OtherExit + 3];
            if (Next != -1 && !Used[Next]) {
                Length++;
                Swaps++;
                bFlip = !bFlip;
            }
        }
        Triangles[Num++] = Triangle;
        Used[Triangle] = 1;
    }
    for (INT i = 0; i < Num; i++)
        Used[Triangles[i]] = 0;
    *NumSwaps = Swaps;
    return Num;
}

// FStripMaker::GetStripIndices: the vertices of a strip of triangles. Returns how many there are.
INT FStripMaker::GetStripIndices(UBOOL bFirstFlip, INT Num, INT *Triangles, _WORD *Result)
{
    UBOOL bFlip = bFirstFlip;
    INT Edge = -1;
    INT NumIndices = 0;
    for (INT i = 0; i < Num; i++) {
        INT Triangle = Triangles[i];
        INT Exit;
        if (i < Num - 1) {
            INT Next = Triangles[i + 1];
            for (Exit = 0; Exit < 3; Exit++)
                if (Neighbors[Triangle * 6 + Exit] == Next)
                    break;
        } else {
            Exit = (bFlip ? Edge + 1 : Edge + 2) % 3;
        }
        if (i == 0) {
            if (bFlip) {
                Result[0] = Indices[Triangle * 3 + (Exit + 2) % 3];
                Result[1] = Indices[Triangle * 3 + Exit % 3];
                Result[2] = Indices[Triangle * 3 + (Exit + 1) % 3];
            } else {
                Result[0] = Indices[Triangle * 3 + (Exit + 2) % 3];
                Result[1] = Indices[Triangle * 3 + (Exit + 1) % 3];
                Result[2] = Indices[Triangle * 3 + Exit % 3];
            }
            NumIndices = 3;
        } else if (Exit == (bFlip ? Edge + 1 : Edge + 2) % 3) {
            Result[NumIndices++] = Indices[Triangle * 3 + (Edge + 2) % 3];
        } else {
            if (bFlip) {
                Result[NumIndices++] = Indices[Triangle * 3 + Edge % 3];
                Result[NumIndices++] = Indices[Triangle * 3 + (Edge + 2) % 3];
            } else {
                Result[NumIndices++] = Indices[Triangle * 3 + (Edge + 1) % 3];
                Result[NumIndices++] = Indices[Triangle * 3 + (Edge + 2) % 3];
            }
            bFlip = !bFlip;
        }
        Edge = Neighbors[Triangle * 6 + Exit + 3];
        bFlip = !bFlip;
    }
    return NumIndices;
}

// 57 %, only registers differ

// FStripMaker::FindStrips: divides all triangles into strips. It starts at the triangles with the fewest free neighbors.
void FStripMaker::FindStrips(FStripList *List, INT MaxLength, UBOOL bLookAhead, UBOOL bSwap, UBOOL bAlternate)
{
    INT Triangles[STRIP_MaxTriangles + 1];
    _WORD StripIndices[STRIP_MaxTriangles + 2];
    memset(Used, 0, NumTriangles * sizeof(INT));
    UBOOL bFlip = 1;
    while (1) {
        INT BestTriangle = 0;
        INT BestEdge = 0;
        FLOAT BestCost = 2.0f;
        INT BestFree = 0x7fffffff;
        for (INT i = 0; i < NumTriangles; i++) {
            if (!Used[i]) {
                INT Free = CountFreeNeighbors(i);
                if (Free == 0)
                    Free = 4;
                if (Free <= BestFree) {
                    for (INT Edge = 0; Edge < 3; Edge++) {
                        INT NumSwaps;
                        INT Num = FollowStrip(i, Edge, MaxLength, &NumSwaps, bLookAhead, bSwap, bFlip, Triangles);
                        INT Length = Num + NumSwaps + 2;
                        FLOAT Cost = Length == 3 ? 1.0f : (FLOAT)NumSwaps / Length;
                        if (Free < BestFree || (Free == BestFree && Cost < BestCost)) {
                            BestCost = Cost;
                            BestFree = Free;
                            BestTriangle = i;
                            BestEdge = Edge;
                        }
                    }
                }
            }
        }
        if (BestFree == 0x7fffffff)
            break;
        INT NumSwaps;
        INT Num = FollowStrip(BestTriangle, BestEdge, MaxLength, &NumSwaps, bLookAhead, bSwap, bFlip, Triangles);
        INT j;
        for (j = 0; j < Num; j++)
            Used[Triangles[j]] = 1;
        INT NumIndices = GetStripIndices(bFlip, Num, Triangles, StripIndices);
        FStrip *Strip = new FStrip(Num, NumIndices);
        Strip->bFlip = bFlip;
        for (j = 0; j < Num; j++)
            Strip->Triangles[j] = Triangles[j];
        for (j = 0; j < NumIndices; j++)
            Strip->Indices[j] = StripIndices[j];
        List->Add(Strip);
        if (bAlternate && (NumIndices & 1))
            bFlip = !bFlip;
    }
}

// FStripMaker::FindNeighbor: finds the triangle behind an edge and notes it on both sides
void FStripMaker::FindNeighbor(INT Triangle, INT Edge)
{
    _WORD *Corners = Indices + Triangle * 3 + 3;
    INT Second = Indices[Triangle * 3 + (Edge + 1) % 3];
    INT First = Indices[Triangle * 3 + Edge];
    for (INT i = Triangle + 1; i < NumTriangles; i++, Corners += 3) {
        if (Used[i] == 7)
            continue;
        for (INT j = 0; j < 3; j++) {
            if (Corners[j] == Second && Corners[(j + 1) % 3] == First) {
                Neighbors[Triangle * 6 + Edge] = i;
                Neighbors[Triangle * 6 + Edge + 3] = j;
                Used[Triangle] |= 1 << Edge;
                Neighbors[i * 6 + j] = Triangle;
                Neighbors[i * 6 + j + 3] = Edge;
                Used[i] |= 1 << j;
                return;
            }
        }
    }
}

// FStripMaker::FStripMaker: finds the neighbors of all triangles
FStripMaker::FStripMaker(INT InNumTriangles, _WORD *InIndices)
{
    NumTriangles = InNumTriangles;
    Indices = InIndices;
    Used = new INT[InNumTriangles];
    Neighbors = new INT[InNumTriangles * 6];
    INT i;
    for (i = 0; i < InNumTriangles; i++) {
        Neighbors[i * 6] = -1;
        Neighbors[i * 6 + 1] = -1;
        Neighbors[i * 6 + 2] = -1;
    }
    memset(Used, 0, NumTriangles * sizeof(INT));
    for (i = 0; i < InNumTriangles; i++)
        for (INT j = 0; j < 3; j++)
            if (!(Used[i] & (1 << j)))
                FindNeighbor(i, j);
    memset(Used, 0, NumTriangles * sizeof(INT));
}

// FVertexCache::Use: notes the use of a vertex. Returns 0 when the cache holds it, 2 when it drives out a vertex that
// the same user took and nobody else found, and 1 otherwise.
INT FVertexCache::Use(INT User, INT Index)
{
    for (INT i = 0; i < STRIP_CacheSize; i++) {
        if (Index == Indices[i]) {
            if (User != Users[i]) {
                Hits++;
                Users[i] = User;
                bShared[i] = 1;
            }
            return 0;
        }
    }
    INT Result = 1;
    if (Indices[Next] != -1 && Users[Next] == User && !bShared[Next])
        Result = 2;
    Indices[Next] = Index;
    Users[Next] = User;
    bShared[Next] = 0;
    Next = (Next + 1) % STRIP_CacheSize;
    return Result;
}

// StripToTriangles: writes the triangles of a strip one by one and leaves those out that have no area. Returns how many
// indices there are.
DWORD StripToTriangles(DWORD Num, const _WORD *Strip, _WORD *Triangles)
{
    DWORD Count = 0;
    _WORD First;
    _WORD Second = Strip[0];
    _WORD Third = Strip[1];
    for (DWORD i = 2; i < Num; i++) {
        First = Second;
        Second = Third;
        Third = Strip[i];
        if (First != Second && Second != Third && Third != First) {
            if (i & 1) {
                Triangles[Count++] = Second;
                Triangles[Count++] = First;
                Triangles[Count++] = Third;
            } else {
                Triangles[Count++] = First;
                Triangles[Count++] = Second;
                Triangles[Count++] = Third;
            }
        }
    }
    return Count;
}

// FStripList::Remove: deletes the strip at a place of the list
void FStripList::Remove(FStrip **Place)
{
    for (DWORD i = 0; i < Num; i++) {
        if (Strips + i == Place) {
            delete Strips[i];
            Num--;
            for (; i < Num; i++)
                Strips[i] = Strips[i + 1];
            return;
        }
    }
}

// FStripList::~FStripList: deletes all strips
FStripList::~FStripList()
{
    for (DWORD i = 0; i < Num; i++)
        delete Strips[i];
    delete[] Strips;
}

// FindNextStrip: moves the strip that finds most of its vertices in the cache to the front of the list. Only strips that
// start and end like the first one come into question.
FStrip **FindNextStrip(FStripList *List, FVertexCache *Cache)
{
    if (List->Num == 0)
        return 0;
    FStrip **Best = List->Strips;
    DWORD BestNumIndices = (*Best)->NumIndices;
    UBOOL bFlip = (*Best)->bFlip;
    UBOOL bBestReversed = 0;
    INT BestHits = -1;
    for (DWORD i = 0; i < List->Num; i++) {
        FStrip *Strip = List->Strips[i];
        DWORD NumIndices = Strip->NumIndices;
        UBOOL bReversed = 0;
        if (Strip->bFlip == bFlip && (BestNumIndices & 1) == (NumIndices & 1)) {
            FVertexCache Forward = *Cache;
            for (DWORD j = 0; j < NumIndices; j++)
                Forward.Use(2, Strip->Indices[j]);
            if (!(NumIndices & 1)) {
                FVertexCache Backward = *Cache;
                for (INT k = Strip->NumIndices - 1; k >= 0; k--)
                    Backward.Use(2, Strip->Indices[k]);
                if (Backward.Hits > Forward.Hits) {
                    Forward = Backward;
                    bReversed = 1;
                }
            }
            INT NumHits = Forward.Hits - Cache->Hits;
            if (NumHits > BestHits) {
                BestHits = NumHits;
                Best = &List->Strips[i];
                BestNumIndices = NumIndices;
                bBestReversed = bReversed;
            }
        }
    }
    if (bBestReversed)
        (*Best)->Reverse();
    if (Best != List->GetFirst()) {
        FStrip *Strip = *Best;
        *Best = *List->GetFirst();
        *List->GetFirst() = Strip;
    }
    return List->GetFirst();
}

// FStripMaker::FindNextPiece: moves the piece that finds most of its vertices in the cache to the front of the list. Of
// equal ones it takes the one with the fewest neighbors.
FStrip **FStripMaker::FindNextPiece(FStripList *List, FVertexCache *Cache)
{
    if (List->Num == 0)
        return 0;
    FStrip **Best = List->Strips;
    UBOOL bBestReversed = 0;
    INT BestHits = -1;
    DWORD BestNeighbors = (*Best)->NumNeighbors;
    for (DWORD i = 0; i < List->Num; i++) {
        FStrip *Strip = List->Strips[i];
        DWORD NumIndices = Strip->NumIndices;
        UBOOL bReversed = 0;
        FVertexCache Forward = *Cache;
        for (DWORD j = 0; j < NumIndices; j++)
            Forward.Use(2, Strip->Indices[j]);
        FVertexCache Backward = *Cache;
        for (INT k = Strip->NumIndices - 1; k >= 0; k--)
            Backward.Use(2, Strip->Indices[k]);
        if (Backward.Hits > Forward.Hits) {
            Forward = Backward;
            bReversed = 1;
        }
        INT NumHits = Forward.Hits - Cache->Hits;
        if (NumHits > BestHits) {
            BestHits = NumHits;
            Best = &List->Strips[i];
            bBestReversed = bReversed;
            BestNeighbors = List->Strips[i]->NumNeighbors;
        } else if (NumHits == BestHits && List->Strips[i]->NumNeighbors < BestNeighbors) {
            Best = &List->Strips[i];
            bBestReversed = bReversed;
            BestNeighbors = List->Strips[i]->NumNeighbors;
        }
    }
    if (bBestReversed) {
        FStrip *Strip = *Best;
        Strip->Reverse();
        if (Strip->NumIndices & 1)
            Strip->bFlip = !Strip->bFlip;
    }
    if (Best != List->GetFirst()) {
        FStrip *Strip = *Best;
        *Best = *List->GetFirst();
        *List->GetFirst() = Strip;
    }
    return List->GetFirst();
}

// FStripMaker::WriteLists: writes all strips one after the other, each behind its length. Returns how many words.
DWORD FStripMaker::WriteLists(FStripList *List, _WORD **Result)
{
    DWORD Size = List->Num + 1;
    for (DWORD i = 0; i < List->Num; i++)
        Size += List->Strips[i]->NumIndices + 1;
    _WORD *Words = new _WORD[Size];
    DWORD Num = 0;
    FVertexCache Cache;
    FStrip **Place = List->GetFirst();
    while (List->Num > 0) {
        FStrip *Strip = *Place;
        if (!Strip->bFlip) {
            Words[Num++] = Strip->NumIndices + 1;
            Words[Num++] = Strip->Indices[0];
        } else {
            Words[Num++] = Strip->NumIndices;
        }
        for (DWORD j = 0; j < Strip->NumIndices; j++) {
            Words[Num++] = Strip->Indices[j];
            Cache.Use(1, Strip->Indices[j]);
        }
        List->Remove(List->Strips);
        Place = FindNextStrip(List, &Cache);
    }
    Words[Num++] = 0;
    *Result = Words;
    return Num;
}

// FStripMaker::JoinStrips: joins all strips to one. Returns how many indices it has.
DWORD FStripMaker::JoinStrips(FStripList *List, _WORD **Result)
{
    DWORD Size = List->Num * 3 + 2;
    for (DWORD i = 0; i < List->Num; i++)
        Size += List->Strips[i]->NumIndices;
    _WORD *Joined = new _WORD[Size];
    DWORD Num = 0;
    FVertexCache Cache;
    FStrip **Place = List->GetFirst();
    FStrip *Strip = *Place;
    DWORD j;
    for (j = 0; j < Strip->NumIndices; j++) {
        Joined[j] = Strip->Indices[j];
        Num++;
        Cache.Use(1, Strip->Indices[j]);
    }
    List->Remove(Place);
    while (List->Num != 0) {
        Place = FindNextStrip(List, &Cache);
        Strip = *Place;
        _WORD Last = Joined[Num - 1];
        _WORD First = Strip->Indices[0];
        if (First != Last) {
            Joined[Num++] = Last;
            Joined[Num++] = First;
        }
        if (Strip->bFlip != (~Num & 1))
            Joined[Num++] = First;
        for (j = 0; j < Strip->NumIndices; j++) {
            Joined[Num++] = Strip->Indices[j];
            Cache.Use(1, Strip->Indices[j]);
        }
        List->Remove(Place);
    }
    *Result = Joined;
    return Num;
}

// CountCacheMisses: how many vertices of a strip the cache does not hold
DWORD CountCacheMisses(DWORD Num, const _WORD *Strip)
{
    FVertexCache Cache;
    DWORD Misses = 0;
    for (DWORD i = 0; i < Num; i++)
        Misses += Cache.Use(1, Strip[i]) != 0;
    return Misses;
}

// FStripMaker::JoinPieces: cuts the strips into pieces that fit into the cache and joins these to one strip. Returns how
// many indices it has.
DWORD FStripMaker::JoinPieces(FStripList *List, _WORD **Result)
{
    FStripList *Pieces = new FStripList(NumTriangles);
    while (List->Num != 0) {
        FStrip **Place = List->GetFirst();
        FStrip *Strip = *Place;
        INT Start = 0;
        INT Rest = Strip->NumTriangles;
        do {
            _WORD PieceIndices[STRIP_CacheSize * 4];
            INT Num = Rest > STRIP_CacheSize ? STRIP_CacheSize : Rest;
            DWORD iPiece = Pieces->Num++;
            INT NumIndices = GetStripIndices(Strip->bFlip, Num, Strip->Triangles + Start, PieceIndices);
            Pieces->Strips[iPiece] = new FStrip(Num, NumIndices);
            Pieces->Strips[iPiece]->bFlip = Strip->bFlip;
            memcpy(Pieces->Strips[iPiece]->Triangles, Strip->Triangles + Start, Num * sizeof(INT));
            memcpy(Pieces->Strips[iPiece]->Indices, PieceIndices, NumIndices * sizeof(_WORD));
            Start += Num;
            Rest -= Num;
        } while (Rest > 0);
        List->Remove(Place);
    }
    DWORD i;
    for (i = 0; i < Pieces->Num; i++) {
        FStrip *Strip = Pieces->Strips[i];
        DWORD NumNeighbors = 0;
        for (DWORD j = 0; j < (DWORD)Strip->NumTriangles; j++)
            for (INT k = 0; k < 3; k++)
                if (Neighbors[Strip->Triangles[j] * 6 + k] != -1)
                    NumNeighbors++;
        Strip->NumNeighbors = NumNeighbors;
    }
    DWORD Size = Pieces->Num * 3 + 2;
    for (i = 0; i < Pieces->Num; i++)
        Size += Pieces->Strips[i]->NumIndices;
    _WORD *Joined = new _WORD[Size];
    DWORD Num = 0;
    FVertexCache Cache;
    while (Pieces->Num != 0) {
        FStrip **Place = FindNextPiece(Pieces, &Cache);
        FStrip *Strip = *Place;
        _WORD First = Strip->Indices[0];
        DWORD j = 0;
        if (Num > 0) {
            if (Joined[Num - 1] == Strip->Indices[1] && Joined[Num - 2] == First && Strip->bFlip == (~Num & 1)) {
                j = 2;
            } else if (First != Joined[Num - 1]) {
                Joined[Num] = Joined[Num - 1];
                Num++;
                Joined[Num++] = First;
            }
        }
        if (Strip->bFlip != (~Num & 1))
            Joined[Num++] = First;
        for (; j < Strip->NumIndices; j++) {
            Joined[Num] = Strip->Indices[j];
            Cache.Use(1, Strip->Indices[j]);
            Num++;
        }
        Pieces->Remove(Place);
    }
    delete Pieces;
    *Result = Joined;
    return Num;
}

// MakeTriangleStrips: makes one strip of a list of triangles. It tries three ways and keeps the best result. Flag 1 asks
// for the shortest strip, flag 2 for a list of triangles in the order of the strip. Returns how many indices there are.
DWORD MakeTriangleStrips(DWORD NumTriangles, _WORD *Indices, DWORD *NumResult, _WORD **Result, DWORD Flags)
{
    if (!NumTriangles || !Indices)
        return 0;
    *Result = 0;
    FStripMaker Maker(NumTriangles, Indices);
    DWORD BestCost = 0xffffffff;
    DWORD BestNum = 0;
    INT Options[3][3] = {
        { STRIP_MaxTriangles, 1, 1 },
        { STRIP_MaxTriangles, 0, 1 },
        { STRIP_MaxTriangles, 0, 0 },
    };
    for (INT i = 0; i < 3; i++) {
        FStripList *List = new FStripList(NumTriangles);
        Maker.FindStrips(List, Options[i][0], Options[i][1], Options[i][2], Flags & 1);
        _WORD *Joined;
        DWORD Num;
        DWORD Cost;
        if (Flags & 1) {
            Num = Maker.JoinStrips(List, &Joined);
            Cost = Num;
        } else {
            Num = Maker.JoinPieces(List, &Joined);
            DWORD Misses = CountCacheMisses(Num, Joined);
            if (Flags & 2)
                Cost = Misses;
            else
                Cost = (Num - 2 - NumTriangles) * 2 + Misses * 10;
        }
        if (Cost < BestCost) {
            if (*Result)
                delete[] *Result;
            *Result = Joined;
            BestCost = Cost;
            BestNum = Num;
        } else {
            delete[] Joined;
        }
        delete List;
    }
    if (Flags & 2) {
        _WORD *Triangles = new _WORD[NumTriangles * 3];
        BestNum = StripToTriangles(BestNum, *Result, Triangles);
        delete[] *Result;
        *Result = Triangles;
    }
    if (NumResult)
        *NumResult = BestNum;
    return BestNum;
}
