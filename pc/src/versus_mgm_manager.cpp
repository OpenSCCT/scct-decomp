// versus_mgm_manager.cpp -- base class of the Magma manager: owned objects and the page stack

#include "versus_mgm_allocator.h"
#include "versus_mgm_globals.h"

// FMagmaManagerBase::FMagmaManagerBase
FMagmaManagerBase::FMagmaManagerBase()
    : Pages(true, true), CanvasWidth(640), CanvasHeight(480)
{
    CreateMgmRenderState();
    CreateMgmTimings();
}

// FMagmaManagerBase::UnloadPackage
void FMagmaManagerBase::UnloadPackage(MgmPackage *&Package)
{
    Packages.remove(Package);
    delete Package;
    Package = 0;
}

// The members of the package list that the manager calls out of line.
template class std::list<MgmPackage *, MagmaAllocator<MgmPackage *> >;
