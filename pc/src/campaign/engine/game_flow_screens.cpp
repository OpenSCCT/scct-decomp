// game_flow_screens.cpp -- FGameFlow: the small steps of the way through menus, loading screens and films
#include "game_flow_screens.h"
#include "../core/cycle_seconds.h"
#include "../core/platform_windows.h"

// FGameFlowBase::Exit: tells the flow that the program ends. The name is invented.
void FGameFlowBase::Exit()
{
    VirtualSlot4(-1);
    if (GFileManager)
        bExited = 1;
}

// FGameFlowBase::Reset: back to the state before the first map; with bAll the engine is forgotten too. The name is
// invented.
void FGameFlowBase::Reset(UBOOL bAll)
{
    if (bAll) {
        State = 0;
        StartTime = 0.0;
        Engine = 0;
        Viewport = 0;
        RenDev = 0;
        bExited = 0;
        bMenuMap = 0;
        unk_a8 = 0;
        bIntroPlayed = 0;
    }
    unk_b0 = 0;
    unk_9c = 0;
    bClearKept = 1;
    bFromSave = 0;
}

// FGameFlow::Reset: the same, and no key has been seen. The name is invented.
void FGameFlow::Reset(UBOOL bAll)
{
    FGameFlowBase::Reset(bAll);
    unk_f4 = 0;
    bEnterSeen = 0;
    bEscapeSeen = 0;
    bSpaceSeen = 0;
    bAltSeen = 0;
}

// FGameFlow::ClearKeys: no key that ends a film has been seen yet. The name is invented.
void FGameFlow::ClearKeys()
{
    unk_f4 = 0;
    bEnterSeen = 0;
    bEscapeSeen = 0;
    bSpaceSeen = 0;
    bAltSeen = 0;
}

// FGameFlow::IsSkipKeyDown: whether the player presses Enter, Escape, Space or Alt to end a film. A key that was
// down when the film began counts after it has come up. The name is invented.
UBOOL FGameFlow::IsSkipKeyDown()
{
    UBOOL Result = 0;
    if (GetViewport() && GetInput()) {
        UViewport *Window = GetViewport();
        if (Window->VirtualSlot69(13, 1))
            bEnterSeen = 1;
        if (Window->VirtualSlot69(27, 1))
            bEscapeSeen = 1;
        if (Window->VirtualSlot69(32, 1))
            bSpaceSeen = 1;
        if (Window->VirtualSlot69(18, 1))
            bAltSeen = 1;
        Result = (bEnterSeen && !Window->VirtualSlot69(13, 1)) || (bEscapeSeen && !Window->VirtualSlot69(27, 1))
            || (bSpaceSeen && !Window->VirtualSlot69(32, 1)) || bAltSeen;
    }
    return Result;
}

// FGameFlow::PlayFullVideo: plays a film that the player can end. The name is invented.
INT FGameFlow::PlayFullVideo(const TCHAR *Name, INT Option2, INT Option3, INT Option4)
{
    return PlayVideo(Name, 1, Option2, Option3, 0, 1);
}

// FGameFlow::ShowLoadStage: moves the bar on while a map is loaded. The name is invented.
void FGameFlow::ShowLoadStage(INT Stage)
{
    FLOAT Fraction = 0.f;
    switch (Stage) {
    case 0:
        Fraction = 0.f;
        break;
    case 1:
        Fraction = 0.05f;
        break;
    case 2:
        Fraction = 0.275f;
        break;
    case 3:
        Fraction = 0.55f;
        break;
    case 4:
        Fraction = 0.65f;
        break;
    case 5:
        Fraction = 0.71f;
        break;
    case 6:
        Fraction = 0.75f;
        break;
    case 7:
        Fraction = 0.825f;
        break;
    case 8:
        Fraction = 0.84f;
        break;
    case 9:
        Fraction = 0.9f;
        break;
    case 10:
        Fraction = 0.92f;
        break;
    case 11:
        Fraction = 0.975f;
        break;
    case 12:
        Fraction = 0.1f;
        break;
    }
    if (Engine) {
        if (bFromSave)
            Fraction *= 0.8f;
        Engine->DrawProgressBar(Fraction, 0);
    }
}

// FGameFlow::ShowStartStage: moves the bar on while a loaded map starts. The name is invented.
void FGameFlow::ShowStartStage(INT Stage)
{
    FLOAT Fraction = 0.f;
    switch (Stage) {
    case 0:
        Fraction = 0.3f;
        break;
    case 1:
        Fraction = 0.32f;
        break;
    case 2:
        Fraction = 0.35f;
        break;
    case 3:
        Fraction = 0.38f;
        break;
    case 4:
        Fraction = 0.55f;
        break;
    case 5:
        Fraction = 0.58f;
        break;
    case 6:
        Fraction = 0.7f;
        break;
    case 7:
        Fraction = 0.85f;
        break;
    case 8:
        Fraction = 0.9f;
        break;
    case 9:
        Fraction = 0.975f;
        break;
    case 10:
        Fraction = 1.f;
        break;
    }
    if (Engine && bFromSave)
        Engine->DrawProgressBar(Fraction * 0.2f + 0.8f, 0);
}

// FGameFlowBase::SetClock: notes when something began, now when no time is given. The name is invented.
void FGameFlowBase::SetClock(DOUBLE Time)
{
    if (Time != 0.0)
        StartTime = Time;
    else
        StartTime = appCycleSeconds();
}

// FGameFlowBase::SetEngine: the engine, its render device and its first viewport. The name is invented.
void FGameFlowBase::SetEngine(UGameEngine *InEngine)
{
    Engine = (UFlowEngine *)InEngine;
    if (InEngine) {
        RenDev = InEngine->GRenDev;
        if (InEngine->Client && InEngine->Client->Viewports.Num())
            Viewport = InEngine->Client->Viewports(0);
    }
}

// FGameFlowBase::Travel: has the viewport carry out the command with the address of the next map. The name is
// invented.
void FGameFlowBase::Travel(const TCHAR *NewURL)
{
    if (NewURL)
        URL = NewURL;
    Viewport->Exec(*URL, *GLog);
}

// FGameFlowBase::GetNextMap: the number behind Id when there is a map for both, otherwise -1. The name is invented.
INT FGameFlowBase::GetNextMap(INT Id)
{
    if (GMapList.Find(Id) && GMapList.Find(Id + 1))
        return Id + 1;
    return -1;
}

// FGameFlowBase::BlockPlayer: the player gets no input and no picture of the world; the game can be paused too. The
// name is invented.
void FGameFlowBase::BlockPlayer(UBOOL bPause)
{
    if (GetViewport()) {
        AFlowController *Player = (AFlowController *)GetViewport()->Actor;
        if (Player) {
            Player->bBlockInput = 1;
            Player->StopRenderWorld(1);
            if (bPause)
                Player->eventGameFlowSetPause(1);
        }
    }
}

// FGameFlowBase::SetURL: the command that Travel carries out, or an addition to it. The name is invented.
void FGameFlowBase::SetURL(const TCHAR *Text, UBOOL bAppend)
{
    if (bAppend)
        URL += Text;
    else
        URL = Text;
}

// GetScreenFolder: the folder of the pictures in the player's language. The name is invented.
FString GetScreenFolder(UBOOL bFullPath)
{
    return FString::Printf(L"%s%s%s\\", bFullPath ? appBaseDir() : L"", L"Screens\\", UObject::GetLanguage());
}

// GetVideoFolder: the folder of the films. The name is invented.
FString GetVideoFolder(UBOOL bFullPath)
{
    return FString::Printf(L"%s%s", bFullPath ? appBaseDir() : L"", L"Videos\\");
}
