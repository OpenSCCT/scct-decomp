// versus_mgm_resource_name.cpp -- the names a reference in a .mgm file is read as

#include "versus_mgm_heap.h"

#include <list>
#include <string.h>

// Class and member names are invented.

class MgmArea;

// A 32-bit identifier: the checksum of a name, or the number a file gives.
struct MgmId {
    MgmId() : Value(0) {}

    unsigned int Value;
};

// A package: the areas and materials one .mgm file holds.
class MgmPackage {
public:
    MgmArea *FindArea(MgmId Id);

    unsigned char unk_00[0x40];
    MagmaString Name;
};

typedef std::list<MgmPackage *, MagmaAllocator<MgmPackage *> > MgmPackageList;

MgmPackage *FindPackage(MgmPackageList &Packages, const char *Name);

// The package and the area a link names.
class MgmResourceName {
public:
    MgmResourceName();
    bool Resolve(MgmPackage **OutPackage, MgmArea **OutArea, MgmPackage *Package,
        MgmPackageList &Packages);

    MgmId Id;
    MagmaString PackageName;
};

// MgmResourceName::Resolve: a name without an area resolves to the package alone.
bool MgmResourceName::Resolve(MgmPackage **OutPackage, MgmArea **OutArea, MgmPackage *Package,
    MgmPackageList &Packages)
{
    *OutPackage = 0;
    *OutArea = 0;
    if (_stricmp(PackageName.c_str(), Package->Name.c_str()) == 0)
        *OutPackage = Package;
    else
        *OutPackage = FindPackage(Packages, PackageName.c_str());
    if (PackageName.size() && !*OutPackage)
        return false;
    if (!Id.Value)
        return true;
    *OutArea = *OutPackage ? (*OutPackage)->FindArea(Id) : 0;
    return *OutArea != 0;
}

// MgmResourceName::MgmResourceName
MgmResourceName::MgmResourceName()
{
}
