// soundtrack_pages.cpp -- the page that plays the soundtrack and the page about its composer
#include "soundtrack_pages.h"
#include "widget_access.h"
#include "../actor/pawns.h"
#include "../core/app_text.h"

FString GetMapTitle(INT MapId, UBOOL bAll);     // 0x2736c0

// CSongListPage::CSongListPage
CSongListPage::CSongListPage(CMenuManager *InManager)
    : CMenuPage(InManager), Songs(0), MapColumn(-1), SongColumn(-1)
{
}

// CSongListPage::SetTexts
void CSongListPage::SetTexts()
{
    SetWidgetText(Page, "L_Title", L"MenuSoundtrack", L"Title", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "B_Play", L"MenuSoundtrack", L"Play", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "L_UnlockedTitle", L"MenuSoundtrack", L"UnlockedMusic", L"Localization\\PreGame_PC", true);
}

// CSongListPage::Close
bool CSongListPage::Close()
{
    if (bOpened) {
        CMenuPage::Close();
        Songs = 0;
        MapColumn = -1;
        SongColumn = -1;
    }
    return true;
}

// CSongListPage::~CSongListPage
CSongListPage::~CSongListPage()
{
    Close();
}

// CSongListPage::Open
bool CSongListPage::Open(magma::Package *InPackage)
{
    if (bOpened)
        return true;
    bool bResult = false;
    if (CMenuPage::Open(InPackage)) {
        MapColumn = Songs->AddColumn(MapNameColumn);
        SongColumn = Songs->AddColumn(SongNameColumn);
        Songs->pressesOnDblClick = true;
        Songs->SetSelectionFlags(true, true);
        bResult = true;
    }
    bOpened = bResult;
    return bResult;
}

// CSongListPage::PlaySong
void CSongListPage::PlaySong(INT Index)
{
    if (Index >= 0) {
        USCMagmaInteractionPREGame *Interaction = (USCMagmaInteractionPREGame *)Manager->Interaction;
        if (Interaction && Index < Interaction->m_arrSoundtrackList.Num()) {
            USound *Song = Interaction->m_arrSoundtrackList(Index).m_sndSong;
            if (Song && Manager->GetAudio()) {
                Manager->GetAudio()->StopAllSoundsType(4);
                Manager->GetAudio()->PlaySound(Manager->GetController()->Pawn, Song, 4, 0, 0, 0, 0);
            }
        }
    }
}

// CSongListPage::FindWidgets
bool CSongListPage::FindWidgets()
{
    Page = (magma::Page *)Package->FindArea(::SongListPage);
    if (!Page)
        return false;
    magma::Child *Child = Page->FindChild(SongList);
    if (!Child)
        return false;
    Songs = (magma::List *)Child->content;
    return true;
}

// CSongListPage::Fill: a song can be played when its map is finished
void CSongListPage::Fill()
{
    CPlayerProfile *Profile = Manager->Profile;
    if (Profile) {
        USCMagmaInteractionPREGame *Interaction = (USCMagmaInteractionPREGame *)Manager->Interaction;
        if (Interaction) {
            Songs->Clear();
            for (INT i = 0; i < Interaction->m_arrSoundtrackList.Num(); i++) {
                FSongData &Song = Interaction->m_arrSoundtrackList(i);
                INT Map = Profile->FindMap(Song.m_iMapId, 0);
                if (Map >= 0) {
                    INT Line = Songs->AddLine(L"Error", 0);
                    Songs->SetCellText(Line, MapColumn, *GetMapTitle(Song.m_iMapId, 0));
                    Songs->SetCellText(Line, SongColumn, Localize(L"MenuExtras", *Song.m_strSongName,
                                                                  L"Localization\\PreGame_PC", 0, 0, 1));
                    if (Line >= 0 && !Profile->Maps(Map).Completed)
                        Songs->DisableLine(Line);
                }
            }
            if (Songs->IsLineDisabled(0))
                Songs->SetSelectionFlags(false, false);
            else
                Songs->SetSelectionFlags(true, true);
        }
    }
}

// CSongListPage::OnActivate
bool CSongListPage::OnActivate(magma::Widget &Widget)
{
    if (CMenuPage::OnActivate(Widget))
        return true;
    if (Widget.GetId() == PlayButton || Widget.GetId() == SongList) {
        INT Line = Songs->selected;
        if (Line >= 0 && !Songs->IsLineDisabled(Line))
            PlaySong(Line);
    }
    Manager->bKeyHandled = false;
    return false;
}

// CSongListPage::OnPageActivated
bool CSongListPage::OnPageActivated(magma::Page *InPage)
{
    if (InPage->id == Page->GetId()) {
        Fill();
        return true;
    }
    return false;
}

// CComposerPage::CComposerPage
CComposerPage::CComposerPage(CMenuManager *InManager)
    : CMenuPage(InManager)
{
}

// CComposerPage::Open
bool CComposerPage::Open(magma::Package *InPackage)
{
    if (bOpened)
        return true;
    bool bResult = false;
    if (CMenuPage::Open(InPackage))
        bResult = true;
    bOpened = bResult;
    return bResult;
}

// CComposerPage::Close
bool CComposerPage::Close()
{
    if (bOpened)
        CMenuPage::Close();
    return true;
}

// CComposerPage::~CComposerPage
CComposerPage::~CComposerPage()
{
    Close();
}

// CComposerPage::FindWidgets
bool CComposerPage::FindWidgets()
{
    Page = (magma::Page *)Package->FindArea(::ComposerPage);
    if (!Page)
        return false;
    Infos = (magma::Text *)FindContent(Page, InfosText);
    return Infos ? true : false;
}
