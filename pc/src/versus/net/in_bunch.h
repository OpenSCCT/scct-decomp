// in_bunch.h -- incoming bunches and the channel that receives them
#ifndef VERSUS_NET_IN_BUNCH_H
#define VERSUS_NET_IN_BUNCH_H

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/archive.h"
#include "../core/containers.h"
#include "channels.h"

inline void *operator new(unsigned int Size, const TCHAR *Tag) { return GMalloc->Malloc(Size, Tag); }

#define SLOT(n) virtual void VirtualSlot##n();

#undef SLOT

#endif
