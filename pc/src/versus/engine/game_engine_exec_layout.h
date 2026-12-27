// game_engine_exec_layout.h -- the classes the console commands of the game engine use
//
// Class and member names come from the class registrations and the script packages. The names of
// virtual functions follow what the commands do with them, as do UNetDriver::ServerConnection and
// UNetConnection::Channels. Offsets come from the commands' own code at 0xe86d0.
#ifndef VERSUS_ENGINE_GAME_ENGINE_EXEC_LAYOUT_H
#define VERSUS_ENGINE_GAME_ENGINE_EXEC_LAYOUT_H

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/exec.h"
#include "../core/name.h"
#include "../core/core_globals.h"
#include "../core/output_device.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "url_copy.h"
#include "../core/string_compare.h"
#include "../sound/audio_subsystem.h"
#include "../actor/game_info.h"
#include "../net/channels.h"
#include "../net/net_driver.h"
#include "../object/uclass.h"
#include "../object/struct_is_child_of.h"

extern "C" __declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *A, const TCHAR *B);
extern "C" __declspec(dllimport) int __cdecl _wtoi(const TCHAR *Text);
extern "C" __declspec(dllimport) void __stdcall PostQuitMessage(int ExitCode);

inline INT appStricmp(const TCHAR *A, const TCHAR *B) { return _wcsicmp(A, B); }
inline INT appAtoi(const TCHAR *Text) { return _wtoi(Text); }
inline INT appIsDigit(TCHAR c) { return c >= '0' && c <= '9'; }

// Asks the program to end.
inline void appRequestExit()
{
    PostQuitMessage(0);
    GIsRequestingExit = 1;
}

// Script and command text.
UBOOL ParseCommand(const TCHAR **Stream, const TCHAR *Match);
UBOOL ParseToken(const TCHAR *&Stream, TCHAR *Result, INT MaxLen, UBOOL UseEscape);

class UFunction;

#define ANY_PACKAGE ((UObject *)-1)

template<class T> inline T *FindObject(UObject *InOuter, const TCHAR *Name, UBOOL ExactClass = 0)
{
    return (T *)UObject::StaticFindObject(T::StaticClass(), InOuter, Name, ExactClass);
}

enum ENetMode { NM_Standalone, NM_DedicatedServer, NM_ListenServer, NM_Client };

class ULevel : public UObject {
public:
    BYTE             unk_28[0x2c - 0x28];
    TArray<AActor *> Actors;        // +0x2c
    BYTE             unk_38[0xec - 0x38];
    UNetDriver      *NetDriver;     // +0xec

    ALevelInfo *GetLevelInfo() { return (ALevelInfo *)Actors(0); }
    UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar);
};

class UViewport;

class UClient : public UObject {
public:
    BYTE                unk_28[0x2c - 0x28];
    TArray<UViewport *> Viewports;  // +0x2c
};

class FTravelInfo;                  // TMap<FString, FString>, only passed on

class UEngine : public UObject, public FExec {
public:
    virtual void Tick(); virtual void Init(); virtual void BrowseInitialMap();
    virtual void Exit(); virtual void VirtualSlot26(); virtual void Flush();
    virtual void UpdateGamma(); virtual void RestoreGamma(); virtual void Key();
    virtual void InputEvent(); virtual void Draw(); virtual void MouseDelta();
    virtual void VirtualSlot34(); virtual void VirtualSlot35(); virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void SetClientTravel(UViewport *Viewport, const TCHAR *NextURL, UBOOL bItems,
                                 ETravelType TravelType);               // +0x98
    virtual void ChallengeResponse();
    virtual FLOAT GetMaxTickRate();                                     // +0xa0
    virtual void SetProgress(); virtual void VirtualSlot42(); virtual void VirtualSlot43();
    virtual void VirtualSlot44(); virtual void VirtualSlot45(); virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar);
    void InitAudio();

    BYTE             unk_2c[0x30 - 0x2c];
    UClient         *Client;            // +0x30
    UAudioSubsystem *Audio;             // +0x34
    BYTE             unk_38[0xa8 - 0x38];
    FLOAT            CurrentTickRate;   // +0xa8
    BYTE             unk_ac[0x130 - 0xac];
};

class UGameEngine : public UEngine {
public:
    virtual UBOOL Browse(FURL URL, const FTravelInfo *TravelInfo, FString &Error);  // +0xc0
    virtual void VirtualSlot49();
    virtual void SaveGame(INT Position);    // +0xc8
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar);

    ULevel *GLevel;                 // +0x130
    ULevel *GEntry;                 // +0x134
    ULevel *GPendingLevel;          // +0x138
    FURL    LastURL;                // +0x13c
};

#endif // VERSUS_GAME_ENGINE_EXEC_LAYOUT_H
