// versus_gameservice_events.cpp -- what UGameServiceSubsystem reports to its script listener
#include "versus_gameservice.h"
#include "versus_travel_globals.h"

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

// The array and string members of a script class: the class object supplies their values.
template<class T> class TArrayNoInit : public TArray<T> {
};
class FStringNoInit : public FString {
};
#include "versus_sxbox_live_ref.h"

inline void USXBoxLiveRef::eventLogonEvent(BYTE EventType)
{
    USXBoxLiveRef_eventEvent_Parms Parms;
    Parms.EventType = EventType;
    ProcessEvent(FindFunctionChecked(NAME_LogonEvent, 0), &Parms, 0);
}

inline void USXBoxLiveRef::eventMatchEvent(BYTE EventType)
{
    USXBoxLiveRef_eventEvent_Parms Parms;
    Parms.EventType = EventType;
    ProcessEvent(FindFunctionChecked(NAME_MatchEvent, 0), &Parms, 0);
}

inline void USXBoxLiveRef::eventFriendEvent(BYTE EventType)
{
    USXBoxLiveRef_eventEvent_Parms Parms;
    Parms.EventType = EventType;
    ProcessEvent(FindFunctionChecked(NAME_FriendEvent, 0), &Parms, 0);
}

inline void USXBoxLiveRef::eventStatEvent(BYTE EventType)
{
    USXBoxLiveRef_eventEvent_Parms Parms;
    Parms.EventType = EventType;
    ProcessEvent(FindFunctionChecked(NAME_StatEvent, 0), &Parms, 0);
}

inline UBOOL USXBoxLiveRef::delegateOnOnLineEvent(BYTE EventType)
{
    USXBoxLiveRef_delegateEvent_Parms Parms;
    Parms.EventType = EventType;
    Parms.ReturnValue = 0;
    ProcessDelegate(NAME_OnOnLineEvent, &__OnOnLineEvent__Delegate, &Parms, 0);
    return Parms.ReturnValue;
}

inline UBOOL USXBoxLiveRef::delegateOnCDKeyEvent(BYTE EventType)
{
    USXBoxLiveRef_delegateEvent_Parms Parms;
    Parms.EventType = EventType;
    Parms.ReturnValue = 0;
    ProcessDelegate(NAME_OnCDKeyEvent, &__OnCDKeyEvent__Delegate, &Parms, 0);
    return Parms.ReturnValue;
}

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
