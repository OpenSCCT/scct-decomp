// versus_player_profile_natives.h -- a player's saved settings and keyboard configurations
//
// Members and natives of SBase.SPlayerProfile come from the retail script class.
#pragma once
#include "versus_core_natives.h"

extern "C" {
__declspec(dllimport) TCHAR *__cdecl wcscpy(TCHAR *Dest, const TCHAR *Src);
__declspec(dllimport) TCHAR *__cdecl wcscat(TCHAR *Dest, const TCHAR *Src);
__declspec(dllimport) int __cdecl wcscmp(const TCHAR *A, const TCHAR *B);
double __cdecl pow(double Base, double Exponent);
}

INT __cdecl appSprintf(TCHAR *Dest, const TCHAR *Format, ...);

extern TCHAR GProfileDirectory[];       // 0x10c91d40, name invented

class FFileManager {
public:
    virtual void VirtualSlot00(); virtual void VirtualSlot01(); virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual INT FileSize(const TCHAR *Filename);        // +0x10
    virtual UBOOL Delete(const TCHAR *Filename, UBOOL bRequireExists, UBOOL bEvenReadOnly);
    virtual void VirtualSlot06(); virtual void VirtualSlot07(); virtual void VirtualSlot08();
    virtual void VirtualSlot09(); virtual void VirtualSlot10(); virtual void VirtualSlot11();
    virtual TArray<FString> FindFiles(const TCHAR *Filename, UBOOL bFiles, UBOOL bDirectories);
};
extern FFileManager *GFileManager;

// SBase.SPlayerProfile
class USPlayerProfile : public UObject {
public:
    class UObject *Controller;                  // +0x28
    class UClass  *ATTEquipment[4];
    class UClass  *DEFEquipment[4];
    class UClass  *ATTWeapClass;
    class UClass  *DEFWeapClass;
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

    // The names of the four that no native is are ours.
    void LoadKeyboard(const TCHAR *ProfileName, BYTE ConfigNumber);
    void SaveKeyboard(const TCHAR *ProfileName, BYTE ConfigNumber);
    bool IsTutorialDone(BYTE NumTut, BYTE Team);
    bool HasPlayedMap(FString Map);

    DECLARE_NATIVE(execSaveProfile)
    DECLARE_NATIVE(execLoadProfile)
    DECLARE_NATIVE(execLoadKeyboardConfig)
    DECLARE_NATIVE(execSaveKeyboardConfig)
    DECLARE_NATIVE(execDeleteProfile)
    DECLARE_NATIVE(execGetProfileList)
    DECLARE_NATIVE(execSetMapTutorialDone)
    DECLARE_NATIVE(execGetMapTutorialDone)
    DECLARE_NATIVE(execisMapAlreadyPlayed)
};
