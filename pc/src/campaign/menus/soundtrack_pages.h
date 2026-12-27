// soundtrack_pages.h -- the page that plays the soundtrack and the page about its composer
//
// The names are invented.
#ifndef CAMPAIGN_MENUS_SOUNDTRACK_PAGES_H
#define CAMPAIGN_MENUS_SOUNDTRACK_PAGES_H

#include "page.h"

// The names of the page and its widgets, as numbers.
extern const magma::Id SongListPage;    // P_MusicsList
extern const magma::Id SongList;        // Lst_Songs
extern const magma::Id PlayButton;      // B_Play
extern const magma::Id MapNameColumn;   // L_MapName
extern const magma::Id SongNameColumn;  // L_SongName
extern const magma::Id ComposerPage;    // P_MusicsBio
extern const magma::Id InfosText;       // L_Infos

// P_MusicsList: the songs of the maps that the player has finished. Vtables at VA 0x110e3450, 0x110e3434 and
// 0x110e3428.
class CSongListPage : public CMenuPage {
public:
    CSongListPage(CMenuManager *InManager);
    virtual ~CSongListPage();
    virtual bool OnActivate(magma::Widget &Widget);
    virtual bool OnPageActivated(magma::Page *InPage);
    virtual bool Open(magma::Package *InPackage);
    virtual bool Close();
    virtual bool FindWidgets();
    virtual void SetTexts();

private:
    void Fill();
    void PlaySong(INT Index);

    magma::List *Songs;
    signed char MapColumn;
    signed char SongColumn;
};

// P_MusicsBio: a text about the composer. Vtables at VA 0x110e3570, 0x110e3554 and 0x110e3548.
class CComposerPage : public CMenuPage {
public:
    CComposerPage(CMenuManager *InManager);
    virtual ~CComposerPage();
    virtual bool Open(magma::Package *InPackage);
    virtual bool Close();
    virtual bool FindWidgets();
    virtual void SetTexts();

private:
    magma::Text *Infos;
};

#endif // CAMPAIGN_MENUS_SOUNDTRACK_PAGES_H
