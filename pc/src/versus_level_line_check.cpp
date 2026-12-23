// versus_level_line_check.cpp -- the line checks of the level
//
// MultiLineCheck gathers what a line hits in the level's geometry and among its actors, nearest
// first. SingleLineCheck finds the first hit that stops the line.
#define VERSUS_ROTATOR_ADD_TO_CALLED   // retail calls the copy out of line
#define VERSUS_ROTATOR_EQUAL_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_SUBTRACT_FROM_CALLED   // retail calls the copy out of line
#include "versus_level_collision_layout.h"

extern "C" __declspec(dllimport) void __cdecl qsort(
    void *Base, unsigned int Num, unsigned int Width,
    int (__cdecl *Compare)(const void *, const void *));

enum { MAX_LINE_HITS = 64 };    // name invented

// CompareHits (name invented): the order of two check results along the line
static int __cdecl CompareHits(const void *A, const void *B)
{
    if (((const FCheckResult *)A)->Time < ((const FCheckResult *)B)->Time)
        return -1;
    if (((const FCheckResult *)A)->Time > ((const FCheckResult *)B)->Time)
        return 1;
    return 0;
}

inline void *operator new(unsigned int Size, FMemStack &Mem, INT Count)
{
    return Mem.PushBytes(Size * Count, 8);
}

// ULevel::SingleLineCheck: returns zero when something stops the line
UBOOL ULevel::SingleLineCheck(FCheckResult &Hit, AActor *SourceActor, const FVector &End,
                              const FVector &Start, DWORD TraceFlags, const FVector &Extent)
{
    FMemMark Mark(GMem);
    if (!(TraceFlags & TRACE_ShootThrough))
        TraceFlags |= TRACE_SingleResult;
    FCheckResult *FirstHit = MultiLineCheck(GMem, End, Start, Extent, TraceFlags, SourceActor,
                                            (TraceFlags & TRACE_Level) ? GetLevelInfo() : 0);
    FVector Direction = (End - Start).SafeNormal();
    DWORD IgnoredPolyFlags = ((TraceFlags & 0x100) | 0x8000) >> 8;
    FCheckResult *Test;
    for (Test = FirstHit; Test; Test = Test->GetNext()) {
        if (((TraceFlags & 0x100) || (TraceFlags & 0x80000)) && Test->Actor == GetLevelInfo()) {
            DWORD PolyFlags = Model->Surfs(Model->Nodes(Test->Item).iSurf).PolyFlags;
            if (PolyFlags & IgnoredPolyFlags)
                continue;
        }
        if (!Test->bNonBlocking)
            break;
        Test->Actor->eventBulletWentTru(SourceActor, Test->Location, Test->Normal, Direction);
    }
    if (Test) {
        Hit = *Test;
    } else {
        Hit.Time = 1.f;
        Hit.Actor = 0;
    }
    Mark.Pop();
    return Test == 0;
}

// ULevel::MultiLineCheck
FCheckResult *ULevel::MultiLineCheck(FMemStack &Mem, FVector End, const FVector &Start,
                                     const FVector &Extent, DWORD TraceFlags, AActor *SourceActor,
                                     ALevelInfo *Level)
{
    INT NumHits = 0;
    FCheckResult Hits[MAX_LINE_HITS];
    FLOAT Dilation = 1.f;
    FVector NewEnd = End;

    if ((TraceFlags & TRACE_Level) && Level) {
        if (Level->XLevel->Model->LineCheck(Hits[0], 0, End, Start, Extent, 0, TraceFlags) == 0) {
            Hits[0].Actor = Level;
            Hits[0].Time *= Dilation;
            Dilation = Min(1.f, Hits[0].Time);
            NumHits++;
            NewEnd = Start + (NewEnd - Start) * Dilation;
            End = NewEnd;
            if (TraceFlags & TRACE_StopAtFirstHit)
                goto Sort;
        }
    }

    if ((TraceFlags & 0x9b) && Hash) {
        for (FCheckResult *Link = Hash->ActorLineCheck(Mem, End, Start, Extent, TraceFlags, 0,
                                                       SourceActor);
             Link && NumHits < sizeof(Hits) / sizeof(Hits[0]); Link = Link->GetNext()) {
            Link->Time *= Dilation;
            Hits[NumHits++] = *Link;
        }
    }

Sort:
    FCheckResult *Result = 0;
    if (NumHits) {
        if (NumHits > 1)
            qsort(Hits, NumHits, sizeof(FCheckResult), CompareHits);
        Result = new(Mem, NumHits) FCheckResult;
        for (INT i = 0; i < NumHits; i++) {
            Result[i] = Hits[i];
            if (Result[i].Time > 1.f)
                Result[i].Time = 1.f;
            Result[i].GetNext() = i + 1 < NumHits ? &Result[i + 1] : 0;
        }
    }
    return Result;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_11d400(ULevel *Level, FMemStack *Mem, const FVector *V, AActor *Actor,
                   ALevelInfo *Info, DWORD TraceFlags, FCheckResult *Hit)
{
    if (Level->SingleLineCheck(*Hit, Actor, V[3], V[4], TraceFlags, V[5]))
        Escape(0);
    Escape(Level->MultiLineCheck(*Mem, V[0], V[1], V[2], TraceFlags, Actor, Info));
}
