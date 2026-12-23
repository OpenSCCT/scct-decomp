// versus_mgm_memory.h -- where the Magma library takes its memory from
#ifndef VERSUS_MGM_MEMORY_H
#define VERSUS_MGM_MEMORY_H

#include "versus_build.h"
#include "unreal_types.h"

// The engine allocation pair at 0x150860 and 0x150880; the second shares its code with the
// engine's operator delete. Neither promises not to throw.
void *MagmaMalloc(unsigned int Bytes, const TCHAR *Tag);
void MagmaFree(void *Pointer);

#endif
