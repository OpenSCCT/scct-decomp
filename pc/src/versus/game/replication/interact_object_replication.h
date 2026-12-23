// interact_object_replication.h -- SInteractObject members its replication list reads.
#ifndef VERSUS_GAME_REPLICATION_INTERACT_OBJECT_REPLICATION_H
#define VERSUS_GAME_REPLICATION_INTERACT_OBJECT_REPLICATION_H

#include "../../actor/player_replication_info.h"

// SInteractObject (registered class object at retail 0x10c98838). Its replication list calls
// AActor's directly, so AActor is written as the base. Member names are the hardcoded property
// names GetOptimizedRepList passes to the property lookup; offsets and widths are the ones it
// compares. ItRadius and ItHeight are typed by their 32-bit integer compares. The class size
// is not established here.
class ASInteractObject : public AActor {
public:
    virtual ~ASInteractObject();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                      UPackageMap *Map, UActorChannel *Channel);
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    INT      ItRadius;
    INT      ItHeight;
    BYTE     unk_300[0x328 - 0x300];
    BITFIELD bInUse : 1, bUsable : 1, bInteractInFront : 1, bInteractInFrontWithCollisions : 1;
    BYTE     unk_32c[0x358 - 0x32c];
    BITFIELD unk_358_b0 : 1, bPresenceDetected : 1;
    INT      iReusableTime;
    INT      iLastUsedTime;
};

#endif
