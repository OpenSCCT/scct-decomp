// mission_manager.h -- UEMissionManager
#ifndef CAMPAIGN_GAME_MISSION_MISSION_MANAGER_H
#define CAMPAIGN_GAME_MISSION_MISSION_MANAGER_H

#include "../../object/object.h"
#include "../echelon_enums.h"
#include "../../object/object_enums.h"
#include "../event_names.h"

class UObject;
class AEPawn;
class AActor;
class AEPlayerController;
class UEGlobalMissionManager;
class USound;

enum EAttachType {
    EAttachType_None,
    EAttachType_Standard,
    EAttachType_Launcher,
    EAttachType_Sniper,
    EAttachType_Shotgun,
};

enum ELOADOUTTYPE {
    ELOADOUTTYPE_DEFAULT,
    ELOADOUTTYPE_STEALTH,
    ELOADOUTTYPE_ASSAULT,
    ELOADOUTTYPE_HOST,
    ELOADOUTTYPE_CLIENT,
    ELOADOUTTYPE_HOST_ELITE,
    ELOADOUTTYPE_CLIENT_ELITE,
};

enum EMissionStatus {
    eMissionStatus_none,
    eMissionStatus_success,
    eMissionStatus_failed,
};

enum EMissionFailureReason {
    eMissionFailureReason_none,
    eMissionFailureReason_General,
};

enum EDOCUMENTTYPE {
    EDOCTYPENONE,
    EDOCTYPEEMAIL,
    EDOCTYPESOUND,
    EDOCTYPEIMAGE,
};

enum eSpecialEvent {
    SPECIALEVENT_NONE,
    SPECIALEVENT_NOTEBOOK,
    SPECIALEVENT_GOAL,
    SPECIALEVENT_RECON,
};

// Echelon.EMissionManager.sMMStatAction: 0x8 bytes
struct FsMMStatAction {
    BYTE m_statActionType;  // eMMStatAction
    AActor *ReferenceData;
};

// Echelon.EMissionManager.sPSObjective: 0x50 bytes
struct FsPSObjective {
    FString Package;
    FString section;
    FString Key;
    FString ID;
    BYTE ObjectiveType;  // ePSObjectiveType
    BYTE ObjectiveRule;  // ePSObjectiveRule
    INT ObjectiveRatingPt;
    FLOAT TimeLimit;
    BYTE ObjectiveStatus;  // ePSObjectiveStatus
    INT ObjectivePriority;
    FString detailkey;
};

// Echelon.EMissionManager.stNoteInfo: 0x30 bytes
struct FstNoteInfo {
    FString Note;
    FString Package;
    FString section;
    FString Key;
};

// Echelon.EMissionManager.SDOCUMENT: 0x2c bytes
struct FSDOCUMENT {
    BYTE m_eDocType;  // EDOCUMENTTYPE
    UObject *m_objContent;
    FString m_szLocation;
    FString m_szFrom;
    FString m_szFile;
};

// Echelon.EMissionManager.eCOMMUNICATION: 0x2c bytes
struct FeCOMMUNICATION {
    BYTE m_eType;
    BYTE m_szSpecialEvent;
    FString m_szMessage;
    FString m_szSpecialMessage;
    USound *m_sndVoiceMessage;
    AActor *m_pOwner;
    FLOAT m_fDuration;
    FLOAT m_fTimeElapsed;
};

// Echelon.EMissionManager: 0xf0 bytes, 24 virtual functions
class UEMissionManager : public UObject {
public:
    AEPlayerController *m_EPC;
    UEGlobalMissionManager *pGMM;
    BYTE StartupAttach;  // EAttachType
    INT AttachForegrip;
    INT AttachLauncher;
    INT AttachSniper;
    INT AttachShotgun;
    INT AmmoClipSC20k;
    INT AmmoClip57;
    INT AmmoClipShotgun;
    INT AmmoClipSniper;
    INT StickyCamera;
    INT StickyShocker;
    INT GazGrenade;
    INT RingAirfoilRound;
    INT FragGrenade;
    INT FlashGrenade;
    INT SmokeGrenade;
    INT WallMine;
    INT m_iInventoryLimitation;
    FStringNoInit m_szInventoryMapName;
    BYTE m_eLoadoutType;  // ELOADOUTTYPE
    TArrayNoInit<FsMMStatAction> MissionStats;
    TArrayNoInit<INT> StatActionMalus;
    FLOAT prevMapTime;
    DWORD ZeroStats : 1;
    TArrayNoInit<FsPSObjective> Objectives;
    BYTE m_eMissionStatus;  // EMissionStatus
    BYTE m_eMissionFailureReason;  // EMissionFailureReason
    TArrayNoInit<FstNoteInfo> Notes;
    FLOAT m_fCountdown;
    TArrayNoInit<FSDOCUMENT> m_arrDocuments;
    TArrayNoInit<FeCOMMUNICATION> m_arrCommunications;
    FStringNoInit m_szMessage;
    DWORD m_bObjectivesChanged : 1;
    DWORD m_bNotesChanged : 1;

    UEMissionManager();
    virtual ~UEMissionManager() { ConditionalDestroy(); }

    void ObjectiveRemove(const FString &id, const ePSObjectiveStatus &Status);
    void ObjectiveAdd(const FString &package, const FString &section, const FString &key,
        const FString &id, const ePSObjectiveType &type, const INT &ratingpt,
        const ePSObjectiveRule &rule, const FLOAT &TimeLimit, const INT &ObjectivePriority,
        const FString &detailkey);
    void AddStats(eMMStatAction action, AActor *reference);
    INT GetStatsPerAction(eMMStatAction action) const
    {
        INT Count = 0;
        for (INT i = 0; i < MissionStats.Num(); i++) {
            if (MissionStats(i).m_statActionType == action)
                Count++;
        }
        return Count;
    }
    INT GetMissionStats(INT &totalObj, INT &completedObj) const;
    void AddNote(const FString &package, const FString &section, const FString &key);
    void AddNote(const FString &note);
    void AddDocument(EDOCUMENTTYPE eDocType, const UObject *pContent, const FString &from,
        const FString &file);
    void AddCommunication(AActor *pOwner, eTransmissionType eType, const TCHAR *szText,
        USound *pSound, eSpecialEvent eEvent, const TCHAR *szSpecialText);
    void *GetCommunication();
    void RemoveCommunication();
    FString GetMessage();
    void SetMessage(const FString &szMsg);
    void EmptyMessage();
    void UseInventoryLimitation(INT iLimit);
    UBOOL ApplyCurrentEquipments();
    UBOOL ClearCurrentEquipments();
    UBOOL GiveEquipments(const FString &szMapName, ELOADOUTTYPE eType);
    UBOOL ReloadEquipments(const TCHAR *szType);
    UBOOL RetrieveEquipmentSetup(const FString &szMapName);
    UBOOL RetrieveEquipmentSetup(const FString &szMapName, ELOADOUTTYPE eType);
    void SetupPlayer(AEPlayerController *epc);
    UBOOL LoadEquipmentsSetup(const TCHAR *szFile = 0);

    // Functions that scripts call.
    void execAddStats(FFrame &Stack, void *const Result);
    void execSetupPlayer(FFrame &Stack, void *const Result);
    void execObjectiveAdd(FFrame &Stack, void *const Result);
    void execObjectiveRemove(FFrame &Stack, void *const Result);
    void execRetrieveEquipmentSetup(FFrame &Stack, void *const Result);

    // Events that the scripts define.
    void eventInitInventory(AEPawn *Pawn, UBOOL bLoading)
    {
        struct {
            AEPawn *Pawn;
            UBOOL bLoading;
        } Parms;
        Parms.Pawn = Pawn;
        Parms.bLoading = bLoading;
        ProcessEvent(FindFunctionChecked(ECHELON_InitInventory), &Parms);
    }

    DECLARE_LAZY_CLASS_IN(UEMissionManager, L"Echelon")
};

#endif // CAMPAIGN_GAME_MISSION_MISSION_MANAGER_H
