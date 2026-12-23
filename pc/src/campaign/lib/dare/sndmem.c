/* sndmem.c -- functions at file offsets 0x73c4d0 to 0x73c850. */

#include "snderr.h"
#include "../../../sound_memory.h"

void __stdcall SND_fn_vFreeSnd(void *allocation);

void __stdcall SND_fn_vMemCopySnd(void *destination, const void *source, unsigned long count);

typedef struct AlignedHeader {
    unsigned long size;
    void *allocation;
} AlignedHeader;

void *__stdcall SND_fn_pvMallocSndAligned(unsigned long size, unsigned long alignment);

void __stdcall SND_fn_vFreeSndAligned(void *aligned, unsigned long alignment)
{
    SND_fn_vFreeSnd(((AlignedHeader *)aligned)[-1].allocation);
}

void *__stdcall SND_fn_pvReAllocSndAligned(void *aligned, unsigned long size, unsigned long alignment)
{
    void *replacement;
    if (!size) {
        if (aligned)
            SND_fn_vFreeSndAligned(aligned, alignment);
        return 0;
    }
    replacement = SND_fn_pvMallocSndAligned(size, alignment);
    if (replacement && aligned) {
        unsigned long old_size = ((AlignedHeader *)aligned)[-1].size;
        SND_fn_vMemCopySnd(replacement, aligned, old_size <= size ? old_size : size);
    }
    if (aligned)
        SND_fn_vFreeSndAligned(aligned, alignment);
    return replacement;
}

/* Starts the memory services (sndmem.c) */

/* Reports that the processor lacks a feature the library needs. */
static int missing_cpu_feature(void)
{
    SND_fn_vDisplayError(E_uwSndBadHostConfiguration, "This game require support for Intel MMX instructions");
    return 0;
}

/* SND_fn_bInitMallocSnd: fails on a processor without CPUID or MMX */
int __stdcall SND_fn_bInitMallocSnd(void)
{
    unsigned long cpuid, mmx;
    sound_heap_detect_cpu(&cpuid, &mmx);
    if (!cpuid)
        return missing_cpu_feature();
    if (!mmx)
        return missing_cpu_feature();
    return 1;
}

/* The sound allocator shutdown export */

/* SND_fn_vDesInitMallocSnd */
void __stdcall SND_fn_vDesInitMallocSnd(void)
{
}

/* Moves bytes between overlapping ranges (sndmem.c) */

/* SND_fn_vMemMoveSnd */
void __stdcall SND_fn_vMemMoveSnd(void *ptr_dest, const void *ptr_source, unsigned long ulNbBytes)
{
    memmove(ptr_dest, ptr_source, ulNbBytes);
}

/* Allocates and resizes through the game's allocator (sndmem.c) */

/* SND_fn_pvMallocSnd */
void *__stdcall SND_fn_pvMallocSnd(unsigned long ulNbBytes)
{
    return sound_allocator->methods->allocate(sound_allocator, ulNbBytes, ulNbBytes, StaticTag);
}

/* SND_fn_pvReAllocSnd */
void *__stdcall SND_fn_pvReAllocSnd(void *pvPtr, unsigned long ulNbBytes)
{
    return sound_allocator->methods->resize(sound_allocator, pvPtr, pvPtr, ulNbBytes, StaticTag);
}
