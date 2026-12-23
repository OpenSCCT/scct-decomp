// versus_sbase_gadget_charge_natives.cpp -- SGadget and SGadBomb script natives
#include "versus_sbase_actor_layout.h"

struct ASGadget_eventServerDecCharge_Parms {
    BYTE NbCharge;
};

struct ASGadget_eventServerAddCharge_Parms {
    BYTE NbCharge;
};

inline void ASGadget::eventServerDecCharge(BYTE NbCharge)
{
    ASGadget_eventServerDecCharge_Parms Parms;
    Parms.NbCharge = NbCharge;
    ProcessEvent(FindFunctionChecked(NAME_ServerDecCharge, 0), &Parms, 0);
}

inline void ASGadget::eventServerAddCharge(BYTE NbCharge)
{
    ASGadget_eventServerAddCharge_Parms Parms;
    Parms.NbCharge = NbCharge;
    ProcessEvent(FindFunctionChecked(NAME_ServerAddCharge, 0), &Parms, 0);
}

// The name is invented.
inline USPersistentData *GetPersistentData() { return GGlobalContext->PersistentData; }

// ASGadget::execSelectNextPadUp: the next gadget the pad-up menu can select
void ASGadget::execSelectNextPadUp(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    ASGadget *Gadget = this;
    while (Gadget && !(Gadget->bActivatable && Gadget->IsAPadUpGadget))
        Gadget = Gadget->MyGadget;
    *(ASGadget **)Result = Gadget;
}

// ASGadget::execSelectNext: the next gadget the player can select, passing over bombs
void ASGadget::execSelectNext(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    ASGadget *Gadget = this;
    while (Gadget
           && (!Gadget->bActivatable || Gadget->IsAPadUpGadget || Cast<ASGadBomb>(Gadget)))
        Gadget = Gadget->MyGadget;
    *(ASGadget **)Result = Gadget;
}

// ASGadget::execCanUse: the gadget is reloaded and charged, or the level is a tutorial
void ASGadget::execCanUse(FFrame &Stack, RESULT_DECL)
{
    INT NumTut, NumTeam;
    P_FINISH;
    if (!(Level->TimeSeconds - LastUsed < RefireRate)
        && (Charge > 0 || GetPersistentData()->eventCurLevelIsTutorial(NumTut, NumTeam)))
        *(UBOOL *)Result = 1;
    else
        *(UBOOL *)Result = 0;
}

// ASGadget::execDecCharge: also tells the server when this is a client
void ASGadget::execDecCharge(FFrame &Stack, RESULT_DECL)
{
    P_GET_BYTE_OPTX(NbCharge, 1);
    P_FINISH;
    Charge -= NbCharge;
    if (Role < ROLE_Authority)
        eventServerDecCharge(NbCharge);
}

// ASGadget::execAddCharge: also tells the server when this is a client
void ASGadget::execAddCharge(FFrame &Stack, RESULT_DECL)
{
    P_GET_BYTE_OPTX(NbCharge, 1);
    P_FINISH;
    Charge += NbCharge;
    if (Role < ROLE_Authority)
        eventServerAddCharge(NbCharge);
}

// Whether the pawn is rolling; the name is invented.
inline UBOOL IsRolling(ASBasePawn *Pawn)
{
    return Pawn->sAction >= SA_ROLLING && Pawn->sAction <= SA_ROLL_LAND;
}

// ASGadBomb::execCanUse
void ASGadBomb::execCanUse(FFrame &Stack, RESULT_DECL)
{
    INT NumTut, NumTeam;
    P_FINISH;
    *(UBOOL *)Result = 0;
    if (Owner && Owner->Physics != PHYS_Walking) {
        WhyCantUse = 6;
        return;
    }
    if (Owner && IsRolling((ASBasePawn *)Owner)) {
        WhyCantUse = 6;
        return;
    }
    if (!(Level->TimeSeconds - LastUsed < RefireRate)
        && (Charge > 0 || GetPersistentData()->eventCurLevelIsTutorial(NumTut, NumTeam)))
        *(UBOOL *)Result = 1;
    else
        WhyCantUse = 0;
}

// ASGadget::execServerDecCharge
void ASGadget::execServerDecCharge(FFrame &Stack, RESULT_DECL)
{
    P_GET_BYTE_OPTX(NbCharge, 1);
    P_FINISH;
    Charge -= NbCharge;
}

// ASGadget::execServerAddCharge
void ASGadget::execServerAddCharge(FFrame &Stack, RESULT_DECL)
{
    P_GET_BYTE_OPTX(NbCharge, 1);
    P_FINISH;
    Charge += NbCharge;
}

// ASGadMultiMinesLauncher::execSelectNextMineType
void ASGadMultiMinesLauncher::execSelectNextMineType(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    if (++iCurrentMineType >= NbIT)
        iCurrentMineType = 0;
}

// ASGadMultiMinesLauncher::execSelectPreviousMineType
void ASGadMultiMinesLauncher::execSelectPreviousMineType(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    if (--iCurrentMineType < 0)
        iCurrentMineType = NbIT - 1;
}
