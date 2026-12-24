// resource_name.cpp -- finds the area that a link was read from
#include "package.h"
#include <string.h>

namespace magma {

// ResourceName::Resolve
bool ResourceName::Resolve(Package **outPackage, Area **outArea, Package *package, const PackageList &packages) const
{
    *outPackage = 0;
    *outArea = 0;
    if (_stricmp(packageName.c_str(), package->name.c_str()) == 0)
        *outPackage = package;
    else
        *outPackage = FindPackage(packages, packageName.c_str());
    if (!packageName.empty() && !*outPackage)
        return false;
    if (areaId.value == 0)
        return true;
    *outArea = *outPackage ? (*outPackage)->FindArea(areaId) : 0;
    return *outArea != 0;
}

// ResourceName::ResourceName
ResourceName::ResourceName()
{
}

} // namespace magma
