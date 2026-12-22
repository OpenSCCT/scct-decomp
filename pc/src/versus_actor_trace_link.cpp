// versus_actor_trace_link.cpp -- ULevel's line checks, linked in as context for the actor iterators
//
// SingleLineCheck (0x11d200) and MultiLineCheck (0x11d400) written from the retail bytes, with
// what they call. Not a unit: the link needs the bodies to give the iterators retail's registers.
#include "versus_actor_iterators.h"

extern "C" double __cdecl sqrt(double Value);
#pragma intrinsic(sqrt)
extern "C" __declspec(dllimport) void __cdecl qsort(void *Base, unsigned int Count,
                                                    unsigned int Size,
                                                    int(__cdecl *Compare)(const void *,
                                                                          const void *));

int __cdecl CompareHits(const void *A, const void *B);  // 0x11db30, name invented

enum { MAX_LINE_HITS = 64 };                            // name invented

struct FBspNode {
    BYTE unk_00[0x2c];
    INT iSurf;
    BYTE unk_30[0x5c - 0x30];
};

struct FBspSurf {
    BYTE unk_00[0x14];
    DWORD PolyFlags;
    BYTE unk_18[0x2c - 0x18];
};

class UModel : public UObject {
public:
    virtual UBOOL PointCheck(FCheckResult &Result, AActor *Owner, const FVector &Location,
                             const FVector &Extent, DWORD ExtraNodeFlags);
    virtual UBOOL LineCheck(FCheckResult &Result, AActor *Owner, const FVector &End,
                            const FVector &Start, const FVector &Extent, DWORD ExtraNodeFlags,
                            DWORD TraceFlags);

    BYTE unk_28[0x54 - 0x28];
    TArray<FBspNode> Nodes;                         // +0x54
    BYTE unk_60[0x94 - 0x60];
    TArray<FBspSurf> Surfs;                         // +0x94
};

class ALevelInfo : public AActor {
};

struct FLineHit : public FCheckResult {
    FLineHit() { Material = 0; unk_30 = 0; bNonBlocking = 0; }
};

inline FLOAT Min(const FLOAT A, const FLOAT B) { return A <= B ? A : B; }

inline void *operator new(unsigned int Size, FMemStack &Mem, INT Count, INT Align)
{
    return Mem.PushBytes(Size * Count, Align);
}

FCheckResult *ULevel::MultiLineCheck(FMemStack &Mem, FVector End, const FVector &Start,
                                     const FVector &Extent, DWORD TraceFlags, AActor *SourceActor,
                                     ALevelInfo *LevelInfo)
{
    INT NumHits = 0;
    FLineHit Hits[MAX_LINE_HITS];
    FLOAT Dilation = 1.f;
    FVector NewEnd = End;

    if ((TraceFlags & 4) && LevelInfo) {
        if (LevelInfo->XLevel->Model->LineCheck(Hits[NumHits], 0, End, Start, Extent, 0,
                                                TraceFlags) == 0) {
            Hits[NumHits].Actor = LevelInfo;
            Dilation = Min(1.f, Hits[NumHits].Time);
            NewEnd = Start + (End - Start) * Dilation;
            End = NewEnd;
            NumHits++;
        }
    }
    if (!(NumHits && (TraceFlags & 0x200)) && (TraceFlags & 0x9b) && Hash) {
        for (FCheckResult *Link = Hash->ActorLineCheck(Mem, End, Start, Extent, TraceFlags, 0,
                                                       SourceActor);
             Link && NumHits < MAX_LINE_HITS; Link = Link->Next) {
            Link->Time *= Dilation;
            *(FCheckResult *)&Hits[NumHits++] = *Link;
        }
    }

    FCheckResult *Result = 0;
    if (NumHits) {
        if (NumHits > 1)
            qsort(Hits, NumHits, sizeof(FCheckResult), CompareHits);
        Result = new(Mem, NumHits, 8) FLineHit;
        for (INT i = 0; i < NumHits; i++) {
            Result[i] = Hits[i];
            if (Result[i].Time > 1.f)
                Result[i].Time = 1.f;
            Result[i].Next = i + 1 < NumHits ? &Result[i + 1] : 0;
        }
    }
    return Result;
}

UBOOL ULevel::SingleLineCheck(FCheckResult &Hit, AActor *SourceActor, const FVector &End,
                              const FVector &Start, DWORD TraceFlags, const FVector &Extent)
{
    FMemMark Mark(GMem);
    if (!(TraceFlags & 0x20000))
        TraceFlags |= 0x400;
    FCheckResult *FirstHit = MultiLineCheck(GMem, End, Start, Extent, TraceFlags, SourceActor,
                                            (TraceFlags & 4) ? (ALevelInfo *)Actors(0) : 0);
    FVector Dir = (End - Start).SafeNormal();
    DWORD IgnorePolyFlags = ((TraceFlags & 0x100) | 0x8000) >> 8;
    FCheckResult *Test;
    for (Test = FirstHit; Test; Test = Test->Next) {
        if (((TraceFlags & 0x100) || (TraceFlags & 0x80000)) && Test->Actor == Actors(0)) {
            DWORD PolyFlags = Model->Surfs(Model->Nodes(Test->Item).iSurf).PolyFlags;
            if (PolyFlags & IgnorePolyFlags)
                continue;
        }
        if (!Test->bNonBlocking)
            break;
        Test->Actor->eventBulletWentTru(SourceActor, Test->Location, Test->Normal, Dir);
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

// Scaffolding for the link, not part of a unit.
void Escape(void *);

void Driver_LineChecks()
{
    typedef UBOOL (ULevel::*FLineCheck)(FCheckResult &, AActor *, const FVector &, const FVector &,
                                        DWORD, const FVector &);
    FLineCheck Check = &ULevel::SingleLineCheck;
    Escape(&Check);
}
