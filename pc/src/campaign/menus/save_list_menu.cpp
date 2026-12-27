// save_list_menu.cpp -- what the pages for saving and for loading a game have in common
#include "save_list_menu.h"
#include "map_list.h"
#include "widget_access.h"
#include "../core/app_text.h"
#include "../core/fstring_inline.h"
#include "../magma/materials.h"

// CSaveListPage::Close
bool CSaveListPage::Close()
{
    if (bOpened) {
        CMenuPage::Close();
        Saves->Clear();
        Saves = 0;
        Map = 0;
        MapName = 0;
        Difficulty = 0;
        Info = 0;
        CreateButton = 0;
        DeleteButton = 0;
        bOpened = false;
    }
    return true;
}

// CSaveListPage::Open
bool CSaveListPage::Open(magma::Package *InPackage)
{
    if (bOpened)
        return true;
    bool bResult = false;
    if (CMenuPage::Open(InPackage)) {
        bResult = true;
        Saves->SetSelectionFlags(true, true);
        Saves->pressesOnDblClick = true;
        NameColumn = Saves->AddColumn(NameColumnText);
        DateColumn = Saves->AddColumn(DateColumnText);
        if (Map)
            Map->SetMaterial(0);
    }
    bOpened = bResult;
    return bResult;
}

// CSaveListPage::SetTexts
void CSaveListPage::SetTexts()
{
    SetWidgetText(Page, "L_Title", L"MenuLoadGame", L"Title", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "B_LoadSave", L"MenuLoadGame", L"Saves", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "B_LoadMission", L"MenuLoadGame", L"Missions", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "B_Load", L"MenuLoadGame", L"Load", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "B_Delete", L"Misc", L"Delete", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "B_Create", L"Misc", L"Create", L"Localization\\PreGame_PC", true);
    SetWidgetText(Info, "L_Map", L"LOADSAVE", L"MissionInfo", L"Localization\\PreGameMenus", true);
    SetWidgetText(Info, "L_Difficulty", L"LOADSAVE", L"DifficultyInfo", L"Localization\\PreGameMenus", true);
    SetWidgetText(Page, "L_Name", L"MenuLoadGame", L"Name", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "L_Date_time", L"MenuLoadGame", L"DateTime", L"Localization\\PreGame_PC", true);
    magma::Area *SingleInfo = FindArea(Manager->FindPackage("Save_Load_PC"), "A_SaveInfo_single");
    if (SingleInfo) {
        SetWidgetText(SingleInfo, "L_Map", L"LOADSAVE", L"MissionInfo", L"Localization\\PreGameMenus", true);
        SetWidgetText(SingleInfo, "L_Difficulty", L"LOADSAVE", L"DifficultyInfo", L"Localization\\PreGameMenus", true);
    }
}

// CSaveListPage::GetSelectedLine
INT CSaveListPage::GetSelectedLine()
{
    return Saves->selected;
}

// CSaveListPage::DeleteSelectedGame
void CSaveListPage::DeleteSelectedGame()
{
    CProfileManager *Profiles = (CProfileManager *)Manager->GetEngine()->m_pProfileManager;
    CPlayerProfile *Profile = Manager->Profile;
    if (Profiles && Profile) {
        INT Index = Saves->selected;
        if (Index >= 0 && Index < Profile->SavedGames.Num())
            Profiles->DeleteGame(Manager->ProfileName, Profile, Index);
    }
}

// CSaveListPage::OnSetFocus
bool CSaveListPage::OnSetFocus(magma::Widget &Widget)
{
    if (Widget.GetId() == SaveListWidget) {
        UpdateInfo();
        return true;
    }
    return false;
}

// CSaveListPage::FindWidgets
bool CSaveListPage::FindWidgets()
{
    Page = (magma::Page *)Package->FindArea(PageId);
    if (!Page)
        return false;
    magma::Child *Child = Page->FindChild(SaveListWidget);
    if (!Child)
        return false;
    Saves = (magma::List *)Child->content;
    magma::AreaInst *Instance = (magma::AreaInst *)FindContent(Page, SaveMapArea);
    if (!Instance)
        return false;
    if (!&Instance->GetLink() || !Instance->GetLink().area)
        return false;
    Child = Instance->GetLink().area->FindChild(SaveMapImage);
    if (!Child)
        return false;
    Map = (magma::Image *)Child->content;
    CreateButton = (magma::Widget *)FindChild(Page, CreateWidget);
    DeleteButton = (magma::Widget *)FindChild(Page, DeleteWidget);
    Instance = (magma::AreaInst *)FindContent(Page, SaveInfoArea);
    if (!Instance)
        return false;
    if (!&Instance->GetLink() || !Instance->GetLink().area)
        return false;
    Info = Instance->GetLink().area;
    MapName = (magma::Text *)FindContent(Info, MapText);
    if (!MapName)
        return false;
    Difficulty = (magma::Text *)FindContent(Info, DifficultyText);
    if (!Difficulty)
        return false;
    return true;
}

// CSaveListPage::CSaveListPage
CSaveListPage::CSaveListPage(CMenuManager *InManager, magma::Id InPageId)
    : CMenuPage(InManager), Saves(0), Map(0), MapName(0), Difficulty(0), CreateButton(0), DeleteButton(0), Info(0),
      PageId(InPageId), NameColumn(0), DateColumn(0)
{
}

// CSaveListPage::~CSaveListPage
CSaveListPage::~CSaveListPage()
{
    Close();
}

// CSaveListPage::ListSaves
void CSaveListPage::ListSaves()
{
    if (Saves) {
        CProfileManager *Profiles = (CProfileManager *)Manager->GetEngine()->m_pProfileManager;
        CPlayerProfile *Profile = Manager->Profile;
        const FString &ProfileName = Manager->ProfileName;
        if (Profiles && Profile) {
            Saves->Clear();
            for (INT Index = 0; Index < Profile->SavedGames.Num(); Index++) {
                FSavedGame &Game = Profile->SavedGames(Index);
                FString Name(Game.Name);
                FString Year, Month, Day, Hour, Minute;
                if (Profiles->GetSaveTime(ProfileName, Game, Year, Month, Day, Hour, Minute)) {
                    FString Time =
                        FString::Printf(L"%s-%s-%s %s:%s", *Year, *Month, *Day, *Hour, *Minute);
                    INT Line = Saves->AddLine(L"YOU SHOULD NOT SEE THIS", 0);
                    Saves->SetCellText(Line, NameColumn, *Name);
                    Saves->SetCellText(Line, DateColumn, *Time);
                } else {
                    Saves->AddLine(L"", 0);
                }
            }
        }
    }
}

// CSaveListPage::ShowMapImage
void CSaveListPage::ShowMapImage(INT MapId)
{
    if (!Map)
        return;
    CMapInfo *MapInfo = GMapList.Find(MapId);
    if (!MapInfo)
        return;
    FString Name(L"load_");
    Name += *MapInfo->ImageName;
    if (Map->material) {
        magma::Id Id = Map->material->id;
        Manager->Interaction->RemoveMaterial(Package, Id);
    }
    Map->SetMaterial(0);
    if (Name.Len() > 0) {
        FString FileName(L"Maps\\");
        const TCHAR *NameText = &Name(0);
        FileName += NameText;
        const TCHAR *FileText = *FileName;
        USCMagmaInteraction *Interaction = Manager->Interaction;
        Interaction->AddMaterial(Package, appToAnsi(NameText), appToAnsi(FileText), 0);
        Map->SetMaterial(Package->FindMaterial(appToAnsi(NameText)));
    }
}

// CSaveListPage::OnActivate
bool CSaveListPage::OnActivate(magma::Widget &Widget)
{
    if (CMenuPage::OnActivate(Widget))
        return true;
    if (Widget.GetId() == DeleteWidget) {
        if (Saves->GetLineCount() > 0)
            ShowMessage(MESSAGE_DeleteGame, Localize(L"MenuLoadGame", L"DeleteSaveTitle", L"Localization\\PreGame_PC", 0, 0, 1),
                        Localize(L"MenuLoadGame", L"DeleteSaveMsg", L"Localization\\PreGame_PC", 0, 0, 1), 8, 1);
        return true;
    }
    return false;
}

// CSaveListPage::Show
void CSaveListPage::Show(bool bShow)
{
    if (bShow) {
        ListSaves();
        UpdateInfo();
    }
    CMenuPage::Show(bShow);
}

// CSaveListPage::LoadSelectedGame
void CSaveListPage::LoadSelectedGame()
{
    CProfileManager *Profiles = (CProfileManager *)Manager->GetEngine()->m_pProfileManager;
    CPlayerProfile *Profile = Manager->Profile;
    const FString &ProfileName = Manager->ProfileName;
    if (Profiles && Profile) {
        INT Index = Saves->selected;
        if (Index >= 0 && Index < Profile->SavedGames.Num() && !Profiles->LoadGame(ProfileName, Profile, Index)) {
            SaveName = Saves->GetCellText(Index, NameColumn);
            ShowMessage(MESSAGE_LoadFailed, Localize(L"LOADSAVE", L"LoadGameErrorTitle", L"Localization\\PreGame_PC", 0, 0, 1),
                        Localize(L"LOADSAVE", L"LoadGameErrorMsg", L"Localization\\PreGame_PC", 0, 0, 1), 8, 1);
        }
    }
}

// CSaveListPage::OnMessageAccepted
void CSaveListPage::OnMessageAccepted(INT Message)
{
    if (Message == MESSAGE_DeleteGame) {
        DeleteSelectedGame();
        ListSaves();
        UpdateInfo();
    } else if (Message == MESSAGE_LoadFailed) {
        if (SaveName != L"" && Manager->Profile) {
            const TCHAR *Name = *SaveName;
            CPlayerProfile *Profile = Manager->Profile;
            ((CProfileManager *)Manager->GetEngine()->m_pProfileManager)
                ->DeleteGame(Manager->ProfileName, Profile, Name);
            ListSaves();
        }
    } else if (Message == MESSAGE_LoadGame) {
        LoadSelectedGame();
    }
}

// CSaveListPage::ClearInfo
void CSaveListPage::ClearInfo()
{
    if (MapName)
        MapName->SetText(L"");
    if (Difficulty)
        Difficulty->SetText(L"");
    if (Map) {
        if (Map->material) {
            magma::Id Id = Map->material->id;
            Manager->Interaction->RemoveMaterial(Package, Id);
        }
        Map->SetMaterial(0);
    }
}

// CSaveListPage::UpdateInfo
void CSaveListPage::UpdateInfo()
{
    CPlayerProfile *Profile = Manager->Profile;
    if (Profile) {
        INT Index = Saves->selected;
        if (Index >= 0 && Index < Profile->SavedGames.Num()) {
            FSavedGame &Game = Profile->SavedGames(Index);
            CMapInfo *MapInfo = Profile->GetSavedMap(Index);
            if (MapName) {
                INT Id = MapInfo->Id;
                MapName->SetText(*GetMapTitle(Id, 0));
            }
            if (Difficulty) {
                INT Level = Game.Difficulty;
                Difficulty->SetText(*GetDifficultyName(Level, 0));
            }
            ShowMapImage(Game.MapId);
        } else {
            ClearInfo();
        }
    }
}
