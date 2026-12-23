// versus_mgm_manager_load_file.cpp -- loads a menu file and gives it to the Magma manager

#include "versus_magma_library.h"
#include <memory>

#include "versus_mgm_draw_state.h"
#include "versus_mgm_globals.h"

// FMagmaManagerBase::LoadPackage
MgmPackage *FMagmaManagerBase::LoadPackage(const char *Directory, const char *Name)
{
    MgmPackage *Package = GetMgmObjectFactory()->CreatePackage(Name);
    if (!Package)
        return 0;

    std::auto_ptr<MgmPackageReader> Reader(
        GetMgmObjectFactory()->CreateReader(Package, Directory, Packages));
    if (!Reader.get())
        return 0;
    if (!Reader->Load(Name))
        return 0;

    Package->Accept(*Reader);
    Packages.push_back(Package);
    GMgmRenderState->SetCanvasSize(Package->GetPageWidth(), Package->GetPageHeight());
    return Package;
}
