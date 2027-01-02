// connected_page.cpp -- what the pages that need the online service have in common
#include "connected_page.h"
#include "session_calls.h"
#include "../core/app_text.h"
#include "../core/fstring_inline.h"

extern bool GOnlineServiceLost;                     // 0x1122de40, set false when a page for an account is shown

// CConnectedPage::CConnectedPage: the class and its name are invented
CConnectedPage::CConnectedPage(CMenuManager *InManager) : CMenuPage(InManager), bServiceSeen(false)
{
}

// CConnectedPage::~CConnectedPage: the class and its name are invented
CConnectedPage::~CConnectedPage()
{
}

// CConnectedPage::OnEscape: closes the page when the service is lost, the name is invented
bool CConnectedPage::OnEscape(magma::Widget &Widget)
{
    if (GOnlineServiceLost) {
        Show(false);
        return true;
    }
    return CMenuPage::OnEscape(Widget);
}

// CConnectedPage::OnPageActivated: closes the page when the service is lost, the name is invented
bool CConnectedPage::OnPageActivated(magma::Page *InPage)
{
    if (Page->GetId() == InPage->GetId()) {
        if (GOnlineServiceLost) {
            Show(false);
            return true;
        }
    }
    return false;
}

// CConnectedPage::OnPageTick: tells the player when the service is lost, the name is invented
bool CConnectedPage::OnPageTick(magma::Page *InPage, FLOAT Seconds)
{
    if (Page->GetId() == InPage->GetId()) {
        if (!bServiceSeen && IsOnlineServiceActive()) {
            bServiceSeen = true;
            return false;
        }
        if (!GOnlineServiceLost && bServiceSeen && !IsOnlineServiceActive()) {
            LeaveOnlineService();
            Manager->ShowMessage(47, Localize(L"CoopCommon", L"MainTitleOnline", L"Localization\\PreGame_PC", 0, 0, 1),
                                 Localize(L"LOBBY", L"LobbyErrorLobbyServerDisconnected",
                                          L"Localization\\PreGame_PC", 0, 0, 1),
                                 2, 0, this, L"", L"", 0, 0, 0);
            ((CMenuManagerFriends *)Manager)->GetFriendMessages()->Clear();
            GOnlineServiceLost = true;
            bServiceSeen = false;
            return true;
        }
        if (GOnlineServiceLost)
            Show(false);
    }
    return false;
}
