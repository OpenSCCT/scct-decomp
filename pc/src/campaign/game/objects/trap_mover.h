// trap_mover.h -- AETrapMover
#ifndef CAMPAIGN_GAME_OBJECTS_TRAP_MOVER_H
#define CAMPAIGN_GAME_OBJECTS_TRAP_MOVER_H

#include "../../actor/movers.h"

// Echelon.ETrapMover: 0x488 bytes, 168 virtual functions
class AETrapMover : public AMover {
public:
    FstPatternEvent OpenEvent;
    DWORD Locked : 1;
    DWORD bOpenAvailable : 1;
    DWORD bNoOpticCable : 1;
    DWORD bUseOpenWindowLowAnim : 1;
    FVector OpenOffset;
    FstPickLockInfo PickLockSetting;

    virtual ~AETrapMover() { ConditionalDestroy(); }

    DECLARE_LAZY_CLASS_IN(AETrapMover, L"Echelon")
};

#endif // CAMPAIGN_GAME_OBJECTS_TRAP_MOVER_H
