// loading_page_map.cpp -- what the loading page shows of a map
#include "loading_page.h"
#include "map_list.h"
#include "../core/app_text.h"
#include "../core/fstring_inline.h"
#include "../engine/map_names.h"

// VIEW: part of CMapInfo, to be joined with map_list.h
class CMapPicture : public CMapInfo {
public:
    FString GetLoadingScreen(UBOOL bFullPath) const;    // 0x1e8660
};

extern const TCHAR *LoadingTexts;                   // Localization\LoadingScreens
extern const TCHAR *LoadingFolder;                  // GenLoadings
extern const TCHAR *MenuLoading1;                   // Menu_loading_1
extern const TCHAR *MenuLoading2;                   // Menu_loading_2

// Finds a material of a package by its name.
magma::Material *FindMgmMaterial(magma::Package *Package, const char *Name);        // 0x10d610

// CLoadingScreen::SetMap: shows the pictures and the texts of a map; class and method names are invented
void CLoadingScreen::SetMap(const FString &MapName)
{
    FString Name = RemoveMapExtension(MapName);
    CMapInfo *Map = GMapList.Find(*Name);
    if (!Map)
        return;
    FString Picture = ((CMapPicture *)Map)->GetLoadingScreen(true);
    FString ImageName(L"loadings_");
    if (appStrcmp(*Map->ImageName, L""))
        ImageName += *Map->ImageName;
    else
        ImageName = L"";
    FString Name1 = Picture + L"_1";
    FString Name2 = Picture + L"_2";
    USCMagmaInteraction *Interaction = Manager->GetInteraction();
    if (!Interaction)
        return;
    FString File(LoadingFolder);
    File += *Name1;
    bool bFound = Interaction->AddMaterial(Package, appToAnsi(*Name1), appToAnsi(*File), 0);
    File = LoadingFolder;
    File += *Name2;
    bFound &= Interaction->AddMaterial(Package, appToAnsi(*Name2), appToAnsi(*File), 0);
    if (ImageName != L"") {
        FString ImageFile(L"Maps\\");
        ImageFile += *ImageName;
        Interaction->AddMaterial(Package, appToAnsi(*ImageName), appToAnsi(*ImageFile), 0);
    }
    if (!bFound) {
        File = LoadingFolder;
        File += MenuLoading1;
        Interaction->AddMaterial(Package, appToAnsi(MenuLoading1), appToAnsi(*File), 0);
        File = LoadingFolder;
        File += MenuLoading2;
        Interaction->AddMaterial(Package, appToAnsi(MenuLoading2), appToAnsi(*File), 0);
        View1->SetVisible(true);
        View2->SetVisible(true);
        View3->SetVisible(false);
        Image1->SetMaterial(Package->FindMaterial(appToAnsi(*Name1)));
        Image2->SetMaterial(Package->FindMaterial(appToAnsi(*Name2)));
        MapView->SetVisible(false);
        MapImage->SetMaterial(0);
    } else {
        View1->SetVisible(true);
        View2->SetVisible(true);
        View3->SetVisible(false);
        Image1->SetMaterial(Package->FindMaterial(appToAnsi(*Name1)));
        Image2->SetMaterial(Package->FindMaterial(appToAnsi(*Name2)));
        if (ImageName != L"") {
            MapView->SetVisible(true);
            MapImage->SetMaterial(FindMgmMaterial(Package, appToAnsi(*ImageName)));
        } else {
            MapView->SetVisible(false);
            MapImage->SetMaterial(0);
        }
    }
    ShowMapTexts(MapName);
}
