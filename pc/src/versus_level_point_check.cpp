// versus_level_point_check.cpp -- whether something fits at a point of the level, and where it would
#include "versus_level_collision_layout.h"

// ULevel::SinglePointCheck: returns zero when nothing of the level's geometry is at the point
UBOOL ULevel::SinglePointCheck(FCheckResult &Hit, const FVector &Location, const FVector &Extent,
                               DWORD ExtraNodeFlags, ALevelInfo *Level)
{
    FMemMark Mark(GMem);
    FCheckResult *Hits = MultiPointCheck(GMem, Location, Extent, ExtraNodeFlags, Level, 1, 1, 1);
    if (!Hits) {
        Mark.Pop();
        return 0;
    }
    Hit = *Hits;
    Mark.Pop();
    return 1;
}

// ULevel::FindSpot: moves Location to the nearest place where something of the given size fits
UBOOL ULevel::FindSpot(const FVector &Extent, FVector &Location)
{
    FCheckResult Hit(0, GMath_Zero);
    if (!SinglePointCheck(Hit, Location, Extent, 0, GetLevelInfo()))
        return 1;
    if (Extent == GMath_Zero)
        return 0;

    FVector StartLocation = Location;
    INT bKeepTrying = 1;
    if (CheckSlice(Location, Extent, bKeepTrying))
        return 1;
    if (!bKeepTrying)
        return 0;

    FVector SliceExtent(Extent.X * 0.5f, Extent.Y * 0.5f, 1.f);
    INT NumFit = 0;
    for (INT i = -1; i < 2; i += 2) {
        for (INT j = -1; j < 2; j += 2) {
            if (NumFit < 2) {
                FVector Offset(i * Extent.X * 0.55f, j * Extent.Y * 0.55f, 0.f);
                if (!SinglePointCheck(Hit, StartLocation + Offset, SliceExtent, 0,
                                      GetLevelInfo())) {
                    NumFit++;
                    Location += 1.1f * Offset;
                }
            }
        }
    }
    if (!NumFit)
        return 0;
    if (NumFit == 1)
        Location = 2.f * Location - StartLocation;
    if (!SinglePointCheck(Hit, Location, Extent, 0, GetLevelInfo())) {
        SingleLineCheck(Hit, 0, StartLocation + 0.2f * (StartLocation - Location), Location, 0x86,
                        Extent);
        if (Hit.Actor)
            Location = Hit.Location;
        return 1;
    }
    return 0;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_FindSpot(ULevel *Level, FVector *V)
{
    if (Level->FindSpot(V[0], V[1]))
        Escape(V);
    if (Level->FindSpot(V[2], V[3]))
        Escape(V + 2);
}
