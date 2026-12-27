// manager.h -- the packages that are open, and what the program does for the library
//
// The names are invented.
#ifndef CAMPAIGN_MAGMA_MANAGER_H
#define CAMPAIGN_MAGMA_MANAGER_H

#include "package.h"
#include "page_stack.h"
#include "streams.h"

namespace magma {

// What the program does for the library. Vtable at VA 0x1113a9a4.
class Host {
public:
    DECLARE_MAGMA_ALLOCATION

    Host() {}
    virtual ~Host();
    virtual FileAccess *CreateFileAccess() = 0;
    virtual void *HostSlot2() = 0;
};

extern Host *host;

Host *GetHost();
void SetHost(Host *value);
void DestroyHost();

class Manager;

void SetMenuSystem(Manager *manager);
void DestroyMenuSystem();

void CreateTimings();
void DestroyTimings();

// Loads packages and holds the pages they show. Vtable at VA 0x1113a96c.
class Manager {
public:
    DECLARE_MAGMA_ALLOCATION

    Manager();
    virtual ~Manager();
    // None gives 0.
    virtual Package *LoadPackage(const char *directory, const char *fileName);
    virtual void UnloadPackage(Package *&package);
    virtual void OnPageShown(int, int) {}
    virtual int OnPageHidden(int) { return 0; }

    PackageList packages;
    PageStack pages;
    int canvasWidth;
    int canvasHeight;
};

} // namespace magma

#endif // CAMPAIGN_MAGMA_MANAGER_H
