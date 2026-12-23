// level_replication_info.h -- Engine.LevelInfo members its replication list reads.
#ifndef VERSUS_LEVEL_LEVEL_REPLICATION_INFO_H
#define VERSUS_LEVEL_LEVEL_REPLICATION_INFO_H

#include "../actor/player_replication_info.h"

// guess: the base class is Engine.ZoneInfo, LevelInfo's script super class. Its own members
// are not separated from ALevelInfo's unknown ranges below.
class AZoneInfo : public AInfo {
public:
    virtual ~AZoneInfo();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                      UPackageMap *Map, UActorChannel *Channel);
};

// Engine.LevelInfo. Member names are the hardcoded property names GetOptimizedRepList passes
// to the property lookup; offsets and widths are the ones it compares. TimeDilation is typed
// by its 32-bit integer compare, and the script type of Pauser is not checked. The class
// size is not established here.
class ALevelInfo : public AZoneInfo {
public:
    virtual ~ALevelInfo();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                      UPackageMap *Map, UActorChannel *Channel);
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    BYTE    unk_2f8[0x3ac - 0x2f8];
    INT     TimeDilation;
    BYTE    unk_3b0[0x410 - 0x3b0];
    UObject *Pauser;
    BYTE    unk_414[0x480 - 0x414];
    BYTE    GEActivationMask;
    BYTE    unk_481[0x504 - 0x481];
    INT     NbPointsAttack;
    INT     NbPointsDefense;
};

#endif
