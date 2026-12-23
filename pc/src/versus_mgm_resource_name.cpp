// versus_mgm_resource_name.cpp -- the names a reference in a .mgm file is read as

#include "versus_mgm_heap.h"

#include <string.h>
#include "versus_mgm_files.h"

// Class and member names are invented.


// MgmResourceName::Resolve: a name without an area resolves to the package alone.
bool MgmResourceName::Resolve(MgmPackage **OutPackage, MgmArea **OutArea, MgmPackage *Package,
    MgmPackageList &Packages)
{
    *OutPackage = 0;
    *OutArea = 0;
    if (_stricmp(PackageName.c_str(), Package->Name.c_str()) == 0)
        *OutPackage = Package;
    else
        *OutPackage = FindMgmPackage(Packages, PackageName.c_str());
    if (PackageName.size() && !*OutPackage)
        return false;
    if (!AreaId.Value)
        return true;
    *OutArea = *OutPackage ? (*OutPackage)->FindArea(AreaId) : 0;
    return *OutArea != 0;
}

// MgmResourceName::MgmResourceName
MgmResourceName::MgmResourceName()
{
}
