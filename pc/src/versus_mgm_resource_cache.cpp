// versus_mgm_resource_cache.cpp -- the Magma library's cache of loaded resources

#include "versus_magma_library.h"
#include "versus_mgm_resource_cache.h"
#include <string.h>

// MgmResourceCache::MgmResourceCache
MgmResourceCache::MgmResourceCache(MgmResourceFactory *InFactory)
    : Factory(InFactory)
{
}

// MgmResourceCache::~MgmResourceCache
MgmResourceCache::~MgmResourceCache()
{
    delete Factory;
}

// MgmResourceCache::Find: the resource with this name, or none.
MgmResourceReference MgmResourceCache::Find(const char *Name)
{
    for (ResourceList::iterator It = Resources.begin(); It != Resources.end(); ++It) {
        if (_stricmp((*It)->Name, Name) == 0)
            return *It;
    }
    return 0;
}

// MgmResourceCache::Load: makes a resource, loads it and keeps it when that succeeds.
MgmResourceReference MgmResourceCache::Load(const char *Name, INT Kind, INT Options)
{
    MgmResourceReference Resource = Factory->Create(Kind);
    if (!Resource.Object || !Resource->Load(Directory.c_str(), Name, Options))
        return 0;
    Resources.push_back(Resource);
    return Resource;
}

// MgmResourceCache::Get: the resource with this name, loaded on first use.
MgmResourceReference MgmResourceCache::Get(const char *Name, INT Kind, INT Options)
{
    MgmResourceReference Resource = Find(Name);
    if (Resource.Object)
        return Resource;
    return Load(Name, Kind, Options);
}

// MgmResourceCache::RemoveUnused: drops every resource nobody else refers to.
void MgmResourceCache::RemoveUnused()
{
    ResourceList::iterator It = Resources.begin();
    while (It != Resources.end()) {
        if ((*It)->references > 1)
            ++It;
        else
            It = Resources.erase(It);
    }
}

// CreateMgmResourceCache
void CreateMgmResourceCache(MgmResourceFactory *Factory)
{
    GMgmResourceCache = new MgmResourceCache(Factory);
}

// MagmaShutdownB
void MagmaShutdownB()
{
    delete GMgmResourceCache;
    GMgmResourceCache = 0;
}
