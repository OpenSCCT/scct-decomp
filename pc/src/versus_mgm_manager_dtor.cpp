// versus_mgm_manager_dtor.cpp -- destructor of the Magma manager base class

#include "versus_magma_library.h"
#include "versus_mgm_manager.h"
#include "versus_mgm_services.h"

// FMagmaManagerBase::~FMagmaManagerBase
FMagmaManagerBase::~FMagmaManagerBase()
{
    for (std::list<MgmManagedObject *>::iterator It = Objects.begin(); It != Objects.end(); ++It)
        delete *It;
    Objects.clear();
    DestroyMgmRenderState();
    DestroyMgmHandlerSet();
}
