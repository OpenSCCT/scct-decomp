// global_mission_manager.h -- UEGlobalMissionManager
#ifndef CAMPAIGN_GAME_MISSION_GLOBAL_MISSION_MANAGER_H
#define CAMPAIGN_GAME_MISSION_GLOBAL_MISSION_MANAGER_H

#include "../../object/object.h"

class APlayerController;
class ULevel;
struct FSDOCUMENT;
struct FsPSObjective;
struct FstNoteInfo;

// Echelon.EGlobalMissionManager: 0x38 bytes, 24 virtual functions
class UEGlobalMissionManager : public UObject {
public:
    ULevel *Level;
    TArrayNoInit<APlayerController *> playerList;

    UEGlobalMissionManager();
    virtual ~UEGlobalMissionManager() { ConditionalDestroy(); }

    void AddPlayer(APlayerController *Player);  // 0x334dc0; the name is invented
    void RemovePlayer(APlayerController *Player);  // 0x334dd0; the name is invented

    // They pass what one player learned to the others. The names are invented after their callers in UEMissionManager.
    void ObjectiveRemove(APlayerController *Source, const FsPSObjective &Objective);  // 0x334bf0
    void ObjectiveAdd(APlayerController *Source, const FsPSObjective &Objective);  // 0x334fb0
    void AddNote(APlayerController *Source, const FstNoteInfo &Note);  // 0x335040
    void AddDocument(APlayerController *Source, const FSDOCUMENT &Document);  // 0x335110

    DECLARE_LAZY_CLASS_IN(UEGlobalMissionManager, L"Echelon")
};

#endif // CAMPAIGN_GAME_MISSION_GLOBAL_MISSION_MANAGER_H
