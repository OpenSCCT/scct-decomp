// lookups.cpp -- finding an object of a menu by its ID

#include "files.h"
#include "children.h"

// MgmPackage::FindArea
MgmArea *MgmPackage::FindArea(MgmId Id)
{
    MgmAreaVector::iterator End = Areas.end();
    for (MgmAreaVector::iterator It = Areas.begin(); It != End; ++It) {
        if ((*It)->GetId() == Id)
            return *It;
    }
    return 0;
}

// MgmArea::FindChild
MgmChild *MgmArea::FindChild(MgmId Id)
{
    MgmChildVector::iterator End = Children.end();
    for (MgmChildVector::iterator It = Children.begin(); It != End; ++It) {
        if ((*It)->GetId() == Id)
            return *It;
    }
    return 0;
}

// FindMgmMaterial
MgmMaterial *FindMgmMaterial(MgmPackage *Package, const char *Name)
{
    return Package->FindMaterial(MgmNameId(Name));
}

// MgmPackage::FindMaterial
MgmMaterial *MgmPackage::FindMaterial(MgmId Id)
{
    MgmMaterialVector::iterator End = Materials.end();
    for (MgmMaterialVector::iterator It = Materials.begin(); It != End; ++It) {
        if ((*It)->GetId() == Id)
            return *It;
    }
    return 0;
}
