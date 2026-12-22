// versus_app_memzero_call.cpp -- the out-of-line copy of appMemzero
#include "versus_build.h"
#include "unreal_types.h"
#include "versus_app_memzero.h"

// appMemzero: clears Count bytes, whole words first. The original is an inline assembly helper.
void appMemzeroCall(void *Dest, INT Count)
{
    appMemzero(Dest, Count);
}
