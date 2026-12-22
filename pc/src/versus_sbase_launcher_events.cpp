// versus_sbase_launcher_events.cpp -- script events the gadget launchers send
#include "versus_sbase_launchers_layout.h"

struct ASSpyBulletLauncher_eventLocalMessage_Parms {
    FString Message;
    FLOAT   Time;
};

// ASSpyBulletLauncher::eventLocalMessage
void ASSpyBulletLauncher::eventLocalMessage(const FString &Message, FLOAT Time)
{
    ASSpyBulletLauncher_eventLocalMessage_Parms Parms;
    Parms.Message = Message;
    Parms.Time = Time;
    ProcessEvent(FindFunctionChecked(NAME_LocalMessage, 0), &Parms, 0);
}

struct ASHud_eventAddMessageToAuxiliaryStack_Parms {
    FString Message;
    INT     Time;
    BYTE    prio;
};

// ASHud::eventAddMessageToAuxiliaryStack
void ASHud::eventAddMessageToAuxiliaryStack(const FString &Message, INT Time, BYTE prio)
{
    ASHud_eventAddMessageToAuxiliaryStack_Parms Parms;
    Parms.Message = Message;
    Parms.Time = Time;
    Parms.prio = prio;
    ProcessEvent(FindFunctionChecked(NAME_AddMessageToAuxiliaryStack, 0), &Parms, 0);
}

struct USPersistentData_eventCurLevelIsTutorial_Parms {
    INT   NumTut;
    INT   NumTeam;
    UBOOL ReturnValue;
};

// USPersistentData::eventCurLevelIsTutorial
UBOOL USPersistentData::eventCurLevelIsTutorial(INT &NumTut, INT &NumTeam)
{
    USPersistentData_eventCurLevelIsTutorial_Parms Parms;
    Parms.NumTut = NumTut;
    Parms.NumTeam = NumTeam;
    Parms.ReturnValue = 0;
    ProcessEvent(FindFunctionChecked(NAME_CurLevelIsTutorial, 0), &Parms, 0);
    NumTut = Parms.NumTut;
    NumTeam = Parms.NumTeam;
    return Parms.ReturnValue;
}

// Scaffolding for the link, not part of the unit.
void Driver_LauncherEvents(ASSpyBulletLauncher *Launcher, ASHud *Hud, FString *Text)
{
    Launcher[0].eventLocalMessage(Text[0], 1.0f);
    Launcher[1].eventLocalMessage(Text[1], 2.0f);
    Hud[0].eventAddMessageToAuxiliaryStack(Text[2], 3, 0);
    Hud[1].eventAddMessageToAuxiliaryStack(Text[3], 4, 1);
}
