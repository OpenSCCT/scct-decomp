// versus_mgm_host_creators.cpp -- the reader and the contents the MGM library makes itself

#include "versus_magma_library.h"
#include "versus_mgm_reader.h"

// MgmReaderFactory::CreateReader
MgmPackageReader *MgmReaderFactory::CreateReader(MgmPackage *Package, const char *Directory,
    MgmPackageList &Packages)
{
    return new MgmFileReader(Package, Directory, Packages);
}

// MgmContentFactory::CreateText
MgmContent *MgmContentFactory::CreateText()
{
    return new MgmText;
}

// MgmContentFactory::CreateRectContent
MgmContent *MgmContentFactory::CreateRectContent()
{
    return new MgmRectContent;
}
