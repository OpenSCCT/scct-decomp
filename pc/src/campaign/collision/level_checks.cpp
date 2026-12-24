// level_checks.cpp -- what of a level a box touches at a place or on its way, and where near a place it fits
#include "../core/mem_stack.h"
#include "../level/check_result.h"
#include "../level/level.h"
#include "../level/model.h"
#include "../mesh/skeletal_mesh.h"

// ULevel::AdjustSpot: moves Location up, down or aside until a box around it fits. bKeepTrying is set when not even a
// slice of the box fits. The name is invented after what FindSpot does with it.
UBOOL ULevel::AdjustSpot(FVector &Location, FVector Extent, UBOOL &bKeepTrying, DWORD TraceFlags)
{
    FCheckResult Hit(1.0f);
    FVector SliceExtent = Extent;
    SliceExtent.Z = 1.0f;
    bKeepTrying = 0;
    if (SinglePointCheck(Location, SliceExtent, TraceFlags, 0, 0) == 1) {
        SingleLineCheck(Hit, 0, Location - FVector(0.0f, 0.0f, 2.0f * Extent.Z), Location, TraceFlags,
                        SliceExtent, 0, 0);
        FVector Normal = Hit.Normal;
        if (!Hit.Actor || Hit.Time > 0.5f) {
            if (!Hit.Actor)
                Location = Location - FVector(0.0f, 0.0f, Extent.Z);
            else
                Location = Location - FVector(0.0f, 0.0f, Extent.Z) * (2.0f * Hit.Time - 1.0f) +
                           FVector(0.0f, 0.0f, 1.0f);
            if (SinglePointCheck(Location, Extent, TraceFlags, 0, 0) == 1) {
                SingleLineCheck(Hit, 0, Location + FVector(0.0f, 0.0f, Extent.Z), Location, TraceFlags, Extent, 0, 0);
                if (!Hit.Actor)
                    Location = Location + FVector(0.0f, 0.0f, Extent.Z);
                else
                    Location = Hit.Location;
                return 1;
            }
            Location = Location + FVector(Extent.X * Normal.X, Extent.X * Normal.Y, Extent.X * 0.0f);
            return SinglePointCheck(Location, Extent, TraceFlags, 0, 0) == 1;
        }
        Location = Location + FVector(0.0f, 0.0f, Extent.Z) * ((0.5f - Hit.Time) * 2.0f) + FVector(0.0f, 0.0f, 1.0f);
        if (SinglePointCheck(Location, Extent, TraceFlags, 0, 0) == 1)
            return 1;
        Location = Location + FVector(Extent.X * Normal.X, Extent.X * Normal.Y, Extent.X * 0.0f);
        return SinglePointCheck(Location, Extent, TraceFlags, 0, 0) == 1;
    }
    bKeepTrying = 1;
    return 0;
}

// ULevel::FindSpot: moves Location to the nearest place where a box fits. The name is that of the Versus function.
UBOOL ULevel::FindSpot(AActor *Actor, FVector Extent, FVector &Location, DWORD TraceFlags)
{
    FCheckResult Hit(1.0f);
    if (SinglePointCheck(Location, Extent, TraceFlags, Actor, 0) == 1)
        return 1;
    if (Extent == GDefaultVector)
        return 0;

    FVector StartLocation = Location;
    UBOOL bKeepTrying = 1;
    if (AdjustSpot(Location, Extent, bKeepTrying, TraceFlags))
        return 1;
    if (!bKeepTrying)
        return 0;

    FVector SliceExtent(Extent.X * 0.5f, Extent.Y * 0.5f, 1.0f);
    INT NumFit = 0;
    for (INT i = -1; i < 2; i += 2) {
        for (INT j = -1; j < 2; j += 2) {
            if (NumFit < 2) {
                FVector Offset(i * Extent.X * 0.5f, j * Extent.Y * 0.5f, 0.0f);
                if (SinglePointCheck(Location + Offset, SliceExtent, TraceFlags, 0, 0) == 1) {
                    NumFit++;
                    Location += Offset;
                }
            }
        }
    }
    if (NumFit == 0)
        return 0;
    if (NumFit == 1)
        Location = Location * 2.0f - StartLocation;
    if (AdjustSpot(Location, Extent, bKeepTrying, TraceFlags)) {
        SingleLineCheck(Hit, 0, StartLocation * 2.0f - Location, Location, TraceFlags, Extent, 0, 0);
        if (!Hit.Actor)
            Location = StartLocation;
        else
            Location = Hit.Location;
        return 1;
    }
    return 0;
}

// ULevel::SinglePointCheck: whether nothing that blocks SourceActor lies in a box; Hit receives what does. The name is
// that of the Versus function.
UBOOL ULevel::SinglePointCheck(FVector Location, FVector Extent, DWORD TraceFlags, AActor *SourceActor,
                               FCheckResult *Hit)
{
    FMemMark Mark(GMem);
    UBOOL bFree = 1;
    TraceFlags |= 0x14;
    for (FCheckResult *Check = MultiPointCheck(Location, Extent, TraceFlags, SourceActor, GMem); Check;
         Check = Check->Next) {
        if (SourceActor != Check->Actor &&
            (!SourceActor || SourceActor->IsBlockedBy(Check->Actor, TraceFlags))) {
            bFree = 0;
            if (Hit)
                *Hit = *Check;
            break;
        }
    }
    Mark.Pop();
    return bFree;
}

// ULevel::MultiPointCheck: everything that a box touches, as a list on the memory stack. The name is that of the Versus
// function.
FCheckResult *ULevel::MultiPointCheck(FVector Location, FVector Extent, DWORD TraceFlags, AActor *SourceActor,
                                      FMemStack &Mem)
{
    FCheckResult *Result = 0;
    if (((TraceFlags & 3) || TraceFlags > 0x4000) && Hash)
        Result = Hash->ActorPointCheck(Mem, Location, Extent, TraceFlags, SourceActor);
    if ((TraceFlags & 4) || TraceFlags > 0x4000) {
        FCheckResult Hit(1.0f);
        if (!Model->PointCheck(Hit, 0, Location, Extent, TraceFlags)) {
            Hit.Next = Result;
            Result = new (GMem) FCheckResult(Hit);
            Result->Actor = GetLevelInfo();
        }
    }
    return Result;
}

// ULevel::SingleLineCheck: whether a box moves from Start to End without a hit; Hit receives the first one. The name is
// that of the Versus function.
UBOOL ULevel::SingleLineCheck(FCheckResult &Hit, AActor *SourceActor, const FVector &End, const FVector &Start,
                              DWORD TraceFlags, FVector Extent, AActor *AlsoIgnored, INT Option8)
{
    FMemMark Mark(GMem);
    TraceFlags |= 0x40;
    if (!Option8)
        TraceFlags |= 0x10;
    FCheckResult *Check = MultiLineCheck(GMem, End, Start, Extent,
                                         (TraceFlags & 4) || TraceFlags > 0x4000 ? GetLevelInfo() : 0,
                                         TraceFlags, SourceActor, AlsoIgnored);
    FVector Direction = (End - Start).SafeNormal();
    for (; Check; Check = Check->Next) {
        if (SourceActor && SourceActor->IsOwnedBy(Check->Actor))
            continue;
        if (Check->Actor != GetLevelInfo() || Check->Item == INDEX_NONE || !(TraceFlags & 0x201000))
            break;
        if (Model->Surfs(Model->Nodes(Check->Item).iSurf).PolyFlags & 0x80)
            continue;
        if (!(Model->Surfs(Model->Nodes(Check->Item).iSurf).unk_58 & 8))
            break;
    }
    if (Check) {
        Hit = *Check;
    } else {
        Hit.Time = 1.0f;
        Hit.Actor = 0;
    }
    Mark.Pop();
    return Check == 0;
}
