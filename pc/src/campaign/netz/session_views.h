// session_views.h -- what the functions of the co-op session share
//
// VIEW: part of the state of the session, to be joined with netz_globals.h. All names are invented
// unless a comment says where they come from.
#ifndef CAMPAIGN_NETZ_SESSION_VIEWS_H
#define CAMPAIGN_NETZ_SESSION_VIEWS_H

#include "../core/containers.h"
#include "../core/random_source.h"
#include "../lib/quazal/clock.h"
#include "../lib/quazal/platform_api.h"
#include "netz_globals.h"

struct FPlayerKey;

namespace Quazal {

class DOHandle;
class DuplicatedObject;
class PlayerInformation;
class SessionDescription;
unsigned int GetLastErrorCode();                    // 0x4978a0

} // namespace Quazal

extern "C" __declspec(dllimport) long __stdcall InterlockedExchange(long *Target, long Value);

// The lock of the listeners, and whether it is there.
extern _RTL_CRITICAL_SECTION GListenerLock;         // 0x111f5574
extern long GListenerLockReady;                     // 0x111f5594

// Whether two stations play together.
extern UBOOL GCoopGame;                             // 0x111f55a0

// How many blocks of the network library are in use.
extern INT GNetZBlocks;                             // 0x111f55fc

// The text of an error of the network library. The name is invented.
bool GetErrorText(unsigned int Code, TCHAR *Text, unsigned int Capacity);       // 0x496420

// VIEW: struct FMatchSettings, to be joined with menus/match_settings.h
struct FMatchSettings {
    FMatchSettings() { Reset(); }
    FMatchSettings &operator=(const FMatchSettings &Other);      // 0x5c6d0
    void Reset();                                   // 0x5c840

    TCHAR Url[0x200];
    TCHAR Name[20];                                 // 0x400
    TCHAR Password[16];                             // 0x428
    INT unk_448;
    INT Version;
    INT MaxPlayers;                                 // 0x450
    INT NumPlayers;
    UBOOL bPrivate;
    INT Mission;
    INT Difficulty;                                 // 0x460
    INT Skills;
    INT Mode;
    INT PrefLanguage;
    UBOOL bVoiceOnly;                               // 0x470
    UBOOL bFriendlyFire;
    UBOOL bSaved;
    INT SavedId[5];
    TCHAR MassiveName[20];                          // 0x490
    TCHAR Address[0x200];                           // 0x4b8
    INT Port;                                       // 0x8b8
    UBOOL bOnline;
    INT RoomID;
    INT LobbyID;
    INT LobbyServerID;                              // 0x8c8
};

// The session calls the methods of one such object. VIEW: to be joined with
// menus/session_listener.h
class CSessionListener {
public:
    virtual void OnSessionEvent(INT Event) {}       // 0x221ae0
    virtual void OnPlayerAdded(INT Player) {}       // 0x221af0
    virtual void OnPlayerRemoved(INT Player) {}     // 0x221b00
    virtual void OnPlayersChanged() {}              // 0x221b10
    virtual void OnSessionEnded() {}                // 0x221b20
};

// The settings of the match that was asked for.
extern FMatchSettings GRequestedSettings;           // 0x111f5630
extern INT GSessionRequestKind;                     // 0x111f55e4

// Where the main loop gets the length of a step from.
typedef FLOAT (*FrameTimeSource)();
extern FrameTimeSource GFrameTimeSource;            // 0x111b117c
FLOAT GetDefaultFrameTime();                        // 0x5b6a0: a thirtieth of a second

// The time of a step. The name is invented.
class CoopStepTime {
public:
    void Set(Quazal::Time InValue);                 // 0x4f4390

    Quazal::Time Value;
};

// The steps of the co-op session. The random numbers are the same on both stations.
class CoopSteps {
public:
    FLOAT GetRandomFloat(FLOAT Limit);              // 0x4f21b0
    INT GetRandomNumber(INT Limit);                 // 0x4f21c0
    bool Unk_10df21d0(BYTE Value);                  // 0x4f21d0
    bool Unk_10df2260(INT Value);                   // 0x4f2260
    bool Unk_10df22a0(INT Value);                   // 0x4f22a0
    bool Unk_10df22c0(INT Value);                   // 0x4f22c0
    bool Unk_10df22e0(INT Value);                   // 0x4f22e0
    void SetMode(INT Mode);                         // 0x4f2300
    void RemoveObject(Quazal::DuplicatedObject *Object, INT Timeout);   // 0x4f2df0
    Quazal::DOHandle GetStation(INT Number);        // 0x4f3c70
    Quazal::DuplicatedObject *MakeObject(unsigned int ClassId, Quazal::DOHandle Station,
                                        INT Timeout);       // 0x4f29d0
    bool StartAt(Quazal::Time Now);                 // 0x4f3840
    bool CanStop();                                 // 0x4f2690
    bool IsStopped();                               // 0x4f36c0
    INT StopAt(Quazal::Time Now);                   // 0x4f40a0
    INT StopNow() { return StopAt(Quazal::Clock::GetLocalTime()); }
    bool StartNow() { return StartAt(Quazal::Clock::GetLocalTime()); }
    bool Start(INT Stations, INT Rate);             // 0x4f3660
    void EndStep(Quazal::Time Now);                 // 0x4f3fd0
    Quazal::Time GetTime() const { return StepTime.Value; }

    BYTE unk_0[0x54];
    CoopStepTime StepTime;                          // 0x54
    INT  CurrentStep;                               // 0x5c
    INT  InputStep;                                 // 0x60
    BYTE unk_64[4];
    INT  State;                                     // 0x68
    BYTE unk_6c[0x10];
    DWORD StepsPerSecond;                           // 0x7c
};
CoopSteps *GetCoopSteps();                          // 0x4f2d30
extern CoopSteps *GCoopSteps;                       // 0x111f55a4

extern BYTE GCoopFlags;                             // 0x111f55b0
extern INT GUnk_111f5558;
extern UBOOL GUnk_111f5590;
extern INT GSessionEvent;                           // 0x111f55b8
extern INT GSessionError;                           // 0x111f55bc

// The listeners of the session. VIEW: the array of netz_globals.h with its type.
extern TArray<CSessionListener *> GSessionListeners;        // 0x111f5f08

// A count of bytes. The names are invented.
class TrafficCount {
public:
    TrafficCount(INT InCount);                      // 0x4f4280
    TrafficCount(const TrafficCount &Other) : Count(Other.Count) {}
    ~TrafficCount();                                // 0x4f4290
    TrafficCount operator=(const TrafficCount &Other)
    {
        Count = Other.Count;
        return *this;
    }
    TrafficCount operator+(INT Bytes) const;        // 0x4f4310
    TrafficCount operator+=(INT Bytes);             // 0x5c5b0

    INT Count;
};
extern TrafficCount GTrafficA;                      // 0x111f5f14
extern TrafficCount GTrafficB;                      // 0x111f5f18

// An actor that the other station has to hear of. The name is invented.
class NetZActorView {
public:
    BYTE unk_0[0x39c];
    INT unk_39c;
};

// A player. The names are invented.
class NetZPlayerView {
public:
    virtual void unk_slot_0(); virtual void unk_slot_1(); virtual void unk_slot_2();
    virtual void unk_slot_3(); virtual void unk_slot_4(); virtual void unk_slot_5();
    virtual void unk_slot_6(); virtual void unk_slot_7(); virtual void unk_slot_8();
    virtual void unk_slot_9(); virtual void unk_slot_10(); virtual void unk_slot_11();
    virtual void unk_slot_12(); virtual void unk_slot_13(); virtual void unk_slot_14();
    virtual void unk_slot_15(); virtual void unk_slot_16(); virtual void unk_slot_17();
    virtual void unk_slot_18(); virtual void unk_slot_19(); virtual void unk_slot_20();
    virtual void unk_slot_21(); virtual void unk_slot_22(); virtual void unk_slot_23();
    virtual void unk_slot_24(); virtual void unk_slot_25(); virtual void unk_slot_26();
    virtual void unk_slot_27(); virtual void unk_slot_28(); virtual void unk_slot_29();
    virtual void unk_slot_30(); virtual void unk_slot_31(); virtual void unk_slot_32();
    virtual void unk_slot_33(); virtual void unk_slot_34();
    virtual void unk_slot_35(INT Value);

    BYTE unk_4[0xed8 - 4];
    class CoopPlayerInput *Input;                   // 0xed8
};

// The players of a viewport. The names are invented.
class NetZPlayerTable {
public:
    NetZPlayerView *GetPlayer(BYTE Index);          // 0x145bf0
    BYTE GetCount();                                // 0x145e10
};

// VIEW: class UViewport, to be joined with engine/viewport.h
class NetZViewportView {
public:
    BYTE unk_0[0x30];
    NetZActorView *Actor;                           // 0x30
    BYTE unk_34[0x30];
    NetZPlayerTable *Players;                       // 0x64
};

// VIEW: class UClient, to be joined with engine/viewport.h
class NetZClientView {
public:
    BYTE unk_0[0x2c];
    TArray<NetZViewportView *> Viewports;           // 0x2c
};

// VIEW: class UGameEngine, to be joined with engine/game_engine.h
class NetZEngineView {
public:
    virtual void unk_slot_0(); virtual void unk_slot_1(); virtual void unk_slot_2();
    virtual void unk_slot_3(); virtual void unk_slot_4(); virtual void unk_slot_5();
    virtual void unk_slot_6(); virtual void unk_slot_7(); virtual void unk_slot_8();
    virtual void unk_slot_9(); virtual void unk_slot_10(); virtual void unk_slot_11();
    virtual void unk_slot_12(); virtual void unk_slot_13(); virtual void unk_slot_14();
    virtual void unk_slot_15(); virtual void unk_slot_16(); virtual void unk_slot_17();
    virtual void unk_slot_18(); virtual void unk_slot_19(); virtual void unk_slot_20();
    virtual void unk_slot_21(); virtual void unk_slot_22(); virtual void unk_slot_23();
    virtual void unk_slot_24(); virtual void unk_slot_25(); virtual void unk_slot_26();
    virtual void unk_slot_27(); virtual void unk_slot_28(); virtual void unk_slot_29();
    virtual void unk_slot_30(); virtual void unk_slot_31(); virtual void unk_slot_32();
    virtual void unk_slot_33(); virtual void unk_slot_34(); virtual void unk_slot_35();
    virtual void unk_slot_36(); virtual void unk_slot_37(); virtual void unk_slot_38();
    virtual void unk_slot_39(); virtual void unk_slot_40(); virtual void unk_slot_41();
    virtual void unk_slot_42(); virtual void unk_slot_43(); virtual void unk_slot_44();
    virtual void unk_slot_45(); virtual void unk_slot_46(); virtual void unk_slot_47();
    virtual void unk_slot_48(); virtual void unk_slot_49(); virtual void unk_slot_50();
    virtual void unk_slot_51(); virtual void unk_slot_52(); virtual void unk_slot_53();
    virtual INT unk_slot_54();

    void SetOnlineGame(INT Value);                  // 0x139dd0

    BYTE unk_4[0x40];
    NetZClientView *Client;                         // 0x44
    void *Level;                                    // 0x48
    BYTE unk_4c[0x64];
    INT PlayerNumber;                               // 0xb0
};
inline NetZEngineView *GetNetZEngine() { return (NetZEngineView *)GUnk_111f5554; }

extern "C" char *__stdcall inet_ntoa(unsigned long Address);      // 0x467780

unsigned char Unk_10d810c0();       // the state of this station in the session, or 0

// Whether the state of this station is 1. The name is invented.
static __forceinline int IsInFirstState()
{
    if (GUnk_111f559c)
        return Unk_10d810c0() == 1;
    return 0;
}

// Whether this station is in a session, in state 2 or 1. The name is invented.
static __forceinline UBOOL IsInAnyState()
{
    if ((GUnk_111f559c && Unk_10d810c0() == 2) || IsInFirstState())
        return 1;
    return 0;
}

// What is known of the player at this station. The name is invented.
static __forceinline Quazal::PlayerInformation *GetLocalInformation()
{
    return (Quazal::PlayerInformation *)GUnk_111f55a8;
}

// LockListeners (0x5b710): enters the lock of the listeners when there is one. The name is
// invented.
inline void LockListeners()
{
    if (InterlockedExchange(&GListenerLockReady, GListenerLockReady))
        EnterCriticalSection(&GListenerLock);
}

// UnlockListeners (0x5b740): leaves the lock of the listeners when there is one. The name is
// invented.
inline void UnlockListeners()
{
    if (InterlockedExchange(&GListenerLockReady, GListenerLockReady))
        LeaveCriticalSection(&GListenerLock);
}

BYTE GetPlayerNumber();                             // 0x5ba60

// The network library as the session sees it.
class NetZCoreView {
public:
    BYTE unk_0[0x38];
    BYTE bStarted;                                  // 0x38
};

extern _RTL_CRITICAL_SECTION GSettingsLock;         // 0x111f5508
UBOOL ReadMatchSettings(const Quazal::SessionDescription *Description,
                        FMatchSettings *Settings);          // 0x5d250

// What the other station gets to know when the game stops. The names are invented.
struct FPauseMessage {
    _WORD Number;
    UBOOL bPause;
    INT unk_8;
    INT unk_c;
};
void SendCoopMessage(INT Message, void *Data);      // 0x5e000

extern INT GUnk_111f5604;
extern _RTL_CRITICAL_SECTION GCoopMessageLock;      // 0x111f5520
extern long GUnk_111f5598;
extern UBOOL GUnk_111f55d0;
extern UBOOL GUnk_111f55f8;
extern UBOOL GOnlineSession;
extern __int64 GFrameTime;                          // 0x111c8b38
extern BYTE GCoopMessageSizes[];                    // 0x111b1144

// The sessions that were found.
extern TArray<FMatchSettings *> GFoundSessions;               // 0x111f5efc

void Unk_1095f100(INT Value);                       // 0x5f100: makes the object of the call

DWORD GetCoopTime();                                // 0x5dfc0
UBOOL GetMatchSettings(FMatchSettings *Settings);   // 0x5d700
UBOOL SetMatchSettings(const FMatchSettings *Settings);     // 0x60ca0
UBOOL WriteMatchSettings(const FMatchSettings *Settings);   // 0x60080
UBOOL IsCoopSessionRunning();                       // 0x5d1c0
void SetSessionEvent(INT Event, INT Error);         // 0x5ecc0
void TellListeners();                               // 0x5d1e0
bool IsOnlineServiceActive();                       // 0x1a41c0

// The key that names a player in the online service. The name is invented.
struct FPlayerKey {
    INT unk_0[5];
};
bool Unk_10aa4930(FPlayerKey *Key);

// The identification of a match that was not saved.
extern const BYTE GNoSavedId[20];                   // 0x110b8163

// What the menus get to know of a player: 0xb0 bytes. VIEW: to be joined with menus/in_game_menus.h
struct FSessionPlayer {
    FSessionPlayer();                               // 0x5c930
    FSessionPlayer &operator=(const FSessionPlayer &Other);    // 0x5c9c0

    TCHAR Name[20];
    BYTE unk_28;
    BYTE bHasVoice;                                 // 0x29
    BYTE unk_2a;
    INT unk_2c;
    BYTE Number;                                    // 0x30
    BYTE unk_31;
    BYTE unk_32;
    BYTE unk_33;
    BYTE unk_34;
    INT Statistics[0x11];                           // 0x38
    INT unk_7c;
    INT unk_80;
    INT unk_84;
    BYTE unk_88;
    BYTE unk_89[20];
    BYTE unk_9d[16];
};
void GetPlayer(Quazal::PlayerInformation *Information, FSessionPlayer *Player);      // 0x5de00

#endif // CAMPAIGN_NETZ_SESSION_VIEWS_H
