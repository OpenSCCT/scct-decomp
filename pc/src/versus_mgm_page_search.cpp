// versus_mgm_page_search.cpp -- finds owners in the loaded files and prepares a page's focus

#include "versus_mgm_heap.h"
#include "versus_mgm_package.h"

class MgmChild;

typedef std::list<MgmArea *, MagmaAllocator<MgmArea *> > MgmAreaList;
typedef std::list<MgmPackage *, MagmaAllocator<MgmPackage *> > MgmPackageList;

extern "C" unsigned char __cdecl eligible_type(const MgmElement *Element);

MgmChild *FindMgmChild(MgmArea *Area, const char *Name);

// FindAreaOfElement
MgmArea *FindAreaOfElement(MgmAreaList &Areas, MgmArea *First, MgmElement *Element)
{
    if (First) {
        std::vector<MgmElement *, MagmaAllocator<MgmElement *> >::iterator It;
        for (It = First->Elements.begin(); It != First->Elements.end(); ++It)
            if (*It == Element)
                return First;
    }
    for (MgmAreaList::iterator Area = Areas.begin(); Area != Areas.end(); ++Area) {
        if (*Area != First) {
            std::vector<MgmElement *, MagmaAllocator<MgmElement *> >::const_iterator It;
            for (It = (*Area)->Elements.begin(); It != (*Area)->Elements.end(); ++It)
                if (*It == Element)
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

// The element at a place in a page's list.
inline MgmElement *GetElement(const MgmPage *Page, INT Index)
{
    return Page->Elements[Index];
}

// LinkNeighbors
void LinkNeighbors(MgmPage *Page)
{
    for (INT i = 0; i < (INT)Page->Elements.size(); i++) {
        if (eligible_type(GetElement(Page, i))) {
            MgmWidget *Widget = (MgmWidget *)GetElement(Page, i);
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
    for (i = 0; i < (INT)Page->Elements.size(); i++) {
        if (eligible_type(GetElement(Page, i))) {
            MgmWidget *Widget = (MgmWidget *)GetElement(Page, i);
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
        for (i = 0; i < (INT)Page->Elements.size(); i++) {
            if (eligible_type(GetElement(Page, i))) {
                MgmWidget *Widget = (MgmWidget *)GetElement(Page, i);
                if (Widget != Page->Focused && Widget->bFocused && Widget->bEnabled)
                    Widget->EndFocus();
            }
        }
        Page->Focused->BeginFocus(0);
    }
}
