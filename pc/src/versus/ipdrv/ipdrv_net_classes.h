// ipdrv_net_classes.h -- the classes that carry the game's network traffic
//
// Class names come from the native class registrations, sizes and bases from the constructors.
#pragma once
#include "../script/core_natives.h"
#include "../core/exec.h"
#include "../object/subsystem.h"
#include "tcp_net_classes.h"

// Placement in the storage the object system allocated.
enum EInternal { EC_Internal };
inline void *operator new(unsigned int, EInternal *Storage) { return Storage; }
inline void operator delete(void *, EInternal *) {}
