// cache_tick_guard.h -- FCacheTickGuard, the guard object of UGameEngine::LoadMap
#ifndef VERSUS_CORE_CACHE_TICK_GUARD_H
#define VERSUS_CORE_CACHE_TICK_GUARD_H

#include "mem_cache.h"

// Empties the memory cache while a level loads and restarts it on every way out of the function: the
// first unwind state of LoadMap calls the destructor. Class name invented.
class FCacheTickGuard {
public:
    FCacheTickGuard() { GCache.Exit(); }
    ~FCacheTickGuard() { GCache.Tick(); }
};

#endif // VERSUS_CORE_CACHE_TICK_GUARD_H
