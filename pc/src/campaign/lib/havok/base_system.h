// base_system.h -- the start and the end of the library's base system
//
// The names in this file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_BASE_SYSTEM_H
#define CAMPAIGN_LIB_HAVOK_BASE_SYSTEM_H

#include "singleton_registry.h"

// Hears of the start. The one in use does nothing (table at 0x11149854).
class hkStartListener : public hkSingleton<hkStartListener> {
public:
    HK_COUNTED_ALLOCATION(HK_USE_BASE)

    static hkCountedObject* create();

    virtual void onStart(); // 0x4fd5d0
};

int hkStartBaseSystem();
void hkCreateSingletons();
void hkFreeSingletons();
void hkPrintBanner();

#endif // CAMPAIGN_LIB_HAVOK_BASE_SYSTEM_H
