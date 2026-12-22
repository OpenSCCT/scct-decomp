// versus_cache_tick_guard.cpp -- the destructor of a guard object in UGameEngine::LoadMap
#include "versus_mem_cache.h"

extern FMemCache GCache;

// A local object of UGameEngine::LoadMap whose destructor ages the memory cache however the load
// ends: the first unwind state of LoadMap calls it. Class name invented.
struct FCacheTickGuard {
    FCacheTickGuard() {}
    ~FCacheTickGuard();
};

// FCacheTickGuard::~FCacheTickGuard
FCacheTickGuard::~FCacheTickGuard()
{
    GCache.Tick();
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
INT Driver_Load(INT Step);
INT Driver_Guard(INT Step)
{
    FCacheTickGuard Guard;
    Escape(&Step);
    if (Driver_Load(Step))
        return 3;
    Escape(&Step);
    return Driver_Load(Step + 1);
}
