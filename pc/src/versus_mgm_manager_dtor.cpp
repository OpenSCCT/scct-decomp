// versus_mgm_manager_dtor.cpp -- destructor of the Magma manager base class

#include "versus_magma_library.h"
#include "versus_mgm_globals.h"

// FMagmaManagerBase::~FMagmaManagerBase
FMagmaManagerBase::~FMagmaManagerBase()
{
    for (MgmPackageList::iterator It = Packages.begin(); It != Packages.end(); ++It)
        delete *It;
    Packages.clear();
    DestroyMgmRenderState();
    DestroyMgmTimings();
}
