// lobby_page_views.h -- parts of other classes that the page of the lobby uses
//
// The names are invented.
#ifndef CAMPAIGN_MENUS_LOBBY_PAGE_VIEWS_H
#define CAMPAIGN_MENUS_LOBBY_PAGE_VIEWS_H

#include "page.h"
#include "../engine/engine.h"
#include "../magma/package.h"

// VIEW: to be joined with FindArea and FindChild in widget_access.h
inline magma::Material *FindMaterial(magma::Package *Package, magma::Id Id)
{
    return Package->FindMaterial(Id);
}

// 0x58 bytes.
// VIEW: class CServerPasswordPage, to be joined with password_page.h
class CServerPasswordPage : public CMenuPage {
public:
    CServerPasswordPage(CMenuManager *InManager);
    virtual ~CServerPasswordPage();
    virtual bool FindWidgets();
    virtual void SetTexts();

    void GetPassword(ANSICHAR *Result);             // 0x238540

    magma::EditBox *PasswordBox;                    // 0x40
    ANSICHAR Password[16];                          // 0x44
    bool bCanceled;                                 // 0x54
};

// VIEW: part of CPreGameMenuManager, to be joined with menu_manager.h
class CMenuManagerSession : public CPreGameMenuManager {
public:
    void StartSession(bool bClient, INT unk_2, INT unk_3);                      // 0x227520
};

// VIEW: part of UGameEngine, to be joined with engine/engine.h
class UGameEngineSession : public UGameEngine {
public:
    UBOOL InitMultiplayerSession();
    void EndMultiplayerSession(UBOOL unk_1, UBOOL unk_2);                       // 0x13c840
};

#endif // CAMPAIGN_MENUS_LOBBY_PAGE_VIEWS_H
