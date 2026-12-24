// area_link.cpp -- a reference to an area of a package
#include "package.h"

namespace magma {

// AreaLink::SetTiming
void AreaLink::SetTiming(int type)
{
    timing = timingTable->GetTiming(type);
}

// AreaLink::SetArea
void AreaLink::SetArea(Package *inPackage, Area *inArea)
{
    package = inPackage;
    area = inArea;
    if (names) {
        names->packageName = inPackage ? inPackage->name : String("");
        names->areaId = inArea ? inArea->GetId() : Id();
    }
}

} // namespace magma
