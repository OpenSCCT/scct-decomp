// versus_team_replication_info.h -- Engine.TeamInfo members its replication list reads.
//
// versus_game_replication_info.h declares a shorter ATeamInfo without the GetOptimizedRepList
// override. This header declares the complete class for the unit that defines the override,
// so a unit includes one of the two headers, never both.
#ifndef VERSUS_TEAM_REPLICATION_INFO_H
#define VERSUS_TEAM_REPLICATION_INFO_H

#include "versus_player_replication_info.h"

// Engine.TeamInfo: 0x324 bytes, 78 virtual functions. Member names are the hardcoded property
// names GetOptimizedRepList passes to the property lookup; offsets and widths are the ones it
// compares. The two colours are typed by their 32-bit compare, and the script types of the
// object references are not checked.
class ATeamInfo : public AReplicationInfo {
public:
    virtual ~ATeamInfo();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                      UPackageMap *Map, UActorChannel *Channel);
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FString TeamName;
    INT     Size;
    INT     Score;
    INT     TeamIndex;
    DWORD   TeamColor;
    DWORD   AltTeamColor;
    UObject *HomeBase;
    BYTE    unk_31c[4];
    UObject *TeamIcon;
};

#endif
