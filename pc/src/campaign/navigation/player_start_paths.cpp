// player_start_paths.cpp -- APlayerStart: its check in the editor and its end
#include "../actor/ai_zone_removal.h"
#include "../actor/level_infos.h"
#include "../core/feedback_context.h"
#include "../level/level.h"
#include "navigation_point_paths.h"

// APlayerStart::PostScriptDestroyed: tells the zones of the computer players that the place is gone. The name is
// that of AActor's slot 61.
void APlayerStart::PostScriptDestroyed()
{
    AActor::PostScriptDestroyed();
    for (INT i = 0; i < Level->EAIZones.Num(); i++)
        ((AEAIZoneRemoval *)Level->EAIZones(i))->RemoveActor(this);
}

// APlayerStart::VirtualSlot167: finds the ways and warns when a player would not fit here.
void APlayerStart::VirtualSlot167(APawn *Scout, UBOOL bOnlyChanged)
{
    ANavigationPoint::VirtualSlot167(Scout, bOnlyChanged);
    ((AActor *)Scout)->SetCollisionSize(36.0f, 88.0f, 0);
    if (!XLevel->FarMoveActor((AActor *)Scout, Location, 1))
        GWarn->AddMapWarning(0, this, L"PlayerStart is not useable");
}
