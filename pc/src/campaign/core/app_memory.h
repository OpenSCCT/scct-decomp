// app_memory.h -- the engine's names for moving and filling memory
#ifndef CAMPAIGN_CORE_APP_MEMORY_H
#define CAMPAIGN_CORE_APP_MEMORY_H

#include "../../unreal_types.h"

extern "C" {
void *__cdecl _alloca(unsigned int Size);
void *__cdecl memcpy(void *Dest, const void *Src, unsigned int Count);
void *__cdecl memset(void *Dest, int Value, unsigned int Count);
}
#pragma intrinsic(memcpy, memset)

// Stack storage that lasts until the calling function returns.
#define appAlloca(size) ((size == 0) ? 0 : _alloca((size + 7) & ~7))

void *appMemmove(void *Dest, const void *Src, INT Count);   // 0x3cad30: may overlap
void appMemset(void *Dest, INT Value, INT Count);           // 0x3cad40
INT appMemcmp(const void *Buf1, const void *Buf2, INT Count);   // 0x3cace0

inline void appMemcpy(void *Dest, const void *Src, INT Count)
{
    memcpy(Dest, Src, Count);
}

inline void appMemzero(void *Dest, INT Count)
{
    memset(Dest, 0, Count);
}

#endif // CAMPAIGN_CORE_APP_MEMORY_H
