// load_level_menu.cpp -- the page for playing a map again that the player has reached
#include "load_level_menu.h"
#include "difficulty_menu.h"
#include "map_list.h"
#include "widget_access.h"
#include "../core/app_text.h"
#include "../core/fstring_inline.h"
#include "../magma/materials.h"

// CLoadLevelPage::CLoadLevelPage
CLoadLevelPage::CLoadLevelPage(CMenuManager *InManager)
    : CMenuPage(InManager), DifficultyPage(new(L"Menus") CDifficultyPage(InManager)), Maps(0), Map(0), Info(0),
      Rating(0), TimePlayed(0)
{
}

// CLoadLevelPage::Close
bool CLoadLevelPage::Close()
{
    if (bOpened) {
        CMenuPage::Close();
        Maps = 0;
        DifficultyPage->Close();
        bOpened = false;
    }
    return true;
}

// CLoadLevelPage::~CLoadLevelPage
CLoadLevelPage::~CLoadLevelPage()
{
    Close();
    delete DifficultyPage;
    DifficultyPage = 0;
}

// CLoadLevelPage::Open
bool CLoadLevelPage::Open(magma::Package *InPackage)
{
    if (bOpened)
        return true;
    bool bResult = false;
    if (CMenuPage::Open(InPackage)) {
        bResult = true;
        Maps->SetSelectionFlags(true, true);
        Maps->pressesOnDblClick = true;
        DifficultyPage->Open(InPackage);
    }
    bOpened = bResult;
    return bResult;
}

// CLoadLevelPage::SetTexts
void CLoadLevelPage::SetTexts()
{
    SetWidgetText(Page, "L_Title", L"MenuLoadGame", L"Title", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "B_LoadSave", L"MenuLoadGame", L"Saves", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "A_press", L"MenuLoadGame", L"Missions", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "B_Load", L"MenuLoadGame", L"Load", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "L_Level", L"MenuLoadGame", L"Level", L"Localization\\PreGame_PC", true);
    magma::Area *LevelInfo = FindArea(Manager->FindPackage("Save_Load_PC"), "A_SaveInfo_level");
    if (LevelInfo)
        SetWidgetText(LevelInfo, "L_Rating", L"LOADSAVE", L"RatingInfo", L"Localization\\PreGameMenus", true);
}

// CLoadLevelPage::FindWidgets
bool CLoadLevelPage::FindWidgets()
{
    Page = (magma::Page *)Package->FindArea(::LoadLevelPage);
    if (!Page)
        return false;
    magma::Child *Child = Page->FindChild(MapListWidget);
    if (!Child)
        return false;
    Maps = (magma::List *)Child->content;
    magma::AreaInst *Instance = (magma::AreaInst *)FindContent(Page, MapArea);
    if (!Instance)
        return false;
    if (!&Instance->GetLink() || !Instance->GetLink().area)
        return false;
    Child = Instance->GetLink().area->FindChild(MapImage);
    if (!Child)
        return false;
    Map = (magma::Image *)Child->content;
    Instance = (magma::AreaInst *)FindContent(Page, InfoArea);
    if (!Instance)
        return false;
    if (!&Instance->GetLink() || !Instance->GetLink().area)
        return false;
    Info = Instance->GetLink().area;
    Rating = (magma::Text *)FindContent(Info, RatingText);
    if (!Rating)
        return false;
    TimePlayed = (magma::Text *)FindContent(Info, TimePlayedText);
    if (!TimePlayed)
        return false;
    return true;
}

// CLoadLevelPage::ShowMapImage
void CLoadLevelPage::ShowMapImage(INT MapId)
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

// CLoadLevelPage::ListMaps
void CLoadLevelPage::ListMaps()
{
    Maps->Clear();
    CPlayerProfile *Profile = Manager->Profile;
    if (Profile) {
        for (INT Index = 0; Index < Profile->Maps.Num(); Index++) {
            FMapProgress &Progress = Profile->Maps(Index);
            CMapInfo *MapInfo = Profile->GetMap(Index, false);
            if (MapInfo && Progress.Completed && !MapInfo->bCoop && !MapInfo->bHidden) {
                INT Id = MapInfo->Id;
                short Line = Maps->AddLine(*GetMapTitle(Id, 0), 0);
                SetLineNumber(Maps, Line, Index);
            }
        }
    }
}

// CLoadLevelPage::ChooseDifficulty
void CLoadLevelPage::ChooseDifficulty()
{
    CPlayerProfile *Profile = Manager->Profile;
    if (Profile) {
        INT Line = Maps->selected;
        if (Line >= 0) {
            INT Index = GetLineNumber(Maps, Line);
            if (Index >= 0 && Index < Profile->Maps.Num()) {
                DifficultyPage->PrepareMap(Index);
                DifficultyPage->Show(true);
            }
        }
    }
}

// CLoadLevelPage::OnActivate
bool CLoadLevelPage::OnActivate(magma::Widget &Widget)
{
    if (CMenuPage::OnActivate(Widget))
        return true;
    bool bHandled = false;
    if (Widget.GetId() == MapListWidget || Widget.GetId() == LoadButton) {
        ChooseDifficulty();
        bHandled = true;
    }
    Manager->bKeyHandled = bHandled;
    return bHandled;
}

// CLoadLevelPage::ClearInfo
void CLoadLevelPage::ClearInfo()
{
    Rating->SetText(L"");
    TimePlayed->SetText(L"");
    if (Map) {
        if (Map->material) {
            magma::Id Id = Map->material->id;
            Manager->Interaction->RemoveMaterial(Package, Id);
        }
        Map->SetMaterial(0);
    }
}

// CLoadLevelPage::UpdateInfo
void CLoadLevelPage::UpdateInfo()
{
    CPlayerProfile *Profile = Manager->Profile;
    if (Profile) {
        INT Line = Maps->selected;
        if (Line >= 0) {
            INT Index = GetLineNumber(Maps, Line);
            if (Index >= 0 && Index < Profile->Maps.Num()) {
                FString Text = FString::Printf(L"%u%%", Profile->Results(Index).Rating);
                Rating->SetText(*Text);
                ShowMapImage(Profile->GetMapId(Index, false));
            } else {
                ClearInfo();
            }
        }
    }
}

// CLoadLevelPage::OnSetFocus
bool CLoadLevelPage::OnSetFocus(magma::Widget &Widget)
{
    bool bHandled = false;
    magma::Id Id = Widget.id;
    if (Id == MapListWidget) {
        UpdateInfo();
        bHandled = true;
    }
    Manager->bKeyHandled = bHandled;
    return bHandled;
}

// CLoadLevelPage::OnPageActivated
bool CLoadLevelPage::OnPageActivated(magma::Page *InPage)
{
    if (InPage->id == Page->GetId()) {
        ListMaps();
        UpdateInfo();
        return true;
    }
    return false;
}
