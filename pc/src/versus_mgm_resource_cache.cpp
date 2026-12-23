// versus_mgm_resource_cache.cpp -- the Magma library's cache of loaded fonts

#include "versus_magma_library.h"
#include "versus_mgm_globals.h"
#include <string.h>

// MgmFontCache::MgmFontCache
MgmFontCache::MgmFontCache(MgmFontFactory *InFactory)
    : Factory(InFactory)
{
}

// MgmFontCache::~MgmFontCache
MgmFontCache::~MgmFontCache()
{
    delete Factory;
}

// MgmFontCache::Create
MgmFontBase *MgmFontCache::Create(INT Kind)
{
    return Factory->Create(Kind);
}

// MgmFontCache::Find: the font with this name, or none.
MgmFontReference MgmFontCache::Find(const char *Name)
{
    for (MgmFontVector::iterator It = Fonts.begin(); It != Fonts.end(); ++It) {
        if (_stricmp((*It)->Name, Name) == 0)
            return *It;
    }
    return 0;
}

// MgmFontCache::Load: makes a font, loads it and keeps it when that succeeds.
MgmFontReference MgmFontCache::Load(const char *Name, INT Kind, MgmPackage *Package)
{
    MgmFontReference Font = Factory->Create(Kind);
    if (!Font.Object || !Font->Load(Directory.c_str(), Name, Package))
        return 0;
    Fonts.push_back(Font);
    return Font;
}

// MgmFontCache::Get: the font with this name, loaded on first use.
MgmFontReference MgmFontCache::Get(const char *Name, INT Kind, MgmPackage *Package)
{
    MgmFontReference Font = Find(Name);
    if (Font.Object)
        return Font;
    return Load(Name, Kind, Package);
}

// MgmFontCache::RemoveUnused: drops every font nobody else refers to.
void MgmFontCache::RemoveUnused()
{
    MgmFontVector::iterator It = Fonts.begin();
    while (It != Fonts.end()) {
        if ((*It)->References > 1)
            ++It;
        else
            It = Fonts.erase(It);
    }
}

// CreateMgmFontCache
void CreateMgmFontCache(MgmFontFactory *Factory)
{
    GMgmFontCache = new MgmFontCache(Factory);
}

// MagmaShutdownB
void MagmaShutdownB()
{
    delete GMgmFontCache;
    GMgmFontCache = 0;
}
