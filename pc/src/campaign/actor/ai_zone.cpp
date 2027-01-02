// ai_zone.cpp -- zones whose characters sleep while no player is near
#include "level_infos.h"
#include "pawns.h"
#include "volumes.h"

// AEAIZone::EnableZone: wakes the members of the zone when the first player enters, and puts them
// to sleep when the last one leaves. A member that another open zone shares stays awake. The name
// comes from the script native.
void AEAIZone::EnableZone(UBOOL _bEnabled, APawn *Player)
{
    if (_bEnabled) {
        Players.AddUniqueItem(Player);
    } else {
        Players.RemoveItem(Player);
        if (Players.Num() > 0)
            return;
    }
    if (bEnabled == _bEnabled)
        return;

    bEnabled = _bEnabled;
    if (!_bEnabled && ExitPatternID != NAME_None && ExitJumpLabel != NAME_None)
        Level->sendPatternEvent(ExitPatternID, ExitJumpLabel, Player->Controller);

    for (INT i = 0; i < Members.Num(); i++) {
        if (!Members(i)) {
            Members.Remove(i--);
            continue;
        }
        if (_bEnabled)
            Members(i)->CurrentEAIZone = this;

        UBOOL bShared = 0;
        for (INT j = 0; j < Level->EAIZones.Num(); j++) {
            AEAIZone *Zone = Level->EAIZones(j);
            if (Zone == this || !Zone->bEnabled)
                continue;
            for (INT k = 0; k < Zone->Members.Num(); k++) {
                if (Zone->Members(k) == Members(i)) {
                    if (!_bEnabled)
                        Members(i)->CurrentEAIZone = Zone;
                    bShared = 1;
                    break;
                }
            }
        }
        if (!bShared && !Members(i)->bGhost) {
            Members(i)->bDisableAI = !bEnabled;
            Members(i)->DisableAIToggled(Members(i)->bDisableAI);
        }
    }

    if (_bEnabled && EnterPatternID != NAME_None && EnterJumpLabel != NAME_None)
        Level->sendPatternEvent(EnterPatternID, EnterJumpLabel, Player->Controller);
}
