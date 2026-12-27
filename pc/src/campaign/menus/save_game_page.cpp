// save_game_page.cpp -- the page for saving the running game
#include "save_game_page.h"
#include "map_list.h"
#include "widget_access.h"
#include "../core/app_text.h"
#include "../core/fstring_inline.h"
#include "../actor/level_infos.h"
#include "../level/level.h"

bool IsFileNameKey(const magma::KeyEvent &Event);           // 0x1d4b10

// CSaveGamePage::Open
bool CSaveGamePage::Open(magma::Package *InPackage)
{
    if (bOpened)
        return true;
    bool bResult = false;
    if (CSaveListPage::Open(InPackage)) {
        NameBox->filter = IsFileNameKey;
        bResult = true;
    }
    bOpened = bResult;
    return bResult;
}

// CSaveGamePage::SetTexts
void CSaveGamePage::SetTexts()
{
    CSaveListPage::SetTexts();
    SetWidgetText(Page, "L_Title", L"MenuSaveGame", L"Title", L"Localization\\PreGame_PC", true);
}

// CSaveGamePage::Close
bool CSaveGamePage::Close()
{
    if (!bOpened)
        return true;
    NameBox = 0;
    return CSaveListPage::Close();
}

// CSaveGamePage::Show
void CSaveGamePage::Show(bool bShow)
{
    if (bShow)
        CreateButton->SetEnabled(true);
    CSaveListPage::Show(bShow);
}

// CSaveGamePage::OnPageDeactivated
bool CSaveGamePage::OnPageDeactivated(magma::Page *InPage)
{
    APlayerController *Controller = Manager->GetController();
    Controller->bBlockInput = 0;
    Controller->translateMagmaKeys = 1;
    return false;
}

// CSaveGamePage::SaveGame
void CSaveGamePage::SaveGame(const FString &Name)
{
    if (IsShown()) {
        CProfileManager *Profiles = (CProfileManager *)Manager->GetEngine()->m_pProfileManager;
        if (Manager->Profile) {
            UBOOL bSaved = Profiles->SaveGame(Manager->ProfileName, Manager->Profile, Name);
            ((CGameMenuManager *)Manager)->CloseSaveGamePage(1);
            if (!bSaved)
                Manager->VirtualSlot7(19, 1, *Name);
        }
    }
}

// CSaveGamePage::OnMessageAccepted
void CSaveGamePage::OnMessageAccepted(INT Message)
{
    CSaveListPage::OnMessageAccepted(Message);
    if (Message == MESSAGE_Overwrite)
        SaveGame(NewName);
}

// CSaveGamePage::OnKillFocus
bool CSaveGamePage::OnKillFocus(magma::Widget &Widget)
{
    if (Widget.GetId() == NameEditBox) {
        APlayerController *Controller = Manager->GetController();
        Controller->bBlockInput = 0;
        Controller->translateMagmaKeys = 1;
        return true;
    }
    return false;
}

// CSaveGamePage::FindWidgets
bool CSaveGamePage::FindWidgets()
{
    if (CSaveListPage::FindWidgets()) {
        NameBox = (magma::EditBox *)Page->FindChild(NameEditBox)->content;
        return true;
    }
    return false;
}

// CSaveGamePage::CSaveGamePage
CSaveGamePage::CSaveGamePage(CMenuManager *InManager) : CSaveListPage(InManager, ::SaveGamePage), NameBox(0)
{
}

// CSaveGamePage::~CSaveGamePage
CSaveGamePage::~CSaveGamePage()
{
    Close();
}

// CSaveGamePage::GetTypedName
UBOOL CSaveGamePage::GetTypedName(FString &Name)
{
    magma::WideString Text = NameBox->text;
    if (!Text.empty()) {
        Name = Text.c_str();
        for (INT Last = Name.Len() - 1; Last >= 0; Last--) {
            if (Name.Mid(Last) != L" ")
                break;
            Name = Name.Left(Last);
        }
        return Name.Num() != 0;
    }
    return 0;
}

// CSaveGamePage::OnActivate
bool CSaveGamePage::OnActivate(magma::Widget &Widget)
{
    if (CSaveListPage::OnActivate(Widget))
        return true;
    bool bHandled = false;
    NewName = L"";
    if (Widget.GetId() == CreateButton->GetId() || Widget.GetId() == NameEditBox) {
        FString Name;
        if (GetTypedName(Name)) {
            if (FindSave(Name) != -1) {
                NewName = Name;
                ShowMessage(MESSAGE_Overwrite, Localize(L"MenuSaveGame", L"Title", L"Localization\\PreGame_PC", 0, 0, 1),
                            Localize(L"MenuSaveGame", L"WarningOverwriteExistingSaveGame", L"Localization\\PreGame_PC", 0, 0, 1), 8, 0);
            } else {
                SaveGame(Name);
            }
        } else {
            ShowMessage(MESSAGE_NoName, Localize(L"MenuSaveGame", L"Title", L"Localization\\PreGame_PC", 0, 0, 1),
                        Localize(L"MenuSaveGame", L"WaringNoSaveGameName", L"Localization\\PreGame_PC", 0, 0, 1), 2, 0);
        }
        bHandled = true;
    } else if (Widget.GetId() == SaveGameList) {
        FString Name;
        if (GetSelectedLine() >= 0 && GetTypedName(Name)) {
            NewName = Name;
            ShowMessage(MESSAGE_Overwrite, Localize(L"MenuSaveGame", L"Title", L"Localization\\PreGame_PC", 0, 0, 1),
                        Localize(L"MenuSaveGame", L"WarningOverwriteExistingSaveGame", L"Localization\\PreGame_PC", 0, 0, 1), 8, 0);
        }
        bHandled = true;
    }
    Manager->bKeyHandled = bHandled;
    return bHandled;
}

// CSaveGamePage::UpdateInfo
void CSaveGamePage::UpdateInfo()
{
    CSaveListPage::UpdateInfo();
    INT Line = GetSelectedLine();
    if (Line >= 0)
        NameBox->SetText(magma::WideString(Saves->GetCellText(Line, NameColumn)));
}

// CSaveGamePage::OnPageActivated: the name of the map stands in the box at first
bool CSaveGamePage::OnPageActivated(magma::Page *InPage)
{
    if (InPage->id == Page->GetId()) {
        CMapInfo *MapInfo = GMapList.GetCurrent();
        if (MapInfo) {
            FString Title = GetMapTitle(MapInfo->Id, 0);
            NameBox->SetText(magma::WideString(*Title));
            if (MapName) {
                INT Id = MapInfo->Id;
                MapName->SetText(*GetMapTitle(Id, 0));
            }
            if (Difficulty) {
                ALevelInfo *LevelInfo = Manager->GetEngine()->GLevel->GetLevelInfo();
                Difficulty->SetText(*GetDifficultyName(LevelInfo->m_eMissionDifficulty, 0));
            }
            ShowMapImage(MapInfo->Id);
        }
    }
    return false;
}

