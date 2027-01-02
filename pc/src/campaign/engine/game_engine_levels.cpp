// game_engine_levels.cpp -- what UGameEngine does around the change of a level: menus, loading
// screen, players
#include "load_map_views.h"
#include "../core/app_text.h"
#include "../core/cycle_seconds.h"

// UGameEngine::SetOnlineGame: says whether others play along. A game that ends this way marks its
// session as ended. The name is the one that launch/win_main.cpp uses.
void UMapEngine::SetOnlineGame(UBOOL bNew)
{
    bMultiplayer = bNew;
    bOnline = bNew;
    if (!bNew)
        SetSessionEnded(1);
}

// UGameEngine::SEC_LoadMap: takes the players and their pawns out of the level that ends. The name
// is an export.
void UMapEngine::SEC_LoadMap(const FURL &URL, FString &Error)
{
    if (Client) {
        for (INT i = 0; i < Client->Viewports.Num(); i++) {
            for (INT j = 0; j < Client->Viewports(i)->InputSelector->GetPlayerCount(); j++) {
                APlayerController *Controller =
                    ((FMapPlayers *)Client->Viewports(i)->InputSelector)->GetControllerAt(j);
                if (Controller) {
                    ULevel *Level = Controller->XLevel;
                    APawn *Pawn = Controller->Pawn;
                    Controller->Player = 0;
                    Level->DestroyActor(Controller, 0);
                    if (Pawn)
                        Level->DestroyActor(Controller->Pawn, 0);
                    ((FMapPlayers *)Client->Viewports(i)->InputSelector)->SetControllerAt(j, 0);
                }
            }
            Client->Viewports(i)->Actor = 0;
        }
    }
}

// UGameEngine::ShowLoading: shows or hides the loading screen of every viewport. The name is
// invented.
UBOOL UMapEngine::ShowLoading(UBOOL bShow, const FURL &URL, BYTE bPaint, BYTE Option4)
{
    if (!Client)
        return 0;
    for (INT i = 0; i < Client->Viewports.Num(); i++)
        if (Client->Viewports(i)->MenuInteraction)
            ((UMenuInteraction *)Client->Viewports(i)->MenuInteraction)
                ->ShowLoading(bShow, URL.Map, Option4);
    if (bPaint)
        PaintProgress(1);
    return 1;
}

// UGameEngine::ShowRandomTip: shows the tip that LoadMap has drawn on every loading screen. The
// name is invented.
void UMapEngine::ShowRandomTip()
{
    if (Client && m_iRandomTip >= 0) {
        for (INT i = 0; i < Client->Viewports.Num(); i++)
            if (Client->Viewports(i)->MenuInteraction)
                ((UMenuInteraction *)Client->Viewports(i)->MenuInteraction)->ShowTip(m_iRandomTip);
    }
}

// UGameEngine::VirtualSlot54: whether the level is the one behind the menus
UBOOL UGameEngine::VirtualSlot54()
{
    FString Name;
    if (GLevel)
        Name = GLevel->URL.Map;
    if (!Name.Len())
        return 0;
    Name = RemoveMapExtension(Name);
    return !appStricmp(*Name, L"menu");
}

// UGameEngine::OpenMenus: opens the page that the address names in the menus that suit the level.
// The name is invented.
UBOOL UMapEngine::OpenMenus(const FURL &URL, UBOOL bVisible, UBOOL Option3)
{
    if (!Client)
        return 0;
    FString Name(URL.Map);
    Name = RemoveMapExtension(Name);
    appCycleSeconds();

    INT Type;
    if (!appStricmp(*Name, L"menu"))
        Type = 1;
    else if (bMultiplayer && !bOnline)
        Type = 4;
    else
        Type = bMultiplayer ? 3 : 2;

    INT Page = 0;
    const TCHAR *PageText = URL.GetOption(L"MENUPAGE=", 0);
    if (PageText)
        Page = appAtoi(PageText);
    SEC_LoadMenus(Page, Type, URL, bVisible, Option3);
    appCycleSeconds();
    return 1;
}
