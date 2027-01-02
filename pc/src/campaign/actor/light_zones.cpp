// light_zones.cpp -- ALight: which zones it lights, and its textures
#include "../engine/engine.h"
#include "../level/level.h"
#include "../materials/texture_object.h"
#include "../object/class.h"
#include "level_infos.h"
#include "light_views.h"

// ALight::IsExcluded: whether the light leaves out an actor or a zone. Lights holds the four lights of the actor, or 0
// to ask for the zone. The name is invented.
bool ALightView::IsExcluded(INT ZoneNumber, ALight **Lights)
{
    if (bForceLightInclusion)
        return false;
    if (Lights) {
        for (DWORD i = 0; i < 4; i++)
            if (this == Lights[i])
                return false;
        return true;
    }
    if (!bHasZoneList)
        return Region.ZoneNumber != ZoneNumber;
    for (DWORD i = 0; i < 4; i++)
        if (ZoneList[i] && ZoneList[i]->Region.ZoneNumber == ZoneNumber)
            return false;
    return true;
}

// ALight::CollectTextures: adds the texture of a spot light to the list. The name comes from the C++ block of the
// package.
UBOOL ALightView::CollectTextures(TArray<UTexture *> &tex, const FZoneBits *_zonebits)
{
    if (AActor::CollectTextures(tex, _zonebits)) {
        if (SpotTexture)
            SpotTexture->CollectStreamedTextures(tex);
        return 1;
    }
    return 0;
}

// ALight::PostBeginPlay: makes the range of the light shorter when two play on one machine. The name comes from the
// C++ block of the package.
void ALightView::PostBeginPlay()
{
    AActor::PostBeginPlay();
    if (XLevel->Engine->bMultiplayer && !XLevel->Engine->bOnline) {
        TurnOffDistance *= 0.9f;
        TurnOffDistancePercentageFadeIn *= 0.9f;
    }
}
