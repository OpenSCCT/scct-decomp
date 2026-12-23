// objective_replication.h -- SObjective members its replication list reads.
#ifndef VERSUS_GAME_REPLICATION_OBJECTIVE_REPLICATION_H
#define VERSUS_GAME_REPLICATION_OBJECTIVE_REPLICATION_H

#include "../../actor/player_replication_info.h"

// SObjective (registered class object at retail 0x10c9db60). Its replication list calls no
// base implementation, so the base class is not established: AActor stands for it and the
// range from 0x2f8 is unknown. Member names are the hardcoded property names
// GetOptimizedRepList passes to the property lookup; offsets and widths are the ones it
// compares. The class size is not established here.
class ASObjective : public AActor {
public:
    virtual ~ASObjective();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                      UPackageMap *Map, UActorChannel *Channel);
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    BYTE     unk_2f8[0x338 - 0x2f8];
    INT      MinTriggerTime;
    BYTE     unk_33c[0x354 - 0x33c];
    BITFIELD unk_354_b0 : 3, ObjectiveTaken : 1;
    INT      iSimulatedObjectiveIsBeingTookUntil;
};

#endif
