// file_create.cpp -- makes an empty Magma package with a name

#include "interface/library.h"
#include "factory.h"

// MgmObjectFactory::CreatePackage
MgmPackage *MgmObjectFactory::CreatePackage(const char *Name)
{
    return new MgmPackage(Name);
}
