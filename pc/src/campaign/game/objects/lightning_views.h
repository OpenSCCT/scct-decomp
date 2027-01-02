// lightning_views.h -- AELightning with the virtual functions in their right slots
#ifndef CAMPAIGN_GAME_OBJECTS_LIGHTNING_VIEWS_H
#define CAMPAIGN_GAME_OBJECTS_LIGHTNING_VIEWS_H

// VIEW: part of AEmitter, to be joined with particles/emitter.h: slot 170 is the function that AELightning replaces with
// Respawn. It starts the emitter anew. Without its name here, Respawn and Flash would get a slot too late.
#define VirtualSlot170 Respawn
#include "lightning.h"
#undef VirtualSlot170

#endif // CAMPAIGN_GAME_OBJECTS_LIGHTNING_VIEWS_H
