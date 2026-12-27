// level_received_text.h -- what a level needs to answer the control lines of a connection
//
// Offsets come from the retail code at 0xf78e0-0xf823b. Class names are the engine's
// registrations; script members and events carry the names of the script packages. Members with
// another source are marked where they stand.
#ifndef VERSUS_LEVEL_LEVEL_RECEIVED_TEXT_H
#define VERSUS_LEVEL_LEVEL_RECEIVED_TEXT_H

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/guid.h"
#include "../core/exec.h"
#include "../service/travel_globals.h"
#include "../core/name.h"
#include "../core/output_device.h"
#include "../ubi/ubi_globals.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "../actor/net_role.h"
#include "../service/travel_classes.h"
#include "../engine/url.h"

typedef unsigned int UINT;

extern "C" {
__declspec(dllimport) int __cdecl _wtoi(const TCHAR *Text);
__declspec(dllimport) TCHAR *__cdecl wcsncpy(TCHAR *Dest, const TCHAR *Src, UINT Count);
}

DWORD appCycles();
inline INT appAtoi(const TCHAR *Text) { return _wtoi(Text); }

template <class T> inline T Min(const T A, const T B) { return A <= B ? A : B; }
template <class T> inline T Clamp(const T X, const T Low, const T High)
{
    return X < Low ? Low : X < High ? X : High;
}

class UFunction;
class ULevel;

#include "../core/array_iterator.h"
#include "../net/net_driver.h"

UBOOL GuidsEqual(const FGuid &First, const FGuid &Second);      // name recorded with 0xf8810

UBOOL ParseCommand(const TCHAR **Stream, const TCHAR *Match);
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, INT &Value);
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, TCHAR *Value, INT MaxLen);
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, FGuid &Guid);

// Told when the player is taken elsewhere.
class ULANErrorHandler : public UObject {
public:
    void eventTravelError(BYTE Reason)
    {
        struct { BYTE Reason; } Parms;
        Parms.Reason = Reason;
        ProcessEvent(FindFunctionChecked(NAME_ErrorEventLAN), &Parms);
    }
};

enum { TRAVELNOTICE_InvalidCDKey = 11 };        // name invented

extern INT _lan_mode;

// One package both ends agreed on: 0x44 bytes.
struct FPackageInfo {
    FString  URL;
    UObject *Linker;                // +0x0c
    UObject *Parent;
    FGuid    Guid;                  // +0x14
    BYTE     unk_24[0x38 - 0x24];
    INT      LocalGeneration;       // +0x38
    INT      RemoteGeneration;      // +0x3c
    DWORD    PackageFlags;

    ~FPackageInfo();
};

class UPackageMap : public UObject {
public:
    void Copy(const UPackageMap &Other);    // 0x5a260

    TArray<FPackageInfo> List;      // +0x28
};

class AActor : public UObject {
public:
    BYTE unk_28[0x2dd - 0x28];
    BYTE RemoteRole;                // +0x2dd
    BYTE Role;                      // +0x2de
    BYTE unk_2df;
};

class APlayerController : public AActor {
public:
    static UObject PrivateStaticClass;

    void eventInitInputSystem();
    void eventTravelPostAccept();

    BYTE     unk_2e0[0x2fc - 0x2e0];
    AActor  *Pawn;                  // +0x2fc
    BYTE     unk_300[0x4a4 - 0x300];
    UPlayer *Player;                // +0x4a4
    BYTE     unk_4a8[0x4f0 - 0x4a8];
    DWORD    ShowFlags;             // +0x4f0
    BYTE     unk_4f4[0x4fc - 0x4f4];
    INT      RendMap;               // +0x4fc
};

class AGameInfo : public AActor {
public:
    void eventPreLogin(const FString &Options, const FString &Address, FString &Error);
    APlayerController *eventLogin(const FString &Portal, const FString &Options, FString &Error);
    void eventPostLogin(APlayerController *NewPlayer);

    BYTE     unk_2e0[0x2f8 - 0x2e0];
    BITFIELD bRestartLevel : 1;     // +0x2f8
    BITFIELD bPauseable : 1;
    BITFIELD bWeaponStay : 1;
    BITFIELD bCanChangeSkin : 1;
    BITFIELD bTeamGame : 1;
    BITFIELD bGameEnded : 1;
    BITFIELD bOverTime : 1;
    BITFIELD bAlternateMode : 1;
    BITFIELD bCanViewOthers : 1;
    BITFIELD bDelayedStart : 1;
    BITFIELD bWaitingToStartMatch : 1;
    BITFIELD bChangeLevels : 1;
    BITFIELD bAlreadyChanged : 1;
    BITFIELD bLoggingGame : 1;
    BITFIELD bEnableStatLogging : 1;
};

class ALevelInfo : public AActor {
public:
    BYTE       unk_2e0[0x434 - 0x2e0];
    BITFIELD   bLonePlayer : 1;     // +0x434
    BYTE       unk_438[0x4dc - 0x438];
    AGameInfo *Game;                // +0x4dc
};

class UViewport : public UPlayer {
};

class UClient : public UObject {
public:
    BYTE                unk_28[0x4];
    TArray<UViewport *> Viewports;      // +0x2c
};

class UEngine : public UObject {
public:
    virtual void Tick(); virtual void Init(); virtual void BrowseInitialMap();
    virtual void Exit(); virtual void VirtualSlot26(); virtual void Flush();
    virtual void UpdateGamma(); virtual void RestoreGamma(); virtual void Key();
    virtual void InputEvent(); virtual void Draw(); virtual void MouseDelta();
    virtual void VirtualSlot34(); virtual void VirtualSlot35(); virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void SetClientTravel(UPlayer *Player, const TCHAR *NextURL, UBOOL bItems,
                                 ETravelType TravelType);   // +0x98
    virtual INT ChallengeResponse(INT Challenge);           // +0x9c, name from its use

    BYTE     unk_28[0x8];
    UClient *Client;                // +0x30
};

class ULevel : public UObject, public FNetworkNotify {
public:
    ULevel();
    virtual INT NotifyAcceptingConnection();
    virtual void NotifyAcceptedConnection(UNetConnection *Connection);
    virtual UBOOL NotifyAcceptingChannel(UChannel *Channel);
    virtual ULevel *NotifyGetLevel();
    virtual void NotifyReceivedText(UNetConnection *Connection, const TCHAR *Text);

    void WelcomePlayer(UNetConnection *Connection, const TCHAR *Optional = L"");
    APlayerController *SpawnPlayActor(UPlayer *Player, ENetRole RemoteRole, const FURL &URL,
                                      FString &Error);
    ALevelInfo *GetLevelInfo() { return (ALevelInfo *)Actors(0); }

    TArray<AActor *> Actors;        // +0x2c
    BYTE             unk_38[0xec - 0x38];
    UNetDriver      *NetDriver;     // +0xec
    UEngine         *Engine;        // +0xf0
    FURL             URL;           // +0xf4
};

#endif
