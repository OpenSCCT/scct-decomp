// level_line_check.cpp -- ULevel::MultiLineCheck
#include "../actor/ocean_info.h"
#include "../core/mem_stack.h"
#include "../core/sort.h"
#include "../materials/textures.h"
#include "check_result.h"
#include "level.h"
#include "model.h"

enum { MAX_LINE_HITS = 128 };

// CompareHits: the order of two hits along a line, for appQsort. The name is that of the Versus function.
INT CompareHits(const void *A, const void *B)
{
    if (((const FCheckResult *)A)->Time < ((const FCheckResult *)B)->Time) {
        return -1;
    }
    if (((const FCheckResult *)A)->Time > ((const FCheckResult *)B)->Time) {
        return 1;
    }
    return 0;
}

// ULevel::MultiLineCheck: all that a box touches on its way from Start to End, the nearest first: the surfaces of the
// water, the level itself, and the actors up to where the level ends the way.
FCheckResult *ULevel::MultiLineCheck(FMemStack &Mem, FVector End, FVector Start, FVector Extent, ALevelInfo *Level,
                                     DWORD TraceFlags, AActor *SourceActor, AActor *AlsoIgnored)
{
    INT NumHits = 0;
    FCheckResult Hits[MAX_LINE_HITS];
    FLOAT Dilation = 1.0f;
    FVector NewEnd = End;

    if (TraceFlags & 0x1000) {
        for (INT i = 0; i < Model->NumZones; i++) {
            AZoneInfo *Zone = Model->Zones && Model->Zones[i].ZoneActor ? (AZoneInfo *)Model->Zones[i].ZoneActor
                                                                        : GetLevelInfo();
            for (INT j = 0; j < Zone->Oceans.Num(); j++) {
                AEOceanInfo *Ocean = Zone->Oceans(j);
                FLOAT Top, Bottom;
                if (Start.Z > End.Z) {
                    Top = Start.Z;
                    Bottom = End.Z;
                } else {
                    Top = End.Z;
                    Bottom = Start.Z;
                }
                if (Bottom < Ocean->Location.Z && Top > Ocean->Location.Z) {
                    FVector Where = FLinePlaneIntersection(Start, End, Ocean->Location, FVector(0, 0, 1));
                    if (Where.X < Ocean->Location.X + Ocean->SizeX && Where.X > Ocean->Location.X - Ocean->SizeX
                        && Where.Y < Ocean->Location.Y + Ocean->SizeY && Where.Y > Ocean->Location.Y - Ocean->SizeY) {
                        Hits[NumHits].Actor = Ocean;
                        Hits[NumHits].Time = FDist(Where, Start);
                        Hits[NumHits].Material = Ocean->DropTexture;
                        Hits[NumHits].Location = Where;
                        Hits[NumHits].Normal = FVector(0, 0, 1);
                        NumHits++;
                    }
                }
            }
        }
        if (NumHits && (TraceFlags & 0x20 || AlsoIgnored)) {
            goto Sort;
        }
    }

    if (((TraceFlags & 4) || TraceFlags > 0x4000) && Level) {
        if (!Level->GetLevel()->Model->LineCheck(Hits[NumHits], 0, End, Start, Extent, TraceFlags)) {
            Hits[NumHits].Actor = Level;
            FLOAT Distance = FDist(Start, Hits[NumHits].Location);
            Hits[NumHits].Time *= Dilation;
            Dilation = Min(1.0f, Hits[NumHits].Time * (Distance + 5.0f) / (Distance + 0.0001f));
            NumHits++;
            NewEnd = Start + (NewEnd - Start) * Dilation;
            End = NewEnd;
        }
    }
    if (NumHits && (TraceFlags & 0x20 || AlsoIgnored)) {
        goto Sort;
    }

    if (((TraceFlags & 3) || TraceFlags > 0x4000) && Hash) {
        for (FCheckResult *Link = Hash->ActorLineCheck(Mem, End, Start, Extent, TraceFlags, SourceActor, AlsoIgnored);
             Link && NumHits < sizeof(Hits) / sizeof(Hits[0]); Link = Link->Next) {
            Link->Time *= Dilation;
            Hits[NumHits++] = *Link;
        }
    }

Sort:
    FCheckResult *Result = 0;
    if (NumHits) {
        appQsort(Hits, NumHits, sizeof(FCheckResult), CompareHits);
        Result = new (Mem, NumHits) FCheckResult;
        for (INT i = 0; i < NumHits; i++) {
            Result[i] = Hits[i];
            Result[i].Next = i + 1 < NumHits ? &Result[i + 1] : 0;
        }
    }
    return Result;
}
