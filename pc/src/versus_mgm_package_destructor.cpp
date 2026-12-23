// versus_mgm_package_destructor.cpp -- releases a loaded Magma menu file

#include "versus_mgm_heap.h"
#include "versus_mgm_files.h"

// MgmPackage::~MgmPackage
MgmPackage::~MgmPackage()
{
    INT i;
    for (i = 0; i < Areas.size(); i++)
        delete Areas[i];
    Areas.clear();
    for (i = 0; i < Materials.size(); i++)
        delete Materials[i];
    Materials.clear();
    Fonts.clear();
    GetMgmFontCache()->RemoveUnused();
    for (MgmFontMap::iterator It = FontSubstitutes.begin(); It != FontSubstitutes.end(); ++It)
        delete It->second;
    FontSubstitutes.clear();
}
