// mission_replication.h -- SMission members its replication list reads.
#ifndef VERSUS_GAME_REPLICATION_MISSION_REPLICATION_H
#define VERSUS_GAME_REPLICATION_MISSION_REPLICATION_H

#include "objective_replication.h"

// SMission (registered class object at retail 0x10c9a5c0). Its replication list calls
// ASObjective's directly, so that class is written as the base. Member names are the
// hardcoded property names GetOptimizedRepList passes to the property lookup; offsets and
// widths are the ones it compares. The class size is not established here.
class ASMission : public ASObjective {
public:
    virtual ~ASMission();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                      UPackageMap *Map, UActorChannel *Channel);
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    BYTE unk_35c[0x380 - 0x35c];
    INT  ObjectivesLeft;
    INT  TotalObjectivesLeft;
};

#endif
