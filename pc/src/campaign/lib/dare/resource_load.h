// resource_load.h -- loads the resources of a bank or of a map one after the other
#ifndef CAMPAIGN_LIB_DARE_RESOURCE_LOAD_H
#define CAMPAIGN_LIB_DARE_RESOURCE_LOAD_H

#include "sound_transfer.h"

// All names are invented.

// The load of one resource. resource_voice.cpp defines it.
struct ResourceLoad;

ResourceLoad *StartResourceLoad(const tdstBlockResourceDisk *disk, tdstBlockResourceMem *resource,
                                void *file, unsigned char *data);
int UpdateResourceLoad(ResourceLoad *load);
unsigned long GetDiskResourceSize(const tdstBlockResourceDisk *disk);
long GetBlockKind(const tdstBlockResourceDisk *disk);
int IsDefaultBlock(long block);
SoundTransfer *BeginTransfer(const void *source, void *target, unsigned long size, long block);
int UpdateTransfer(SoundTransfer *transfer);
void StopUnloadedEvent(const SoundEvent *event);

extern "C" {
void __stdcall SND_fn_vStopBeforeUnLoadResSnd(tdstBlockResourceMem *resource);
void __stdcall SND_fn_vUnLoadResBinarySnd(tdstBlockResourceMem *resource);
}

#endif
