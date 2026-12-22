// versus_mgm_manager.cpp -- base class of the Magma manager: owned objects and the page stack

#include "versus_mgm_allocator.h"
#include "versus_mgm_manager.h"
#include "versus_mgm_services.h"

// FMagmaManagerBase::FMagmaManagerBase
FMagmaManagerBase::FMagmaManagerBase()
    : Pages(true, true), CanvasWidth(640), CanvasHeight(480)
{
    CreateMgmRenderState();
    CreateMgmHandlerSet();
}

// FMagmaManagerBase::AddObject
void FMagmaManagerBase::AddObject(MgmManagedObject *Object)
{
    Objects.push_back(Object);
}

// FMagmaManagerBase::DestroyObject
void FMagmaManagerBase::DestroyObject(MgmManagedObject *&Object)
{
    Objects.remove(Object);
    delete Object;
    Object = 0;
}

// std::list<MgmManagedObject *>: the members the manager calls out of line.
template class std::list<MgmManagedObject *>;
