// versus_mgm_file_create.cpp -- makes an empty Magma package with a name

#include "versus_magma_library.h"
#include "versus_mgm_factory.h"

// MgmObjectFactory::CreatePackage
MgmPackage *MgmObjectFactory::CreatePackage(const char *Name)
{
    return new MgmPackage(Name);
}
