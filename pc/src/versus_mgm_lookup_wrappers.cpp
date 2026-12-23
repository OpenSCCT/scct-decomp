#include "versus_mgm_files.h"
#include "versus_mgm_children.h"

MgmArea *FindMgmArea(MgmPackage *Package, MgmId Id)
{
    return Package->FindArea(Id);
}

MgmChild *FindMgmChild(MgmArea *Area, MgmId Id)
{
    return Area->FindChild(Id);
}

MgmArea *FindMgmArea(MgmPackage *Package, const ANSICHAR *Name)
{
    return FindMgmArea(Package, MgmNameId(Name));
}

MgmChild *FindMgmChild(MgmArea *Area, const ANSICHAR *Name)
{
    return FindMgmChild(Area, MgmNameId(Name));
}
