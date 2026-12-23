// s_team_info_replication.h -- STeamInfo members its replication list reads.
#ifndef VERSUS_GAME_REPLICATION_S_TEAM_INFO_REPLICATION_H
#define VERSUS_GAME_REPLICATION_S_TEAM_INFO_REPLICATION_H

#include "../../actor/team_replication_info.h"

// STeamInfo (registered class object at retail 0x10ca18a0). Its replication list calls
// ATeamInfo's directly, so that class is written as the base. Member names are the hardcoded
// property names GetOptimizedRepList passes to the property lookup; offsets and widths are
// the ones it compares. The class size is not established here.
class ASTeamInfo : public ATeamInfo {
public:
    virtual ~ASTeamInfo();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                      UPackageMap *Map, UActorChannel *Channel);
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    BYTE unk_324[0x360 - 0x324];
    BYTE bDisallowedInv;
    BYTE unk_361[0x370 - 0x361];
    INT  iNBGadgets;
    INT  iNbObjectivesTaken;
};

#endif
