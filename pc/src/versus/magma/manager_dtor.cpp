// manager_dtor.cpp -- destructor of the Magma manager base class

#include "interface/library.h"
#include "magma_globals.h"

// FMagmaManagerBase::~FMagmaManagerBase
FMagmaManagerBase::~FMagmaManagerBase()
{
    for (MgmPackageList::iterator It = Packages.begin(); It != Packages.end(); ++It)
        delete *It;
    Packages.clear();
    DestroyMgmRenderState();
    DestroyMgmTimings();
}
