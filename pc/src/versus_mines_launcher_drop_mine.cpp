// versus_mines_launcher_drop_mine.cpp -- places the selected mine on the wall in front of a player
#define VERSUS_ROTATION_ELSEWHERE
#include "versus_sbase_launchers_layout.h"

enum {
    HUDMSG_NoRoomForMine = 3,       // names invented
    TRACE_OppositeWall = 0x86
};

struct ASGadget_eventDecCharge_Parms {
    BYTE NbCharge;
};

// ASGadget::eventDecCharge
inline void ASGadget::eventDecCharge(BYTE NbCharge)
{
    ASGadget_eventDecCharge_Parms Parms;
    Parms.NbCharge = NbCharge;
    ProcessEvent(FindFunctionChecked(NAME_DecCharge, 0), &Parms, 0);
}

struct ASPlayerController_eventAddMessageOnHud_Parms {
    INT Message;
};

// ASPlayerController::eventAddMessageOnHud
inline void ASPlayerController::eventAddMessageOnHud(INT Message)
{
    ASPlayerController_eventAddMessageOnHud_Parms Parms;
    Parms.Message = Message;
    ProcessEvent(FindFunctionChecked(NAME_AddMessageOnHud, 0), &Parms, 0);
}

// SBase.SGadMultiMinesLauncher.DropMineOnWall: spawns the mine where UseMine found a surface,
// unless the player has too many mines out or the opposite wall is too close
void ASGadMultiMinesLauncher::execDropMineOnWall(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;

    if ((Class == ASGadMultiMinesLauncher::StaticClass()
         && ((ASPlayerController *)((APawn *)Owner)->Controller)->NbBasicMineInMapIOwn
                >= iNbMineMax)
        || (Class == ASGadMultiPresDetectorLauncher::StaticClass()
            && ((ASPlayerController *)((APawn *)Owner)->Controller)->NbTrapMineInMapIOwn
                   >= iNbMineMax)) {
        ((ASHud *)((ASPlayerController *)((APawn *)Owner)->Controller)->myHUD)
            ->eventAddMessageToAuxiliaryStack(TextTooManyMineInMap, 3, 0);
        return;
    }

    UBOOL bRoom = 1;
    if (fMaxOppositeWallDistance[iCurrentMineType] > 0.0f) {
        FCheckResult Hit;
        GetLevel()->SingleLineCheck(
            Hit, Owner, HitLocation + HitNormal * fMaxOppositeWallDistance[iCurrentMineType],
            HitLocation + HitNormal * 2.0f, TRACE_OppositeWall, GMath_Zero);
        if (Hit.Time == 1.0f)
            bRoom = 0;
    }
    if (bRoom) {
        LastUsed = Level->TimeSeconds;
        eventDecCharge(1);
        eventSpawnMine(MineClass[iCurrentMineType], (APawn *)Owner, HitLocation + HitNormal * 5.0f,
                       HitNormal.Rotation());
        eventLocalMessage(SpawnText[iCurrentMineType], 3.0f);
    } else if ((!IsA(ASGadMultiPresDetectorLauncher::StaticClass()) && iCurrentMineType)
               || !iCurrentMineType) {
        ((ASPlayerController *)((APawn *)Owner)->Controller)
            ->eventAddMessageOnHud(HUDMSG_NoRoomForMine);
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
typedef void (ASGadMultiMinesLauncher::*MinesNative)(FFrame &Stack, RESULT_DECL);
void EscapeNative(MinesNative);
void Driver_DropMine()
{
    EscapeNative(&ASGadMultiMinesLauncher::execDropMineOnWall);
}
