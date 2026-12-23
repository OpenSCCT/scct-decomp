// alarm_replication.h -- SAlarm members its replication list reads.
#ifndef VERSUS_GAME_REPLICATION_ALARM_REPLICATION_H
#define VERSUS_GAME_REPLICATION_ALARM_REPLICATION_H

#include "../../actor/player_replication_info.h"

// SAlarm (registered class object at retail 0x10ca03d8). Its replication list calls no base
// implementation, so the base class is not established: AActor stands for it and the range
// from 0x2f8 is unknown. Member names are the hardcoded property names GetOptimizedRepList
// passes to the property lookup; offsets and widths are the ones it compares, and Duration
// and StartTime are typed by their 32-bit integer compares. The class size is not
// established here.
class ASAlarm : public AActor {
public:
    virtual ~ASAlarm();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                      UPackageMap *Map, UActorChannel *Channel);
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    BYTE     unk_2f8[0x344 - 0x2f8];
    INT      StartTime;
    BYTE     unk_348[8];
    INT      Duration;
    BYTE     unk_354[4];
    BYTE     MessagePriority;
    BITFIELD bAlarmOn : 1;
};

#endif
