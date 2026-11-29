// versus_script_event_parameter_thunks.cpp -- script event thunks with parameters or a result.
#include "versus_pawn_action_events.h"

// Each thunk copies its parameters into a block, passes one hardcoded event name to
// UObject::FindFunctionChecked and dispatches the result through UObject::ProcessEvent. The
// event names come from those name constants. The class that owns each event is not
// identified, so every event sits on a placeholder type named after its retail address.
// guess: the parameter and result types. Only their sizes and positions are known.
class UnkType_10a86240 : public UObject {
public:
    UBOOL eventbIsDamageVolumeSensitive();
};

struct UnkType_10a86240_eventbIsDamageVolumeSensitive_Parms {
    UBOOL ReturnValue;
};

class UnkType_10aa2cf0 : public UObject {
public:
    void eventThrowBullet(FVector param_1, FVector param_2);
};

struct UnkType_10aa2cf0_eventThrowBullet_Parms {
    FVector param_1;
    FVector param_2;
};

class UnkType_10aa2dc0 : public UObject {
public:
    UBOOL eventAcceptStickableGPO();
};

struct UnkType_10aa2dc0_eventAcceptStickableGPO_Parms {
    UBOOL ReturnValue;
};

class UnkType_10aa3000 : public UObject {
public:
    void eventDecCharge(BYTE param_1);
};

struct UnkType_10aa3000_eventDecCharge_Parms {
    BYTE param_1;
};

class UnkType_10ab2720 : public UObject {
public:
    void eventtravelFinished(INT param_1, INT param_2);
};

struct UnkType_10ab2720_eventtravelFinished_Parms {
    INT param_1;
    INT param_2;
};

class UnkType_10ab2cb0 : public UObject {
public:
    void eventPipe(FVector param_1, FVector param_2);
};

struct UnkType_10ab2cb0_eventPipe_Parms {
    FVector param_1;
    FVector param_2;
};

class UnkType_10ab2d10 : public UObject {
public:
    void eventZipLine(FVector param_1, FVector param_2);
};

struct UnkType_10ab2d10_eventZipLine_Parms {
    FVector param_1;
    FVector param_2;
};

class UnkType_10ab2d70 : public UObject {
public:
    void eventFenceTop(FVector param_1, FVector param_2);
};

struct UnkType_10ab2d70_eventFenceTop_Parms {
    FVector param_1;
    FVector param_2;
};

class UnkType_10ab4370 : public UObject {
public:
    void eventEventSLANClientLink(BYTE param_1);
};

struct UnkType_10ab4370_eventEventSLANClientLink_Parms {
    BYTE param_1;
};

class UnkType_10ab8390 : public UObject {
public:
    void eventEventServerSound(INT param_1, BYTE param_2, INT param_3);
};

struct UnkType_10ab8390_eventEventServerSound_Parms {
    INT param_1;
    BYTE param_2;
    INT param_3;
};

class UnkType_10ab97b0 : public UObject {
public:
    INT eventCheckDropZone(INT param_1);
};

struct UnkType_10ab97b0_eventCheckDropZone_Parms {
    INT param_1;
    INT ReturnValue;
};

class UnkType_10ac03b0 : public UObject {
public:
    void eventNotifyTaken(INT param_1, INT param_2);
};

struct UnkType_10ac03b0_eventNotifyTaken_Parms {
    INT param_1;
    INT param_2;
};

class UnkType_10b0b070 : public UObject {
public:
    void eventServerChangeVoiceChatter(INT param_1, INT param_2);
};

struct UnkType_10b0b070_eventServerChangeVoiceChatter_Parms {
    INT param_1;
    INT param_2;
};

// bIsDamageVolumeSensitive
UBOOL UnkType_10a86240::eventbIsDamageVolumeSensitive()
{
    UnkType_10a86240_eventbIsDamageVolumeSensitive_Parms Parms;
    Parms.ReturnValue = 0;
    ProcessEvent(FindFunctionChecked(NAME_bIsDamageVolumeSensitive, 0), &Parms, 0);
    return Parms.ReturnValue;
}

// ThrowBullet
void UnkType_10aa2cf0::eventThrowBullet(FVector param_1, FVector param_2)
{
    UnkType_10aa2cf0_eventThrowBullet_Parms Parms;
    Parms.param_1 = param_1;
    Parms.param_2 = param_2;
    ProcessEvent(FindFunctionChecked(NAME_ThrowBullet, 0), &Parms, 0);
}

// AcceptStickableGPO
UBOOL UnkType_10aa2dc0::eventAcceptStickableGPO()
{
    UnkType_10aa2dc0_eventAcceptStickableGPO_Parms Parms;
    Parms.ReturnValue = 0;
    ProcessEvent(FindFunctionChecked(NAME_AcceptStickableGPO, 0), &Parms, 0);
    return Parms.ReturnValue;
}

// DecCharge
void UnkType_10aa3000::eventDecCharge(BYTE param_1)
{
    UnkType_10aa3000_eventDecCharge_Parms Parms;
    Parms.param_1 = param_1;
    ProcessEvent(FindFunctionChecked(NAME_DecCharge, 0), &Parms, 0);
}

// travelFinished
void UnkType_10ab2720::eventtravelFinished(INT param_1, INT param_2)
{
    UnkType_10ab2720_eventtravelFinished_Parms Parms;
    Parms.param_1 = param_1;
    Parms.param_2 = param_2;
    ProcessEvent(FindFunctionChecked(NAME_travelFinished, 0), &Parms, 0);
}

// Pipe
void UnkType_10ab2cb0::eventPipe(FVector param_1, FVector param_2)
{
    UnkType_10ab2cb0_eventPipe_Parms Parms;
    Parms.param_1 = param_1;
    Parms.param_2 = param_2;
    ProcessEvent(FindFunctionChecked(NAME_Pipe, 0), &Parms, 0);
}

// ZipLine
void UnkType_10ab2d10::eventZipLine(FVector param_1, FVector param_2)
{
    UnkType_10ab2d10_eventZipLine_Parms Parms;
    Parms.param_1 = param_1;
    Parms.param_2 = param_2;
    ProcessEvent(FindFunctionChecked(NAME_ZipLine, 0), &Parms, 0);
}

// FenceTop
void UnkType_10ab2d70::eventFenceTop(FVector param_1, FVector param_2)
{
    UnkType_10ab2d70_eventFenceTop_Parms Parms;
    Parms.param_1 = param_1;
    Parms.param_2 = param_2;
    ProcessEvent(FindFunctionChecked(NAME_FenceTop, 0), &Parms, 0);
}

// EventSLANClientLink
void UnkType_10ab4370::eventEventSLANClientLink(BYTE param_1)
{
    UnkType_10ab4370_eventEventSLANClientLink_Parms Parms;
    Parms.param_1 = param_1;
    ProcessEvent(FindFunctionChecked(NAME_EventSLANClientLink, 0), &Parms, 0);
}

// EventServerSound
void UnkType_10ab8390::eventEventServerSound(INT param_1, BYTE param_2, INT param_3)
{
    UnkType_10ab8390_eventEventServerSound_Parms Parms;
    Parms.param_1 = param_1;
    Parms.param_2 = param_2;
    Parms.param_3 = param_3;
    ProcessEvent(FindFunctionChecked(NAME_EventServerSound, 0), &Parms, 0);
}

// CheckDropZone
INT UnkType_10ab97b0::eventCheckDropZone(INT param_1)
{
    UnkType_10ab97b0_eventCheckDropZone_Parms Parms;
    Parms.param_1 = param_1;
    Parms.ReturnValue = 0;
    ProcessEvent(FindFunctionChecked(NAME_CheckDropZone, 0), &Parms, 0);
    return Parms.ReturnValue;
}

// NotifyTaken
void UnkType_10ac03b0::eventNotifyTaken(INT param_1, INT param_2)
{
    UnkType_10ac03b0_eventNotifyTaken_Parms Parms;
    Parms.param_1 = param_1;
    Parms.param_2 = param_2;
    ProcessEvent(FindFunctionChecked(NAME_NotifyTaken, 0), &Parms, 0);
}

// ServerChangeVoiceChatter
void UnkType_10b0b070::eventServerChangeVoiceChatter(INT param_1, INT param_2)
{
    UnkType_10b0b070_eventServerChangeVoiceChatter_Parms Parms;
    Parms.param_1 = param_1;
    Parms.param_2 = param_2;
    ProcessEvent(FindFunctionChecked(NAME_ServerChangeVoiceChatter, 0), &Parms, 0);
}

namespace ReconstructedCallers {

// Link scaffolding, not retail code. It stands in for the retail callers of these events so
// the link gives each one its register calling convention.
INT DispatchScriptEventParameters(UObject *Object, INT Event, INT param_1, INT param_2, INT param_3,
    BYTE param_4, FVector param_5, FVector param_6)
{
    switch (Event) {
    case 0:
        return static_cast<UnkType_10a86240 *>(Object)->eventbIsDamageVolumeSensitive();
    case 1:
        static_cast<UnkType_10aa2cf0 *>(Object)->eventThrowBullet(param_5, param_6);
        break;
    case 2:
        return static_cast<UnkType_10aa2dc0 *>(Object)->eventAcceptStickableGPO();
    case 3:
        static_cast<UnkType_10aa3000 *>(Object)->eventDecCharge(param_4);
        break;
    case 4:
        static_cast<UnkType_10ab2720 *>(Object)->eventtravelFinished(param_1, param_2);
        break;
    case 5:
        static_cast<UnkType_10ab2cb0 *>(Object)->eventPipe(param_5, param_6);
        break;
    case 6:
        static_cast<UnkType_10ab2d10 *>(Object)->eventZipLine(param_5, param_6);
        break;
    case 7:
        static_cast<UnkType_10ab2d70 *>(Object)->eventFenceTop(param_5, param_6);
        break;
    case 8:
        static_cast<UnkType_10ab4370 *>(Object)->eventEventSLANClientLink(param_4);
        break;
    case 9:
        static_cast<UnkType_10ab8390 *>(Object)->eventEventServerSound(param_1, param_4, param_3);
        break;
    case 10:
        return static_cast<UnkType_10ab97b0 *>(Object)->eventCheckDropZone(param_1);
    case 11:
        static_cast<UnkType_10ac03b0 *>(Object)->eventNotifyTaken(param_1, param_2);
        break;
    case 12:
        static_cast<UnkType_10b0b070 *>(Object)->eventServerChangeVoiceChatter(param_1, param_2);
        break;
    }
    return 0;
}

}
