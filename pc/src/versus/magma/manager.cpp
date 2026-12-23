// manager.cpp -- base class of the Magma manager: owned objects and the page stack
#include "magma_allocator.h"
#include "magma_globals.h"
#include "interface/library.h"
#include "reader.h"

// The members of the package list that the manager calls out of line.
template class std::list<MgmPackage *, MagmaAllocator<MgmPackage *> >;

// FMagmaManagerBase::~FMagmaManagerBase
FMagmaManagerBase::~FMagmaManagerBase()
{
    for (MgmPackageList::iterator It = Packages.begin(); It != Packages.end(); ++It)
        delete *It;
    Packages.clear();
    DestroyMgmRenderState();
    DestroyMgmTimings();
}

// SetMgmMenuSystem
void SetMgmMenuSystem(FMagmaManager *MenuSystem)
{
    GMgmMenuSystem = MenuSystem;
}

// SetMgmSoundPlayer
void SetMgmSoundPlayer(MgmSoundPlayer *Player)
{
    GMgmSoundPlayer = Player;
}

// CreateMgmTimings
void CreateMgmTimings()
{
    GMgmTimings = new MgmTimingTable;
}

// FMagmaManagerBase::UnloadPackage
void FMagmaManagerBase::UnloadPackage(MgmPackage *&Package)
{
    Packages.remove(Package);
    delete Package;
    Package = 0;
}

// FMagmaManagerBase::FMagmaManagerBase
FMagmaManagerBase::FMagmaManagerBase()
    : Pages(true, true), CanvasWidth(640), CanvasHeight(480)
{
    CreateMgmRenderState();
    CreateMgmTimings();
}

// GetMgmObjectFactory
MgmObjectFactory *GetMgmObjectFactory()
{
    return GMgmObjectFactory;
}

// MgmReaderFactory::CreateReader
MgmPackageReader *MgmReaderFactory::CreateReader(MgmPackage *Package, const char *Directory,
    MgmPackageList &Packages)
{
    return new MgmFileReader(Package, Directory, Packages);
}

// GetMgmHost
MgmHost *GetMgmHost()
{
    return GMgmHost;
}

// SetMgmHost
void SetMgmHost(MgmHost *Host)
{
    GMgmHost = Host;
}

// GetMgmFontCache
MgmFontCache *GetMgmFontCache()
{
    return GMgmFontCache;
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
