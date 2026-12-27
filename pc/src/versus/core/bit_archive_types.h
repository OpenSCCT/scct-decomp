#ifndef VERSUS_CORE_BIT_ARCHIVE_TYPES_H
#define VERSUS_CORE_BIT_ARCHIVE_TYPES_H

#include "../build.h"
#include "archive_bytes.h"
#include "memory_allocator.h"
#include "containers.h"
#include "array_construct.h"
#include "array_destroy.h"
#include "array_empty_all.h"
#include "../net/bunch.h"

extern BYTE GMask[8];

BYTE appCeilLogTwo(DWORD Arg);
void appMemcpy(void *Dest, const void *Src, INT Count);

#endif
