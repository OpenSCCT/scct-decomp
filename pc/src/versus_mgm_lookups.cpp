#include "versus_mgm.h"

MgmArea *MgmPackage::FindArea(MgmId Id)
{
    MgmArea **End = AreasEnd;
    for (MgmArea **It = Areas; It != End; ++It) {
        if ((*It)->GetId() == Id)
            return *It;
    }
    return 0;
}

MgmChild *MgmArea::FindChild(MgmId Id)
{
    MgmChild **End = ChildrenEnd;
    for (MgmChild **It = Children; It != End; ++It) {
        if ((*It)->GetId() == Id)
            return *It;
    }
    return 0;
}

MgmMaterial *FindMgmMaterial(MgmPackage *Package, const ANSICHAR *Name)
{
    return Package->FindMaterial(MgmNameId(Name));
}

MgmMaterial *MgmPackage::FindMaterial(MgmId Id)
{
    MgmMaterial **End = MaterialsEnd;
    for (MgmMaterial **It = Materials; It != End; ++It) {
        if ((*It)->GetId() == Id)
            return *It;
    }
    return 0;
}
