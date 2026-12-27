// cache_tick_guard.cpp -- the destructor of a guard object in UGameEngine::LoadMap
#include "mem_cache_includes.h"
#include "cache_tick_guard.h"

// Scaffolding for the link, not part of the units.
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
