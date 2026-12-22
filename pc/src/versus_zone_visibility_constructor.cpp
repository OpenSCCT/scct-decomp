// versus_zone_visibility_constructor.cpp -- a zone before the level renderer has looked into it
// (Versus)
#include "versus_build.h"
#include "unreal_types.h"
#include "versus_scene_list.h"

struct FConvexVolume;

// What the view sees of one zone: the volumes that lead into it and the ones that hide it. The
// structure name is invented (versus_zone_visibility.h).
struct FZoneVisibility {
    TList<FConvexVolume *> *Portals;
    TList<FConvexVolume *> *AntiPortals;

    FZoneVisibility();
    ~FZoneVisibility() {}
};

// FZoneVisibility::FZoneVisibility, 0x135af0
FZoneVisibility::FZoneVisibility()
{
    Portals = AntiPortals = 0;
}

void Escape(void *);

// Scaffolding for the link, not part of the unit: the constructor is called through the array.
void Driver_ZoneVisibility()
{
    FZoneVisibility Zones[64];
    Escape(Zones);
}
