// level_zones.cpp -- ULevel: which zones a set of zones sees
#include "../mesh/skeletal_mesh.h"
#include "level.h"
#include "model.h"

// ULevel::CollectZones: the set of a zone, of a list of zones or of all zones. The name is invented.
FZoneSet ULevel::CollectZones(DWORD Flags, INT iZone, TArray<INT> *List)
{
    TArray<INT> OwnList;
    if (!List) {
        if (iZone != INDEX_NONE) {
            OwnList.AddItem(iZone);
        } else {
            for (INT i = 1; i < Model->NumZones; i++) {
                OwnList.AddItem(i);
            }
        }
        List = &OwnList;
    }
    FZoneSet Result;
    for (INT i = 0; i < List->Num(); i++) {
        INT Zone = (*List)(i);
        if (Flags & ZONES_Visible) {
            Result |= Model->Zones[Zone].Visibility;
        } else if (Flags & ZONES_Own) {
            Result.Set(Zone);
        } else if (Flags & ZONES_Connected) {
            Result |= Model->Zones[Zone].Connectivity;
        }
    }
    if (Flags & ZONES_AlwaysLoaded) {
        for (INT i = 1; i < Model->NumZones; i++) {
            if (Model->Zones[i].ZoneActor && Model->Zones[i].ZoneActor->alwaysLoaded) {
                Result.Set(i);
            }
        }
    }
    return Result;
}
