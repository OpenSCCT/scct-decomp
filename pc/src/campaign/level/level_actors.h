// level_actors.h -- globals that ULevel uses while it makes and destroys actors
#ifndef CAMPAIGN_LEVEL_LEVEL_ACTORS_H
#define CAMPAIGN_LEVEL_LEVEL_ACTORS_H

#include "../core/mem_stack.h"

extern FMemStack GEngineMem;            // 0x111fa834, lives as long as a tick; the name is that of Versus
extern UBOOL GCleanupRequested;         // 0x111fa6ac, the other game knows that it has to clean up; name invented

#endif // CAMPAIGN_LEVEL_LEVEL_ACTORS_H
