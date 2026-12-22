// versus_gameservice_events.cpp -- what UGameServiceSubsystem reports to its script listener
#include "versus_gameservice.h"

// Indices of the engine's hard-coded names
enum {
    NAME_ErrorEventLAN = 5137,
    NAME_LogonEvent    = 12006,
    NAME_MatchEvent    = 12007,
    NAME_FriendEvent   = 12008,
    NAME_StatEvent     = 12012,
    NAME_OnOnLineEvent = 545522,
    NAME_OnCDKeyEvent  = 638597,
    NAME_OnlineKickAck = 1209711
};

// The parameters of the listener's events and delegates
struct USXBoxLiveRef_eventEvent_Parms {
    BYTE EventType;
};

struct USXBoxLiveRef_delegateEvent_Parms {
    BYTE  EventType;
    UBOOL ReturnValue;
};

struct USXBoxLiveRef_eventOnlineKickAck_Parms {
    UBOOL   _ban;
    FString _playerName;
};

struct FScriptDelegate {
    INT unk_0;
    INT unk_4;
};

// SBase.SXBoxLiveRef
class USXBoxLiveRef : public UObject {
public:
    BYTE            unk_28[0x40];
    FScriptDelegate __OnOnLineEvent__Delegate;
    BYTE            unk_70[0x40];
    FScriptDelegate __OnCDKeyEvent__Delegate;

    static UClass PrivateStaticClass;

    void eventLogonEvent(BYTE EventType)
    {
        USXBoxLiveRef_eventEvent_Parms Parms;
        Parms.EventType = EventType;
        ProcessEvent(FindFunctionChecked(NAME_LogonEvent, 0), &Parms, 0);
    }
    void eventMatchEvent(BYTE EventType)
    {
        USXBoxLiveRef_eventEvent_Parms Parms;
        Parms.EventType = EventType;
        ProcessEvent(FindFunctionChecked(NAME_MatchEvent, 0), &Parms, 0);
    }
    void eventFriendEvent(BYTE EventType)
    {
        USXBoxLiveRef_eventEvent_Parms Parms;
        Parms.EventType = EventType;
        ProcessEvent(FindFunctionChecked(NAME_FriendEvent, 0), &Parms, 0);
    }
    void eventStatEvent(BYTE EventType)
    {
        USXBoxLiveRef_eventEvent_Parms Parms;
        Parms.EventType = EventType;
        ProcessEvent(FindFunctionChecked(NAME_StatEvent, 0), &Parms, 0);
    }
    UBOOL delegateOnOnLineEvent(BYTE EventType)
    {
        USXBoxLiveRef_delegateEvent_Parms Parms;
        Parms.EventType = EventType;
        Parms.ReturnValue = 0;
        ProcessDelegate(NAME_OnOnLineEvent, &__OnOnLineEvent__Delegate, &Parms, 0);
        return Parms.ReturnValue;
    }
    UBOOL delegateOnCDKeyEvent(BYTE EventType)
    {
        USXBoxLiveRef_delegateEvent_Parms Parms;
        Parms.EventType = EventType;
        Parms.ReturnValue = 0;
        ProcessDelegate(NAME_OnCDKeyEvent, &__OnCDKeyEvent__Delegate, &Parms, 0);
        return Parms.ReturnValue;
    }
    void eventOnlineKickAck(UBOOL _ban, const FString &_playerName);
};

// Engine's object that shows travel errors; its class is not known beyond this event.
class UTravelNotify : public UObject {
public:
    void eventErrorEventLAN(BYTE EventType)
    {
        USXBoxLiveRef_eventEvent_Parms Parms;
        Parms.EventType = EventType;
        ProcessEvent(FindFunctionChecked(NAME_ErrorEventLAN, 0), &Parms, 0);
    }
};
extern UTravelNotify *GTravelNotifyObject;

// USXBoxLiveRef::eventOnlineKickAck
void USXBoxLiveRef::eventOnlineKickAck(UBOOL _ban, const FString &_playerName)
{
    USXBoxLiveRef_eventOnlineKickAck_Parms Parms;
    Parms._ban = _ban;
    Parms._playerName = _playerName;
    ProcessEvent(FindFunctionChecked(NAME_OnlineKickAck, 0), &Parms, 0);
}

// UGameServiceSubsystem::NotifyLogonEvent
void UGameServiceSubsystem::NotifyLogonEvent(INT Event)
{
    if (Listener) {
        Cast<USXBoxLiveRef>(Listener)->eventLogonEvent(Event);
    } else if (Event == 9) {
        UTravelNotify *Notify = GTravelNotifyObject;
        Notify->eventErrorEventLAN(12);
    }
}

// UGameServiceSubsystem::NotifyMatchEvent
void UGameServiceSubsystem::NotifyMatchEvent(BYTE Event)
{
    if (Listener)
        Cast<USXBoxLiveRef>(Listener)->eventMatchEvent(Event);
}

// UGameServiceSubsystem::NotifyFriendEvent
void UGameServiceSubsystem::NotifyFriendEvent(BYTE Event)
{
    if (Listener)
        Cast<USXBoxLiveRef>(Listener)->eventFriendEvent(Event);
}

// UGameServiceSubsystem::NotifyStatEvent
void UGameServiceSubsystem::NotifyStatEvent(BYTE Event)
{
    if (Listener)
        Cast<USXBoxLiveRef>(Listener)->eventStatEvent(Event);
}

// UGameServiceSubsystem::NotifyOnLineEvent
void UGameServiceSubsystem::NotifyOnLineEvent(BYTE Event)
{
    if (Listener)
        Cast<USXBoxLiveRef>(Listener)->delegateOnOnLineEvent(Event);
}

// UGameServiceSubsystem::NotifyCDKeyEvent
void UGameServiceSubsystem::NotifyCDKeyEvent(BYTE Event)
{
    if (Listener)
        Cast<USXBoxLiveRef>(Listener)->delegateOnCDKeyEvent(Event);
}

// UGameServiceSubsystem::NotifyKickAck
void UGameServiceSubsystem::NotifyKickAck(BYTE bBan, const ANSICHAR *Name)
{
    if (Listener) {
        FString PlayerName(Name);
        Cast<USXBoxLiveRef>(Listener)->eventOnlineKickAck(bBan, PlayerName);
    }
}

// Scaffolding for the link, not part of the unit.
void (UGameServiceSubsystem::*GDriver_KickAck)(BYTE, const ANSICHAR *) =
    &UGameServiceSubsystem::NotifyKickAck;
void Driver_Events(UGameServiceSubsystem *Service, INT A, BYTE B)
{
    Service->NotifyLogonEvent(A);
    Service->NotifyMatchEvent(B);
    Service->NotifyFriendEvent(B);
    Service->NotifyStatEvent(B);
    Service->NotifyOnLineEvent(B);
    Service->NotifyCDKeyEvent(B);
}
void Driver_EventsAgain(UGameServiceSubsystem *Service, INT A, BYTE B)
{
    Service->NotifyCDKeyEvent(B);
    Service->NotifyOnLineEvent(B);
    Service->NotifyStatEvent(B);
    Service->NotifyFriendEvent(B);
    Service->NotifyMatchEvent(B);
    Service->NotifyLogonEvent(A);
    (Service->*GDriver_KickAck)(B, "");
}
