// in_game_messages.cpp -- what the menus of a running game do with the answers to their messages
#include "string_cleanup.h"
#include "in_game_menus.h"
#include "in_game_session.h"
#include "widget_access.h"
#include "../core/app_exit.h"
#include "../core/app_text.h"
#include "../core/fstring_inline.h"

// The numbers of the messages, by what this file does with them.
enum EInGameMessage {
    MSG_SessionEnded = 0x2c,
    MSG_SessionFailed = 0x2e,
    MSG_ControllerLost = 0x30,
    MSG_PartnerControllerLost = 0x31,
    MSG_ConfirmQuit = 0x3b,
    MSG_Resume = 0x5c,
    MSG_DeleteAndQuit = 0x5d
};

// The name of a page.
inline magma::Id GetPageId(const magma::Page *Page)
{
    return Page->id;
}

// The three options of a message with their real type.
// VIEW: part of CMenuManager, to be joined with menu_manager.h
class CMenuMessagesView : public CMenuManager {
public:
    bool ShowMessage(INT Message, const FString &Title, const FString &Text, INT Buttons, INT Priority,
                     CMessageListener *Listener, const FString &AcceptText, const FString &CancelText,
                     bool bTakesKeys, bool bTopLevel, bool bHidesScreen);       // 0x1da6d0
};

// CInGameMenusManager::OnMessageAccepted -- does what the player has confirmed. The name is invented.
void CInGameMenusManager::OnMessageAccepted(INT Message)
{
    switch (Message) {
    case MSG_Resume:
        ((AEPlayerController *)GetController())->ReleaseInput();
        ((CMenuPlayerView *)GetController())->PauseGame(0);
        break;
    case MSG_SessionEnded:
        QuitGame();
        break;
    case MSG_DeleteAndQuit: {
        if (!Profile)
            break;
        if (LoadedName != L"")
            GetEngine()->m_pProfileManager->DeleteGame(ProfileName, GetProfile(), *LoadedName);
        magma::Page *Top = GetPageStack()->GetTopPage(true);
        if (Top && (GetPageId(Top) == magma::HashName("P_MenuLoadGame") || GetPageId(Top) == magma::HashName("P_MenuSaveGame")))
            GetPageStack()->PopPage(true, 0);
    }
    case MSG_ConfirmQuit:
        Movies->SetListener(0);
        GetMovies(this)->StopNow();
        if (GetEngine()->bMultiplayer) {
            State = 3;
            FPlayerMessage Left;
            Left.Number = GetPlayerNumber();
            SendCoopMessage(COOP_Left, &Left);
        } else
            appRequestExit(0);
        break;
    }
}

// CInGameMenusManager::OnMessageCanceled -- goes back to the game or leaves it. The name is invented.
void CInGameMenusManager::OnMessageCanceled(INT Message)
{
    switch (Message) {
    case MSG_ConfirmQuit:
        if (GetEngine()->bMultiplayer) {
            if (!GetController()->bRemote) {
                FConfirmMessage Answer;
                Answer.Number = GetPlayerNumber();
                Answer.bConfirm = 0;
                SendCoopMessage(COOP_ConfirmQuit, &Answer);
            }
        } else {
            AEPlayerController *Player = (AEPlayerController *)GetController();
            Player->bBlockInput = 0;
            Player->ReleaseInput();
        }
        break;
    case MSG_SessionFailed:
        if (unk_18 == 3 || unk_18 == 4)
            QuitGame();
        else
            GetSlots()->CloseAll(1);
        break;
    }
}

// CInGameMenusManager::OnControllerLost -- asks for the controller of a player that was pulled out. The name is
// invented.
void CInGameMenusManager::OnControllerLost(INT Option, UBOOL bLost, UBOOL bPartner)
{
    INT Message = bPartner ? MSG_PartnerControllerLost : MSG_ControllerLost;
    INT Priority = bPartner ? 3 : 4;
    FString Key(bPartner ? L"RemoteControllerLostMsg" : L"ControllerLostMsg");
    if (bLost) {
        if (!HasMessage(Message)) {
            FString Text;
            Text = *FString::Printf(Localize(L"CONTROLLER", *Key, L"Localization\\System", 0, 0, 1), 1);
            ((CMenuMessagesView *)this)->ShowMessage(
                Message, Localize(L"CONTROLLER", L"ControllerLostTitle", L"Localization\\System", 0, 0, 1), *Text, 1,
                Priority, this, L"", L"", true, false, GetEngine()->IsSplitScreen() != 0);
            GetSlotsOfInteraction()->Fullscreen(true);
            if (!GetEngine()->IsOnlineGame() && !((AEPlayerController *)GetController())->eventIsGamePaused())
                ((CMenuPlayerView *)GetController())->PauseGame(1);
        }
    } else if (HasMessage(Message)) {
        GetMessages().Remove(Message);
        if (!GetEngine()->IsOnlineGame())
            ((CMenuPlayerView *)GetController())->PauseGame(0);
    }
}

// CInGameMenusManager::EndCoopGame -- tells that the session is over. The name is invented.
void CInGameMenusManager::EndCoopGame(bool bPartnerLeft)
{
    if (HasMessage(MSG_SessionEnded) || HasMessage(MSG_SessionFailed))
        return;
    ((AEPlayerController *)GetController())->eventEscapeView();
    GetInput();
    FString Key;
    FString Section;
    FString unk_3;
    switch (unk_18) {
    case 3:
        Key = L"MainTitleOnline";
        Section = L"CoopCommon";
        break;
    case 4:
        Key = L"MainTitleLan";
        Section = L"CoopCommon";
        break;
    default:
        Key = L"MainMenuCoopTitle";
        Section = L"MainMenuCoop";
        break;
    }
    GetSlots()->LeaveSession();
    LeaveOnlineSession();
    FString Text;
    if (bPartnerLeft)
        Text = Localize(L"CoopCommon", L"OtherPlayerLeft", L"Localization\\PreGame_PC", 0, 0, 1);
    else
        Text = Localize(L"COMMON", L"SessionDisconnectMsg", L"Localization\\PreGameMenus", 0, 0, 1);
    GetController()->bStopInput = 1;
    ShowMessage(MSG_SessionEnded, Localize(*Section, *Key, L"Localization\\PreGame_PC", 0, 0, 1), Text, 2, 3, this,
                L"", L"", 0, 0, 0);
}

// CInGameMenusManager::CloseAll -- closes the messages and the pages. An online game ends. The name is invented.
bool CInGameMenusManager::CloseAll(INT Option)
{
    GetMessages().RemoveAll();
    while (unk_15)
        CloseTopPage();
    bool bClosed = !unk_15;
    if (unk_18 == 3)
        QuitGame();
    return bClosed;
}
