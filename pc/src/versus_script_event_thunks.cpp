// versus_script_event_thunks.cpp -- script event thunks whose owning classes are not identified.
#include "versus_pawn_action_events.h"

// Each thunk passes one hardcoded event name to UObject::FindFunctionChecked and dispatches
// the result through UObject::ProcessEvent. The event names come from those name constants.
// The class that owns each event is not identified, so every event sits on a placeholder
// type named after its retail address. guess: each single four-byte parameter is an INT.
class UnkType_109e7030 : public UObject {
public:
    void eventRenderTexture(INT param_1);
};

struct UnkType_109e7030_eventRenderTexture_Parms {
    INT param_1;
};

class UnkType_10a312e0 : public UObject {
public:
    void eventMonitoredPawnAlert();
};

class UnkType_10a31350 : public UObject {
public:
    void eventPlayerSeesMe(INT param_1);
};

struct UnkType_10a31350_eventPlayerSeesMe_Parms {
    INT param_1;
};

class UnkType_10a63a80 : public UObject {
public:
    void eventAlignThumb();
};

class UnkType_10a82180 : public UObject {
public:
    void eventClosed();
};

class UnkType_10a821a0 : public UObject {
public:
    void eventAccepted();
};

class UnkType_10a94770 : public UObject {
public:
    void eventDetectedPawnInLaser();
};

class UnkType_10a9a210 : public UObject {
public:
    void eventDetectedSPlayerController(INT param_1);
};

struct UnkType_10a9a210_eventDetectedSPlayerController_Parms {
    INT param_1;
};

class UnkType_10aa2c40 : public UObject {
public:
    void eventRemoveActorInList(INT param_1);
};

struct UnkType_10aa2c40_eventRemoveActorInList_Parms {
    INT param_1;
};

class UnkType_10aa2cc0 : public UObject {
public:
    void eventHitBySpyBullet(INT param_1);
};

struct UnkType_10aa2cc0_eventHitBySpyBullet_Parms {
    INT param_1;
};

class UnkType_10aa2ed0 : public UObject {
public:
    void eventAddMessageOnHud(INT param_1);
};

struct UnkType_10aa2ed0_eventAddMessageOnHud_Parms {
    INT param_1;
};

class UnkType_10ab26f0 : public UObject {
public:
    void eventPlayerAreReady(INT param_1);
};

struct UnkType_10ab26f0_eventPlayerAreReady_Parms {
    INT param_1;
};

class UnkType_10ab2840 : public UObject {
public:
    void eventSendZipPToServer();
};

class UnkType_10ab2be0 : public UObject {
public:
    void eventReinitPawnBecauseOfDivergences();
};

class UnkType_10ab2c00 : public UObject {
public:
    void eventHandOverHand();
};

class UnkType_10ab2c20 : public UObject {
public:
    void eventFeetLedge();
};

class UnkType_10ab2c40 : public UObject {
public:
    void eventTopLadder();
};

class UnkType_10ab2c60 : public UObject {
public:
    void eventTopPipe(INT param_1);
};

struct UnkType_10ab2c60_eventTopPipe_Parms {
    INT param_1;
};

class UnkType_10ab2c90 : public UObject {
public:
    void eventNarrowLadder();
};

class UnkType_10ab2dd0 : public UObject {
public:
    void eventLedge();
};

class UnkType_10ab2df0 : public UObject {
public:
    void eventWaistLedge(INT param_1);
};

struct UnkType_10ab2df0_eventWaistLedge_Parms {
    INT param_1;
};

class UnkType_10ab2e20 : public UObject {
public:
    void eventAutoFeetLedge();
};

class UnkType_10ab5820 : public UObject {
public:
    void eventDetectedPawn(INT param_1);
};

struct UnkType_10ab5820_eventDetectedPawn_Parms {
    INT param_1;
};

class UnkType_10ab9a70 : public UObject {
public:
    void eventReplicateMate(INT param_1);
};

struct UnkType_10ab9a70_eventReplicateMate_Parms {
    INT param_1;
};

class UnkType_10abd980 : public UObject {
public:
    void eventRemoveFromHud();
};

class UnkType_10abd9a0 : public UObject {
public:
    void eventAddOnHud();
};

class UnkType_10abd9c0 : public UObject {
public:
    void eventChangePresenceDetected(INT param_1);
};

struct UnkType_10abd9c0_eventChangePresenceDetected_Parms {
    INT param_1;
};

class UnkType_10ac03e0 : public UObject {
public:
    void eventDoBroadcastLocalizedMessage(INT param_1);
};

struct UnkType_10ac03e0_eventDoBroadcastLocalizedMessage_Parms {
    INT param_1;
};

class UnkType_10afb540 : public UObject {
public:
    void eventStopHudShutDown();
};

// RenderTexture
void UnkType_109e7030::eventRenderTexture(INT param_1)
{
    UnkType_109e7030_eventRenderTexture_Parms Parms;
    Parms.param_1 = param_1;
    ProcessEvent(FindFunctionChecked(NAME_RenderTexture, 0), &Parms, 0);
}

// MonitoredPawnAlert
void UnkType_10a312e0::eventMonitoredPawnAlert()
{
    ProcessEvent(FindFunctionChecked(NAME_MonitoredPawnAlert, 0), 0, 0);
}

// PlayerSeesMe
void UnkType_10a31350::eventPlayerSeesMe(INT param_1)
{
    UnkType_10a31350_eventPlayerSeesMe_Parms Parms;
    Parms.param_1 = param_1;
    ProcessEvent(FindFunctionChecked(NAME_PlayerSeesMe, 0), &Parms, 0);
}

// AlignThumb
void UnkType_10a63a80::eventAlignThumb()
{
    ProcessEvent(FindFunctionChecked(NAME_AlignThumb, 0), 0, 0);
}

// Closed
void UnkType_10a82180::eventClosed()
{
    ProcessEvent(FindFunctionChecked(NAME_Closed, 0), 0, 0);
}

// Accepted
void UnkType_10a821a0::eventAccepted()
{
    ProcessEvent(FindFunctionChecked(NAME_Accepted, 0), 0, 0);
}

// DetectedPawnInLaser
void UnkType_10a94770::eventDetectedPawnInLaser()
{
    ProcessEvent(FindFunctionChecked(NAME_DetectedPawnInLaser, 0), 0, 0);
}

// DetectedSPlayerController
void UnkType_10a9a210::eventDetectedSPlayerController(INT param_1)
{
    UnkType_10a9a210_eventDetectedSPlayerController_Parms Parms;
    Parms.param_1 = param_1;
    ProcessEvent(FindFunctionChecked(NAME_DetectedSPlayerController, 0), &Parms, 0);
}

// RemoveActorInList
void UnkType_10aa2c40::eventRemoveActorInList(INT param_1)
{
    UnkType_10aa2c40_eventRemoveActorInList_Parms Parms;
    Parms.param_1 = param_1;
    ProcessEvent(FindFunctionChecked(NAME_RemoveActorInList, 0), &Parms, 0);
}

// HitBySpyBullet
void UnkType_10aa2cc0::eventHitBySpyBullet(INT param_1)
{
    UnkType_10aa2cc0_eventHitBySpyBullet_Parms Parms;
    Parms.param_1 = param_1;
    ProcessEvent(FindFunctionChecked(NAME_HitBySpyBullet, 0), &Parms, 0);
}

// AddMessageOnHud
void UnkType_10aa2ed0::eventAddMessageOnHud(INT param_1)
{
    UnkType_10aa2ed0_eventAddMessageOnHud_Parms Parms;
    Parms.param_1 = param_1;
    ProcessEvent(FindFunctionChecked(NAME_AddMessageOnHud, 0), &Parms, 0);
}

// PlayerAreReady
void UnkType_10ab26f0::eventPlayerAreReady(INT param_1)
{
    UnkType_10ab26f0_eventPlayerAreReady_Parms Parms;
    Parms.param_1 = param_1;
    ProcessEvent(FindFunctionChecked(NAME_PlayerAreReady, 0), &Parms, 0);
}

// SendZipPToServer
void UnkType_10ab2840::eventSendZipPToServer()
{
    ProcessEvent(FindFunctionChecked(NAME_SendZipPToServer, 0), 0, 0);
}

// ReinitPawnBecauseOfDivergences
void UnkType_10ab2be0::eventReinitPawnBecauseOfDivergences()
{
    ProcessEvent(FindFunctionChecked(NAME_ReinitPawnBecauseOfDivergences, 0), 0, 0);
}

// HandOverHand
void UnkType_10ab2c00::eventHandOverHand()
{
    ProcessEvent(FindFunctionChecked(NAME_HandOverHand, 0), 0, 0);
}

// FeetLedge
void UnkType_10ab2c20::eventFeetLedge()
{
    ProcessEvent(FindFunctionChecked(NAME_FeetLedge, 0), 0, 0);
}

// TopLadder
void UnkType_10ab2c40::eventTopLadder()
{
    ProcessEvent(FindFunctionChecked(NAME_TopLadder, 0), 0, 0);
}

// TopPipe
void UnkType_10ab2c60::eventTopPipe(INT param_1)
{
    UnkType_10ab2c60_eventTopPipe_Parms Parms;
    Parms.param_1 = param_1;
    ProcessEvent(FindFunctionChecked(NAME_TopPipe, 0), &Parms, 0);
}

// NarrowLadder
void UnkType_10ab2c90::eventNarrowLadder()
{
    ProcessEvent(FindFunctionChecked(NAME_NarrowLadder, 0), 0, 0);
}

// Ledge
void UnkType_10ab2dd0::eventLedge()
{
    ProcessEvent(FindFunctionChecked(NAME_Ledge, 0), 0, 0);
}

// WaistLedge
void UnkType_10ab2df0::eventWaistLedge(INT param_1)
{
    UnkType_10ab2df0_eventWaistLedge_Parms Parms;
    Parms.param_1 = param_1;
    ProcessEvent(FindFunctionChecked(NAME_WaistLedge, 0), &Parms, 0);
}

// AutoFeetLedge
void UnkType_10ab2e20::eventAutoFeetLedge()
{
    ProcessEvent(FindFunctionChecked(NAME_AutoFeetLedge, 0), 0, 0);
}

// DetectedPawn
void UnkType_10ab5820::eventDetectedPawn(INT param_1)
{
    UnkType_10ab5820_eventDetectedPawn_Parms Parms;
    Parms.param_1 = param_1;
    ProcessEvent(FindFunctionChecked(NAME_DetectedPawn, 0), &Parms, 0);
}

// ReplicateMate
void UnkType_10ab9a70::eventReplicateMate(INT param_1)
{
    UnkType_10ab9a70_eventReplicateMate_Parms Parms;
    Parms.param_1 = param_1;
    ProcessEvent(FindFunctionChecked(NAME_ReplicateMate, 0), &Parms, 0);
}

// RemoveFromHud
void UnkType_10abd980::eventRemoveFromHud()
{
    ProcessEvent(FindFunctionChecked(NAME_RemoveFromHud, 0), 0, 0);
}

// AddOnHud
void UnkType_10abd9a0::eventAddOnHud()
{
    ProcessEvent(FindFunctionChecked(NAME_AddOnHud, 0), 0, 0);
}

// ChangePresenceDetected
void UnkType_10abd9c0::eventChangePresenceDetected(INT param_1)
{
    UnkType_10abd9c0_eventChangePresenceDetected_Parms Parms;
    Parms.param_1 = param_1;
    ProcessEvent(FindFunctionChecked(NAME_ChangePresenceDetected, 0), &Parms, 0);
}

// DoBroadcastLocalizedMessage
void UnkType_10ac03e0::eventDoBroadcastLocalizedMessage(INT param_1)
{
    UnkType_10ac03e0_eventDoBroadcastLocalizedMessage_Parms Parms;
    Parms.param_1 = param_1;
    ProcessEvent(FindFunctionChecked(NAME_DoBroadcastLocalizedMessage, 0), &Parms, 0);
}

// StopHudShutDown
void UnkType_10afb540::eventStopHudShutDown()
{
    ProcessEvent(FindFunctionChecked(NAME_StopHudShutDown, 0), 0, 0);
}

namespace ReconstructedCallers {

// Link scaffolding, not retail code. It stands in for the retail callers of these events so
// the link gives each one its register calling convention: the object in ESI, the parameter
// in EAX.
void DispatchScriptEvents(UObject *Object, INT Event, INT param_1)
{
    switch (Event) {
    case 0:
        static_cast<UnkType_109e7030 *>(Object)->eventRenderTexture(param_1);
        break;
    case 1:
        static_cast<UnkType_10a312e0 *>(Object)->eventMonitoredPawnAlert();
        break;
    case 2:
        static_cast<UnkType_10a31350 *>(Object)->eventPlayerSeesMe(param_1);
        break;
    case 3:
        static_cast<UnkType_10a63a80 *>(Object)->eventAlignThumb();
        break;
    case 4:
        static_cast<UnkType_10a82180 *>(Object)->eventClosed();
        break;
    case 5:
        static_cast<UnkType_10a821a0 *>(Object)->eventAccepted();
        break;
    case 6:
        static_cast<UnkType_10a94770 *>(Object)->eventDetectedPawnInLaser();
        break;
    case 7:
        static_cast<UnkType_10a9a210 *>(Object)->eventDetectedSPlayerController(param_1);
        break;
    case 8:
        static_cast<UnkType_10aa2c40 *>(Object)->eventRemoveActorInList(param_1);
        break;
    case 9:
        static_cast<UnkType_10aa2cc0 *>(Object)->eventHitBySpyBullet(param_1);
        break;
    case 10:
        static_cast<UnkType_10aa2ed0 *>(Object)->eventAddMessageOnHud(param_1);
        break;
    case 11:
        static_cast<UnkType_10ab26f0 *>(Object)->eventPlayerAreReady(param_1);
        break;
    case 12:
        static_cast<UnkType_10ab2840 *>(Object)->eventSendZipPToServer();
        break;
    case 13:
        static_cast<UnkType_10ab2be0 *>(Object)->eventReinitPawnBecauseOfDivergences();
        break;
    case 14:
        static_cast<UnkType_10ab2c00 *>(Object)->eventHandOverHand();
        break;
    case 15:
        static_cast<UnkType_10ab2c20 *>(Object)->eventFeetLedge();
        break;
    case 16:
        static_cast<UnkType_10ab2c40 *>(Object)->eventTopLadder();
        break;
    case 17:
        static_cast<UnkType_10ab2c60 *>(Object)->eventTopPipe(param_1);
        break;
    case 18:
        static_cast<UnkType_10ab2c90 *>(Object)->eventNarrowLadder();
        break;
    case 19:
        static_cast<UnkType_10ab2dd0 *>(Object)->eventLedge();
        break;
    case 20:
        static_cast<UnkType_10ab2df0 *>(Object)->eventWaistLedge(param_1);
        break;
    case 21:
        static_cast<UnkType_10ab2e20 *>(Object)->eventAutoFeetLedge();
        break;
    case 22:
        static_cast<UnkType_10ab5820 *>(Object)->eventDetectedPawn(param_1);
        break;
    case 23:
        static_cast<UnkType_10ab9a70 *>(Object)->eventReplicateMate(param_1);
        break;
    case 24:
        static_cast<UnkType_10abd980 *>(Object)->eventRemoveFromHud();
        break;
    case 25:
        static_cast<UnkType_10abd9a0 *>(Object)->eventAddOnHud();
        break;
    case 26:
        static_cast<UnkType_10abd9c0 *>(Object)->eventChangePresenceDetected(param_1);
        break;
    case 27:
        static_cast<UnkType_10ac03e0 *>(Object)->eventDoBroadcastLocalizedMessage(param_1);
        break;
    case 28:
        static_cast<UnkType_10afb540 *>(Object)->eventStopHudShutDown();
        break;
    }
}

}
