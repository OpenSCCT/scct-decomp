// versus_mgm_package.cpp -- constructor, objects and texture set of a loaded Magma menu file

#include "versus_mgm_heap.h"
#include "versus_mgm_package.h"

// MgmPackage::MgmPackage
MgmPackage::MgmPackage(const MagmaString &InFileName)
    : FileName(InFileName), Set(0), Width(640), Height(480)
{
    Areas.clear();
    Materials.clear();
}

// MgmPackage::ChangeSet
void MgmPackage::ChangeSet(INT NewSet)
{
    for (MgmMaterialVector::iterator It = Materials.begin(); It != Materials.end(); ++It)
        (*It)->ChangeSet(NewSet, Set);
    Set = NewSet;
}

// MgmPackage::FindObject
MgmObject *MgmPackage::FindObject(const char *Name)
{
    MgmObjectMap::iterator It = Objects.find(Name);
    if (It != Objects.end())
        return It->second;
    return 0;
}

// MgmPackage::FindResource
void *MgmPackage::FindResource(const char *Name)
{
    MgmObject *Object = FindObject(Name);
    if (Object)
        return Object;
    for (MgmResourceVector::iterator It = Resources.begin(); It != Resources.end(); ++It)
        if (_stricmp(It->Object->Name, Name) == 0)
            return It->Object;
    return 0;
}

// MgmPackage::AddObject
void MgmPackage::AddObject(const char *Name, MgmObject *Object)
{
    Objects.insert(MgmObjectMap::value_type(Name, Object));
}
