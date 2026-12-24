#include "containers_partial.h"

extern "C" void __cdecl release_engine_buffer(void *pointer)
{
    GMalloc->Free(pointer);
}
