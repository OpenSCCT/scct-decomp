// player_profile_class.h -- SBase.SPlayerProfile, a player's saved settings (Versus)
#ifndef VERSUS_GAME_MISSION_PLAYER_PROFILE_CLASS_H
#define VERSUS_GAME_MISSION_PLAYER_PROFILE_CLASS_H

// Members, natives and the event come from the retail script class: 0xe4 bytes, 22 virtual
// functions. The includer brings UObject, FString and TArray.

class ASPlayerController;
class UClass;
struct FFrame;

// SBase.SPlayerProfile
class USPlayerProfile : public UObject {
public:
    virtual ~USPlayerProfile();

    UObject *Controller;                  // +0x28
    UClass *ATTEquipment[4];
    UClass *DEFEquipment[4];
    UClass *ATTWeapClass;
    UClass *DEFWeapClass;
    FString        PlayerName;                  // +0x54
    FString        Gamertag;
    FString        LobbyName;
    INT            NumMesh;                     // +0x78
    INT            NumTeam;
    INT            i;
    DWORD          bInvertY : 1;                // +0x84
    DWORD          bInvertX : 1;
    DWORD          bVibration : 1;
    DWORD          bAutoCenter : 1;
    DWORD          bInFeet : 1;
    DWORD          bQuickTurn : 1;
    DWORD          bAllowVoiceChat : 1;
    DWORD          bAppearOffline : 1;
    DWORD          bVoiceOnSpeaker : 1;
    BYTE           VoiceChatQuality;            // +0x88
    INT            VoiceMask;
    FLOAT          EffectVolume;                // +0x90
    FLOAT          MusicVolume;
    FLOAT          VoiceVolume;
    FLOAT          VoiceChatVolume;
    FLOAT          MouseSensitivity;            // +0xa0
    DWORD          bDisplayMessage : 1;
    INT            DecalX;
    INT            DecalY;
    INT            MapsPlayed[2];               // +0xb0
    INT            TotalPlayingTime;
    DWORD          bDisplayHelpInGame : 1;      // +0xbc
    DWORD          bNewProfile : 1;
    DWORD          bEditGadget : 1;
    DWORD          bExamDone : 1;
    DWORD          bExamJustCompleted : 1;
    DWORD          bKeyboardConfigHasChanged : 1;
    DWORD          bVisibleFromDedicatedServer : 1;
    BYTE           TutorialAdvancementATT;      // +0xc0: a bit for each tutorial done
    BYTE           TutorialAdvancementDEF;
    INT            ScreenRes;
    INT            GraphQual;
    INT            GraphPostQual;
    BYTE           SelectedKeyboard;            // +0xd0
    BYTE           SelectedMouse;
    DWORD          bEAX : 1;
    TArray<FString> GameRes;                    // +0xd8

    void LoadConfig(DWORD Flags, UClass *InClass, const TCHAR *Filename);

    // The names of the four that no native is and SetMapPlayed are ours.
    void LoadKeyboard(const TCHAR *ProfileName, BYTE ConfigNumber);
    void SaveKeyboard(const TCHAR *ProfileName, BYTE ConfigNumber);
    bool IsTutorialDone(BYTE NumTut, BYTE Team);
    bool HasPlayedMap(FString Map);
    void SetMapPlayed(FString Map);
    FString eventGetIcoGadgetInCurrentTeam(INT Index, ASPlayerController *Controller);

    void execSaveProfile(FFrame &Stack, void *const Result);
    void execLoadProfile(FFrame &Stack, void *const Result);
    void execLoadKeyboardConfig(FFrame &Stack, void *const Result);
    void execSaveKeyboardConfig(FFrame &Stack, void *const Result);
    void execDeleteProfile(FFrame &Stack, void *const Result);
    void execGetProfileList(FFrame &Stack, void *const Result);
    void execSetMapTutorialDone(FFrame &Stack, void *const Result);
    void execGetMapTutorialDone(FFrame &Stack, void *const Result);
    void execsetMapAlreadyPlayed(FFrame &Stack, void *const Result);
    void execisMapAlreadyPlayed(FFrame &Stack, void *const Result);
};

#endif
