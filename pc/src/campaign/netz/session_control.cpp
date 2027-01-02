// session_control.cpp -- makes, joins and ends the co-op session over the network library
//
// The functions stand in one file because the compiler puts some of them in line in others.
#include <stdio.h>
#include <string.h>

#include "../core/compiled_out_check.h"
#include "session_object_views.h"
#include "step_events.h"

// TraceLastError: reads the text of the last error of the network library. The name is invented.
static __forceinline void TraceLastError()
{
    TCHAR Text[256] = {0};
    GetErrorText(Quazal::GetLastErrorCode(), Text, 256);
}

// IsSessionIdle: whether no session is being made or joined. The name is invented.
static __forceinline BYTE IsSessionIdle()
{
    LockListeners();
    BYTE bIdle = 0;
    if (GSessionEvent != 1 && GSessionEvent != 3 && GSessionEvent != 5)
        bIdle = 1;
    UnlockListeners();
    return bIdle;
}

// SetLocalHost: stores whether this player hosts the match. The name is invented.
static __forceinline void SetLocalHost(BYTE bHost)
{
    if (GUnk_111f55a8) {
        GetLocalInformation()->unk_8c = bHost;
        GUnk_111f55cc = 1;
        if (GetLocalInformation()->IsADuplicationMaster())
            GetLocalInformation()->Update();
        else
            GetLocalInformation()->Refresh();
    }
}

// IsInSession (0x5b8a0): whether this station is in a session. The name is invented.
UBOOL IsInSession()
{
    return IsInAnyState();
}

// SetSessionNumber (0x5b910): stores a number under the lock of the session. The name is invented.
void SetSessionNumber(INT Value)
{
    if (GUnk_111f55f0) {
        EnterCriticalSection(&GUnk_111f555c);
        GUnk_111f55ec = Value;
        LeaveCriticalSection(&GUnk_111f555c);
    } else {
        GUnk_111f55ec = Value;
    }
}

// SetSessionRequest (0x5cac0): stores whether the session is ready. The name is invented.
void SetSessionReady(UBOOL bReady)
{
    GUnk_111f55cc = bReady;
    GSessionRequestKind = 0;
}

// IsCoopSessionRunning (0x5d1c0): whether the network library works. The name is invented.
UBOOL IsCoopSessionRunning()
{
    if (GUnk_111f559c && ((NetZCoreView *)GUnk_111f559c)->bStarted)
        return 1;
    return 0;
}

// TellListeners (0x5d1e0): gives the listeners the last event of the session. The name is invented.
void TellListeners()
{
    LockListeners();
    for (INT i = 0; i < GSessionListeners.Num(); i++)
        GSessionListeners(i)->OnSessionEvent(GSessionEvent);
    UnlockListeners();
}

// GetMatchSettings (0x5d700): copies the settings of the match that runs. The name is invented.
UBOOL GetMatchSettings(FMatchSettings *Settings)
{
    if (!IsInAnyState())
        return 0;
    Quazal::SessionDescription *Description = Quazal::CurrentSessionDescription::Get();
    if (!Description)
        return 0;
    EnterCriticalSection(&GSettingsLock);
    UBOOL bRead = ReadMatchSettings(Description, Settings);
    LeaveCriticalSection(&GSettingsLock);
    return bRead;
}

// EndSessionCall (0x5d770): gives up the call to the session, and waits for it before. The name is
// invented.
void EndSessionCall(UBOOL bWait)
{
    if (GSessionCall) {
        if (bWait && GSessionCall->GetState() == Quazal::CallContext::CallInProgress)
            GSessionCall->Wait(Quazal::CallContext::FOREVER);
        delete GSessionCall;
        GSessionCall = 0;
    }
}

// ForgetSession (0x5d7d0): sets the settings of the match that was asked for back. The name is
// invented.
void ForgetSession()
{
    GRequestedSettings.Reset();
    GUnk_111f55cc = 0;
}

// SetSessionEvent (0x5ecc0): stores what happens to the session and tells the listeners. The name
// is invented.
void SetSessionEvent(INT Event, INT Error)
{
    BYTE bChanged = 0;
    LockListeners();
    if (GSessionEvent != Event)
        bChanged = 1;
    GSessionEvent = Event;
    UnlockListeners();
    if (bChanged && !Error)
        TellListeners();
    GSessionError = Error;
}

// SetListenerLock (0x5b6b0): makes the lock of the listeners or gives it up. The name is invented.
void SetListenerLock(UBOOL bWanted)
{
    if (bWanted && !InterlockedExchange(&GListenerLockReady, GListenerLockReady)) {
        InitializeCriticalSection(&GListenerLock);
        InterlockedExchange(&GListenerLockReady, 1);
    } else if (InterlockedExchange(&GListenerLockReady, GListenerLockReady)) {
        DeleteCriticalSection(&GListenerLock);
        InterlockedExchange(&GListenerLockReady, 0);
    }
}

// GetPlayerNumber (0x5ba60): which of the two players this station is. The name is invented.
BYTE GetPlayerNumber()
{
    if (GCoopGame)
        return GetNetZEngine()->PlayerNumber;
    return 0;
}

// SendCoopMessage (0x5e000): sends a message with its data to the other station. The name is
// invented.
void SendCoopMessage(INT Message, void *Data)
{
    CoopGameEvent Event;

    EnterCriticalSection(&GCoopMessageLock);
    if (GUnk_111f5554 && !GUnk_111f5590) {
        for (INT i = 0; i < GCoopStreams.Num(); i++) {
            if (!GCoopStreams(i)->IsADuplicationMaster())
                continue;
            switch (Message) {
            case 1:
                if (GUnk_111f5604 ||
                    GFrameTime <= GetNetZEngine()->Client->Viewports(0)->Actor->unk_39c)
                    continue;
                check(Data);
                *(_WORD *)Data = GetPlayerNumber();
                break;
            }
            Event.m_kind = Message;
            if (Data)
                memcpy(Event.m_data, Data, GCoopMessageSizes[Message]);
            GCoopStreams(i)->Send(Event);
        }
    }
    LeaveCriticalSection(&GCoopMessageLock);
}

// SendToOwnPlayer -- hands a sound to what sends for the player of this station. It gives 0 when
// there is none. The name is invented.
static __forceinline UBOOL SendToOwnPlayer(const CoopSoundEvent &Event)
{
    NetZPlayerView *Player = GetNetZEngine()->Client->Viewports(0)->Players->GetPlayer(0);
    if (!Player)
        return 0;
    if (!Player->Input)
        return 0;
    Player->Input->Send(Event);
    return 1;
}

// SendSoundEvent (0x5e130): tells the other station about a sound. The name is invented.
UBOOL SendSoundEvent(INT Sound)
{
    NetZEngineView *Engine = GetNetZEngine();
    if (Engine && Engine->Level) {
        if (Engine->PlayerNumber == 1 && !(GCoopFlags & 4)) {
            if (GCoopInputs.Num() <= 0 || GUnk_111f5590)
                return 0;
            CoopSoundEvent Event;
            Event.m_value = Sound;
            if (!SendToOwnPlayer(Event))
                return 0;
        }
        return 1;
    }
    return 0;
}

// PauseCoopGame (0x5e450): tells the other station to stop or to go on. The name is invented.
UBOOL PauseCoopGame(UBOOL bPause)
{
    FPauseMessage Message;
    Message.bPause = bPause;
    Message.unk_c = 0;
    Message.Number = GetPlayerNumber();
    SendCoopMessage(3, &Message);
    return 1;
}

// JoinFoundSession (0x5ed40): joins a session by its description. The name is invented.
UBOOL JoinFoundSession(INT Unknown1, INT Unknown2)
{
    GUnk_111f55f8 = 0;
    Quazal::SessionDescription Description;
    if (Unk_10d829b0(Unknown1, &Description, Unknown2)) {
        if (Unk_10d82d60(&Description)) {
            GUnk_111f55d0 = 1;
            if (GetNetZEngine()->unk_slot_54())
                ForgetSession();
            ReadMatchSettings(&Description, &GRequestedSettings);
            return 1;
        }
        TraceLastError();
    }
    return 0;
}

// HostSessionAt (0x5ee50): opens a session at the address of the settings. The name is invented.
UBOOL HostSessionAt(const FMatchSettings *Settings)
{
    GUnk_111f55f8 = 0;
    UBOOL bCanStart = Settings->bOnline == GOnlineSession && IsSessionIdle();
    if (!bCanStart)
        return 0;
    Quazal::StationURL Url;
    Url.SetAddress(Settings->Address);
    Url.SetPort(Settings->Port);
    bool bJoined = Unk_10d82c60(&Url);
    if (bJoined) {
        if (GetNetZEngine()->unk_slot_54())
            ForgetSession();
        GRequestedSettings = *Settings;
        GUnk_111f55d0 = 1;
    } else {
        TraceLastError();
    }
    return bJoined;
}

// OnSessionJoined (0x5efe0): makes this station the second player. The name is invented.
void OnSessionJoined()
{
    if (IsInAnyState()) {
        GUnk_111f55d0 = 1;
        SetSessionNumber(0);
        GetNetZEngine()->PlayerNumber = 2;
        SetLocalHost(0);
        InterlockedExchange(&GUnk_111f5598, 0);
    }
    LockListeners();
    GSessionEvent = 4;
    UnlockListeners();
    GSessionError = 1;
}

// StartCoopGame (0x5f180): starts the steps of both stations. The name is invented.
UBOOL StartCoopGame()
{
    Quazal::MessageSink::GetInstance()->Unk_10d98740();
    GCoopSteps->Unk_10df22a0(200);
    GCoopSteps->Unk_10df2260(50);
    GCoopSteps->Unk_10df22e0(35);
    GCoopSteps->Unk_10df22c0(30);
    GCoopSteps->Unk_10df21d0(1);
    bool bStarted = GCoopSteps->StartNow();
    Quazal::SleepFor(10);
    if (bStarted)
        GCoopSteps->StepTime.Set(Quazal::Time(0));
    appSetTickSource(GetCoopTime);
    GUnk_111f55cc = 0;
    GSessionRequestKind = 0;
    return bStarted;
}

// GetHostMatch (0x5f240): reads where the match is in the online service. The name is invented.
UBOOL GetHostMatch(INT *LobbyServerID, INT *LobbyID, INT *RoomID)
{
    FMatchSettings Settings;
    if (GetMatchSettings(&Settings)) {
        if (LobbyServerID)
            *LobbyServerID = Settings.LobbyServerID;
        if (LobbyID)
            *LobbyID = Settings.LobbyID;
        if (RoomID)
            *RoomID = Settings.RoomID;
        return 1;
    }
    return 0;
}

// JoinSession (0x5fee0): joins the session at the address of the settings. The name is invented.
UBOOL JoinSession(const FMatchSettings *Settings)
{
    GUnk_111f55f8 = 0;
    UBOOL bCanStart = Settings->bOnline == GOnlineSession && IsSessionIdle();
    if (!bCanStart)
        return 0;
    Unk_1095f100(1);
    Quazal::StationURL Url;
    Url.SetAddress(Settings->Address);
    Url.SetPort(Settings->Port);
    SetSessionEvent(3, 0);
    bool bJoined = Unk_10d82ce0(GSessionCall, &Url);
    if (bJoined) {
        if (GetNetZEngine()->unk_slot_54())
            ForgetSession();
        GRequestedSettings = *Settings;
    } else {
        TraceLastError();
    }
    return bJoined;
}

// RemoveSessionListeners (0x60a60): forgets everybody who listens to the session. The name is
// invented.
void RemoveSessionListeners()
{
    if (IsCoopSessionRunning()) {
        LockListeners();
        if (GSessionListeners.Num())
            GSessionListeners.Empty();
        UnlockListeners();
    }
}

// HostSession (0x60af0): opens a session with the settings. The name is invented.
UBOOL HostSession(const FMatchSettings *Settings)
{
    UBOOL bCanStart = IsSessionIdle() && WriteMatchSettings(Settings);
    if (!bCanStart)
        return 0;
    bool bHosted = Unk_10d825e0(Settings->Name, 1);
    SetSessionNumber(0);
    GetNetZEngine()->PlayerNumber = 1;
    SetLocalHost(1);
    InterlockedExchange(&GUnk_111f5598, 0);
    if (bHosted) {
        GetLocalInformation()->bReady = 0;
        GetLocalInformation()->Update();
        GUnk_111f55d0 = 1;
        GUnk_111f55f8 = 1;
    } else {
        TraceLastError();
    }
    return bHosted;
}

// SetMatchSettings (0x60ca0): gives the session new settings. The name is invented.
UBOOL SetMatchSettings(const FMatchSettings *Settings)
{
    if (!IsInAnyState())
        return 0;
    EnterCriticalSection(&GSettingsLock);
    UBOOL bSet = WriteMatchSettings(Settings);
    if (bSet) {
        bool bJoined = Quazal::CurrentSessionDescription::Get()->Join();
        if (!bJoined)
            TraceLastError();
        bSet = bJoined;
    }
    LeaveCriticalSection(&GSettingsLock);
    return bSet;
}

// ClearSessionList (0x60d80): forgets the sessions that were found. The name is invented.
UBOOL ClearSessionList()
{
    LockListeners();
    for (INT i = 0; i < GFoundSessions.Num(); i++)
        GMalloc->Free(GFoundSessions(i));
    GFoundSessions.Empty();
    UnlockListeners();
    SetSessionEvent(0, 0);
    return 1;
}

// OnPlayerAdded (0x60e80): tells the listeners about a new player. The name is invented.
void OnPlayerAdded(Quazal::PlayerInformation *Information)
{
    if (Information && GUnk_111f55a8 && Information != GUnk_111f55a8) {
        if (IsInFirstState()) {
            FMatchSettings Settings;
            GetMatchSettings(&Settings);
            Settings.NumPlayers++;
            SetMatchSettings(&Settings);
        }
        FSessionPlayer Player;
        GetPlayer(Information, &Player);
        for (INT i = 0; i < GSessionListeners.Num(); i++)
            GSessionListeners(i)->OnPlayerAdded((INT)&Player);
    }
}

// OnPlayerRemoved (0x60f60): tells the listeners that a player has left. The name is invented.
void OnPlayerRemoved(Quazal::PlayerInformation *Information)
{
    if (GUnk_111f5554)
        GetNetZEngine()->SetOnlineGame(0);
    else
        SetSessionNumber(1);
    if (Information && GUnk_111f55a8) {
        if (IsOnlineServiceActive() && IsInFirstState()) {
            FPlayerKey Key;
            Information->GetKey(&Key);
            Unk_10aa4930(&Key);
        }
        if (Information != GUnk_111f55a8) {
            FMatchSettings Settings;
            GetMatchSettings(&Settings);
            Settings.NumPlayers = 1;
            SetMatchSettings(&Settings);
            FSessionPlayer Player;
            GetPlayer(Information, &Player);
            for (INT i = 0; i < GSessionListeners.Num(); i++)
                GSessionListeners(i)->OnPlayerRemoved((INT)&Player);
            if (IsInAnyState() && GCoopSteps && GCoopSteps->State == 3)
                InterlockedExchange(&GUnk_111f5598, 1);
        }
    }
}

// EndCoopStreams (0x610f0): gives up the objects that send the steps. The name is invented.
UBOOL EndCoopStreams()
{
    INT i;
    for (i = 0; i < GCoopStreams.Num(); i++) {
        if (GCoopStreams(i))
            GCoopSteps->RemoveObject(GCoopStreams(i), 2000);
    }
    GCoopStreams.Empty();
    for (i = 0; i < GCoopInputs.Num(); i++)
        GCoopSteps->RemoveObject(GCoopInputs(i), 2000);
    GCoopInputs.Empty();
    if (GUnk_111f5554 && GetNetZEngine()->Client && GetNetZEngine()->Client->Viewports(0)) {
        for (i = 0; i < GetNetZEngine()->Client->Viewports(0)->Players->GetCount(); i++) {
            NetZPlayerView *Player = GetNetZEngine()->Client->Viewports(0)->Players->GetPlayer(i);
            if (Player)
                Player->unk_slot_35(0);
        }
    }
    return 1;
}

// SetHostMatch (0x61400): stores where the match is in the online service. The name is invented.
void SetHostMatch(INT LobbyServerID, INT LobbyID, INT RoomID)
{
    FMatchSettings Settings;
    if (GetMatchSettings(&Settings)) {
        Settings.LobbyServerID = LobbyServerID;
        Settings.LobbyID = LobbyID;
        Settings.RoomID = RoomID;
        SetMatchSettings(&Settings);
    }
}

// EndCoopSession (0x61220): ends the session, and with bEverything the network library too. The
// name is invented.
void EndCoopSession(UBOOL bEverything)
{
    if (bEverything)
        RemoveSessionListeners();
    if (GUnk_111f55a8 && GUnk_111f55d0)
        GetLocalInformation()->RemoveAsMaster();
    GUnk_111f55a8 = 0;
    GUnk_111f55d0 = 0;
    GUnk_111f55cc = 0;
    GOnlineSession = 0;
    if (GChatMessages) {
        GChatMessages->RemoveAsMaster();
        GChatMessages = 0;
    }
    if (GBindings) {
        GBindings->RemoveAsMaster();
        GBindings = 0;
    }
    EndSessionCall(1);
    LockListeners();
    GSessionAddresses.clear();
    UnlockListeners();
    GSessionEvent = 0;
    GSessionError = 0;
    ClearSessionList();
    if (IsInFirstState())
        GUnk_111f55b4 = 0;
    SetListenerLock(0);
    EndCoopStreams();
    appClearRandomSource();
    if (GNetwork) {
        delete GNetwork;
        GNetwork = 0;
    }
    if (GUnk_111f559c) {
        Quazal::CallContext Call;
        ((Quazal::ObjectStoreView *)GUnk_111f559c)->Stop(&Call);
        Call.Wait(Quazal::CallContext::FOREVER);
        delete (Quazal::ObjectStoreView *)GUnk_111f559c;
        GUnk_111f559c = 0;
    }
    if (bEverything && GUnk_111f55c8) {
        delete GUnk_111f55c8;
        GUnk_111f55c8 = 0;
    }
    GCoopFlags = 0;
}

// FindSessions (0x620c0): looks for sessions in the network for a second. The name is invented.
UBOOL FindSessions()
{
    if (!IsSessionIdle())
        return 0;
    Unk_1095f100(0);
    LockListeners();
    GSessionAddresses.clear();
    SetSessionEvent(1, 0);
    bool bFound = Unk_10d81f70(GSessionCall, &GSessionAddresses, 1, 1000);
    if (!bFound) {
        ClearSessionList();
        SetSessionEvent(2, 1);
    }
    UnlockListeners();
    return bFound;
}

// GetFoundSessions (0x621c0): adds the sessions that were found to an array. The name is invented.
UBOOL GetFoundSessions(TArray<FMatchSettings *> &Sessions)
{
    LockListeners();
    for (INT i = 0; i < GFoundSessions.Num(); i++)
        Sessions.AddItem(GFoundSessions(i));
    UnlockListeners();
    return 1;
}

// OnSessionsFound (0x62280): reads the settings of the sessions that were found. The name is
// invented.
void OnSessionsFound()
{
    ClearSessionList();
    LockListeners();
    SessionList::iterator It;
    for (It = GSessionAddresses.begin(); It != GSessionAddresses.end(); ++It) {
        Quazal::SessionDescription Description(*It);
        TCHAR Text[128];
        if (Description.GetAttribute(L"SessionOnline", Text, 128))
            appStrcmp(Text, L"0");
        FMatchSettings *Settings = new(L"new") FMatchSettings;
        if (Settings) {
            check(Settings);
            check(Settings);
            ReadMatchSettings(&*It, Settings);
            check(Settings);
            GFoundSessions.AddItem(Settings);
        }
    }
    UnlockListeners();
    SetSessionEvent(2, 1);
}

// StopCoopGame (0x624d0): stops the steps, and waits until the other station has heard of it. The
// name is invented.
UBOOL StopCoopGame()
{
    appRestoreTickSource();
    if (!GCoopSteps)
        return 0;
    switch (GCoopSteps->State) {
    case 6:
        EndCoopSession(1);
        break;
    case 3:
        if (GCoopSteps->CanStop()) {
            while (GCoopSteps->StopNow() != 6)
                Quazal::SleepFor(10);
            EndCoopStreams();
            while (GCoopSteps->State) {
                if (!GCoopSteps->IsStopped()) {
                    Quazal::SleepFor(10);
                    if (Quazal::Scheduler::GetInstance())
                        Quazal::Scheduler::GetInstance()->Dispatch(0xffffffff, true);
                }
            }
        }
        break;
    }
    GCoopFlags &= ~1;
    GCoopSteps = 0;
    return 1;
}

// SetSessionListener (0x61f00): adds an object that hears of the session. The name is invented.
void SetSessionListener(CSessionListener *Listener)
{
    if (IsCoopSessionRunning()) {
        LockListeners();
        INT Index = 0;
        if (!GSessionListeners.FindItem(Listener, Index))
            GSessionListeners.AddItem(Listener);
        UnlockListeners();
    }
}

// RemoveSessionListener (0x61f90): takes an object that hears of the session away. The name is
// invented.
void RemoveSessionListener(CSessionListener *Listener)
{
    if (IsCoopSessionRunning()) {
        LockListeners();
        INT Index = 0;
        if (GSessionListeners.FindItem(Listener, Index))
            GSessionListeners.RemoveItem(Listener);
        UnlockListeners();
    }
}

// SetHostAddress (0x62020): stores the address of this station in the description of the session.
// The name is invented.
UBOOL SetHostAddress(const char *Address, const _WORD *Port)
{
    if (!Quazal::CurrentSessionDescription::Get())
        return 0;
    Quazal::StationURL Url;
    Url.SetAddress(Address);
    Url.SetPort(Port ? *Port : Quazal::RootTransport::GetInstance()->GetWellKnownPort());
    Quazal::CurrentSessionDescription::Get()->SetHostUrl(Url.GetText());
    return 1;
}

// IsTransportOpen (0x62660): whether the network library listens. The name is invented.
UBOOL GetTransportState()
{
    if (IsCoopSessionRunning())
        return ((Quazal::TransportView *)Quazal::RootTransport::GetTransport())->unk_slot_11();
    return 0;
}

// StartNetwork (0x626a0): opens the port of the network library. The name is invented.
void StartNetwork()
{
    if (!GUnk_111f55f4 && IsCoopSessionRunning()) {
        GUnk_111f55f4 = Quazal::RootTransport::GetTransport()->Open(
            Quazal::RootTransport::GetInstance()->GetWellKnownPort(), 0, true, 0);
        if (GUnk_111f55f4)
            Quazal::NetworkUse::Start();
    }
}

// StopNetwork (0x62720): closes the port of the network library. The name is invented.
void StopNetwork()
{
    if (GUnk_111f55f4 && IsCoopSessionRunning()) {
        if (((Quazal::TransportView *)Quazal::RootTransport::GetTransport())->unk_slot_7()) {
            GUnk_111f55f4 = 0;
            Quazal::NetworkUse::Stop();
        }
    }
}
