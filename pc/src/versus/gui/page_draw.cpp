// page_draw.cpp -- drawing, keys and state code of a page
//
// Member names and offsets are those the script packages record for the GUI package.
#include "control_layout.h"
#include "../game/hud/hud_globals.h"

enum { MSAT_Disabled = 5 };     // name invented
enum { IST_Press = 1, IST_Hold = 2, IST_Release = 3 };
enum { IK_RightMouse = 2, IK_Enter = 13, IK_Escape = 27 };

// Set while the program shuts down or restarts; launch/win_main_unrecorded.cpp sets both.

// Engine.LevelInfo, as far as a page reads it
class ALevelInfo : public UObject {
public:
    BYTE unk_28[0x3c4 - sizeof(UObject)];
    INT  Hour, Minute, Second;
};

// Engine.PlayerController, as far as a page reads it
class APlayerController : public UObject {
public:
    BYTE        unk_28[0x1a0 - sizeof(UObject)];
    ALevelInfo *Level;
};

#include "../service/matchmaking_subsystem.h"

// UGUIPage::execPollSleep: ends the sleep of the state code once less than half a frame is left
void UGUIPage::execPollSleep(FFrame &Stack, RESULT_DECL)
{
    FLOAT DeltaSeconds = *(FLOAT *)Result;
    LatentFloat -= DeltaSeconds;
    if (LatentFloat < 0.5 * DeltaSeconds)
        StateFrame->LatentAction = 0;
}

// UGUIPage::Draw: the background, the clock of the level and the moving bars, then the controls
void UGUIPage::Draw(UCanvas *Canvas)
{
    if (!bVisible)
        return;

    SaveCanvasState(Canvas);
    if (MenuState == MSAT_Disabled)
        Canvas->DrawColor = InactiveFadeColor;
    else
        Canvas->DrawColor = BackgroundColor;

    if (unk_3923c0->Matchmaking && unk_3923c0->Matchmaking->IsLoggedOn()) {
        if (BackgroundUBICom) {
            Canvas->Style = BackgroundRStyle;
            Canvas->DrawTileScaleBound(BackgroundUBICom, ActualLeft(), ActualTop(),
                ActualWidth(), ActualHeight());
        }
    } else if (Background) {
        Canvas->Style = BackgroundRStyle;
        Canvas->DrawTileScaleBound(Background, ActualLeft(), ActualTop(), ActualWidth(),
            ActualHeight());
    }

    if (Controller) {
        UGUIFont *MenuFont = Controller->eventGetMenuFont(L"GUIMediumDenFont");
        if (MenuFont) {
            UFont *Font = MenuFont->eventGetFont(640);
            if (!Font)
                return;
            Canvas->Font = Font;
        }
        Canvas->DrawColor = BackgroundBlockColor;
        ALevelInfo *Level = Controller->ViewportOwner->Actor->Level;
        Canvas->DrawTextJustified(0, 450.f, 50.f, 625.f, 85.f, L"%0.2i:%0.2i:%0.2i", Level->Hour,
            Level->Minute, Level->Second);
    }

    if (bAffBalayage) {
        Canvas->DrawTile(BackgroundBlock, 0.f, 80.f, (FLOAT)Canvas->SizeX, 32.f, 0.f, 0.f, 256.f,
            32.f, 0.f, BackgroundBlockColor);
        Canvas->DrawTile(BackgroundBlock, 0.f, 90.f, (FLOAT)Canvas->SizeX, 32.f, 256.f, 0.f,
            -256.f, 32.f, 0.f, BackgroundBlockColor);
        Canvas->DrawTile(BackgroundBlock, 0.f, 83.f, (FLOAT)Canvas->SizeX, 32.f, 0.f, 0.f, 256.f,
            32.f, 0.f, BackgroundBlockColor);
        Canvas->DrawTile(BackgroundBlock, 0.f, 200.f, (FLOAT)Canvas->SizeX, 32.f, 0.f, 0.f, 256.f,
            32.f, 0.f, BackgroundBlockColor);
        Canvas->DrawTile(BackgroundBlock, 0.f, 308.f, (FLOAT)Canvas->SizeX, 32.f, 0.f, 0.f, 256.f,
            32.f, 0.f, BackgroundBlockColor);
        Canvas->DrawTile(BackgroundBlock, 0.f, 320.f, (FLOAT)Canvas->SizeX, 32.f, 0.f, 0.f, 256.f,
            32.f, 0.f, BackgroundBlockColor);
        Canvas->DrawTile(BackgroundBlock, 0.f, Canvas->SizeY * 0.75, (FLOAT)Canvas->SizeX, 32.f,
            256.f, 0.f, -256.f, 32.f, 0.f, BackgroundBlockColor);
    }

    UGUIMultiComponent::Draw(Canvas);
    delegateOnDraw(Canvas);
    RestoreCanvasState(Canvas);
}

// UGUIPage::NativeKeyEvent: lights the button hints and closes the page on the cancel keys
UBOOL UGUIPage::NativeKeyEvent(BYTE &iKey, BYTE &State, FLOAT Delta)
{
    if (unk_10c92328 || unk_10c923b0)
        return 1;

    bValidate = (State == IST_Hold || State == IST_Press)
        && (iKey == Controller->PadValidate || iKey == IK_Enter);
    if (State != IST_Hold && State != IST_Press) {
        bGlowButA = 0;
        bGlowButB = 0;
        bGlowButY = 0;
        bGlowButX = 0;
    } else {
        bGlowButA = iKey == Controller->PadValidate;
        bGlowButB = iKey == Controller->PadCancel || iKey == Controller->PadBack;
        bGlowButY = iKey == Controller->PadOption || iKey == Controller->PadRefresh;
        bGlowButX = iKey == Controller->PadDelete || iKey == Controller->PadLegend;
    }

    if (!UGUIMultiComponent::NativeKeyEvent(iKey, State, Delta) && State == IST_Release
        && delegateOnCanClose(1)
        && (iKey == IK_RightMouse || iKey == IK_Escape || iKey == Controller->PadCancel))
        Controller->eventCloseMenu(1, NAME_None, "", "");
    return 1;
}

// UGUIPage::ProcessState: runs the state code of the page for one frame
void UGUIPage::ProcessState(FLOAT DeltaSeconds)
{
    if (!StateFrame || !StateFrame->Code)
        return;

    BYTE Buffer[0x20];
    UStruct *OldNode = StateFrame->StateNode;
    if (StateFrame->LatentAction)
        (this->*GNatives[StateFrame->LatentAction])(*StateFrame, &DeltaSeconds);
    INT Jumps = 0;
    while (StateFrame->Code && !StateFrame->LatentAction) {
        StateFrame->Step(this, Buffer);
        if (StateFrame->StateNode != OldNode) {
            OldNode = StateFrame->StateNode;
            if (++Jumps > 4)
                break;
        }
    }
}

enum { EPOLL_Sleep = 333 };     // the index of PollSleep in GNatives

// UGUIPage::execSleep
void UGUIPage::execSleep(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT(Seconds);
    P_FINISH;
    StateFrame->LatentAction = EPOLL_Sleep;
    LatentFloat = Seconds;
}

// UGUIComponent::execKillTimer
void UGUIComponent::execKillTimer(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    TimerInterval = 0.f;
    TimerCountdown = 0.f;
    bTimerRepeat = 0;
}
