// versus_mgm_page_search.cpp -- finds owners in the loaded files and prepares a page's focus

#include "versus_mgm_heap.h"
#include "versus_mgm_files.h"
#include "versus_mgm_children.h"
#include <algorithm>


typedef std::list<MgmArea *, MagmaAllocator<MgmArea *> > MgmAreaList;

extern "C" unsigned char __cdecl eligible_type(const MgmChild *Child);


// FindAreaOfChild
MgmArea *FindAreaOfChild(MgmAreaList &Areas, MgmArea *First, MgmChild *Child)
{
    if (First) {
        MgmChildVector::iterator It;
        for (It = First->Children.begin(); It != First->Children.end(); ++It)
            if (*It == Child)
                return First;
    }
    for (MgmAreaList::iterator Area = Areas.begin(); Area != Areas.end(); ++Area) {
        if (*Area != First) {
            MgmChildVector::const_iterator It;
            for (It = (*Area)->Children.begin(); It != (*Area)->Children.end(); ++It)
                if (*It == Child)
                    return *Area;
        }
    }
    return 0;
}

// FindPackageOfMaterial
MgmPackage *FindPackageOfMaterial(MgmPackageList &Packages, MgmPackage *First,
    MgmMaterial *Material)
{
    if (First && std::find(First->Materials.begin(), First->Materials.end(), Material)
        != First->Materials.end())
        return First;
    for (MgmPackageList::iterator It = Packages.begin(); It != Packages.end(); ++It) {
        if (*It != First && std::find((*It)->Materials.begin(), (*It)->Materials.end(), Material)
            != (*It)->Materials.end())
            return *It;
    }
    return 0;
}

// LinkNeighbors
void LinkNeighbors(MgmPage *Page)
{
    for (INT i = 0; i < (INT)Page->Children.size(); i++) {
        if (eligible_type(Page->GetElement(i))) {
            MgmWidget *Widget = (MgmWidget *)Page->GetElement(i);
            for (INT j = 0; j < MGMDIR_Count; j++)
                Widget->Neighbors[j] = (MgmWidget *)FindMgmChild(Page,
                    Widget->NeighborNames[j].c_str());
            Widget->ClearNeighborNames();
        }
    }
}

// SelectDefaultWidget
void SelectDefaultWidget(MgmPage *Page)
{
    bool bFound = false;
    MgmWidget *FirstEnabled = 0;
    INT i;
    Page->Focused = 0;
    for (i = 0; i < (INT)Page->Children.size(); i++) {
        if (eligible_type(Page->GetElement(i))) {
            MgmWidget *Widget = (MgmWidget *)Page->GetElement(i);
            if (Widget->bDefault && !bFound && Widget->bEnabled) {
                Page->Focused = Widget;
                bFound = true;
            }
            if (!FirstEnabled && Widget->bEnabled)
                FirstEnabled = Widget;
        }
    }
    if (!bFound && FirstEnabled)
        Page->Focused = FirstEnabled;
    if (Page->Focused) {
        for (i = 0; i < (INT)Page->Children.size(); i++) {
            if (eligible_type(Page->GetElement(i))) {
                MgmWidget *Widget = (MgmWidget *)Page->GetElement(i);
                if (Widget != Page->Focused && Widget->bFocused && Widget->bEnabled)
                    Widget->EndFocus();
            }
        }
        Page->Focused->BeginFocus(0);
    }
}
