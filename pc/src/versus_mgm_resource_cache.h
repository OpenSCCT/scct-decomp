#ifndef VERSUS_MGM_RESOURCE_CACHE_H
#define VERSUS_MGM_RESOURCE_CACHE_H

#include "versus_magma_library.h"
#include "versus_mgm_reference.h"

// The Magma library's cache of loaded resources. Class and member names are invented.

// A resource that loads itself from a file of the cache directory.
class MgmResource : public SharedObject {
public:
    virtual bool Load(const char *Directory, const char *Name, INT Options);

    char Name[1];
};

// Makes an empty resource of a given kind.
class MgmResourceFactory {
public:
    virtual MgmResource *Create(INT Kind);

    static void operator delete(void *Pointer) { MagmaFree(Pointer); }
};

typedef MgmReference<MgmResource> MgmResourceReference;

class MgmResourceCache {
public:
    MgmResourceCache(MgmResourceFactory *InFactory);
    ~MgmResourceCache();

    MgmResourceReference Find(const char *Name);
    MgmResourceReference Load(const char *Name, INT Kind, INT Options);
    MgmResourceReference Get(const char *Name, INT Kind, INT Options);
    void RemoveUnused();

private:
    typedef std::vector<MgmResourceReference, MagmaAllocator<MgmResourceReference> > ResourceList;

    ResourceList Resources;
    MgmResourceFactory *Factory;
    MagmaString Directory;
};

extern MgmResourceCache *GMgmResourceCache;

#endif
