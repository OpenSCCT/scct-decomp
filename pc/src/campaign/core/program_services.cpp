// program_services.cpp -- the source of random numbers, and the end of the basic services
#include <stdlib.h>
#include "../object/object.h"
#include "config_cache.h"
#include "file_stream.h"
#include "memory_allocator.h"
#include "random_source.h"

void FreeFileManager();             // 0x3d2350, name invented

// appRand: a random number. The name is that of the same function in Versus.
INT appRand()
{
    if (appGetRandomSource())
        return appGetRandomSource()->Rand();
    return rand();
}

// appFrand: a random number between 0 and 1. The name is that of the same function in Versus.
FLOAT appFrand()
{
    if (appGetRandomSource())
        return appGetRandomSource()->Frand();
    return rand() / (FLOAT)RAND_MAX;
}

// appSetRandomSource: takes over the two functions of Source
void appSetRandomSource(const FRandomSource &Source)
{
    if (!GRandomSource)
        GRandomSource = new(L"RandFunc") FRandomSource;
    if (GRandomSource)
        *GRandomSource = Source;
}

// appClearRandomSource: goes back to rand()
void appClearRandomSource()
{
    if (GRandomSource)
        delete GRandomSource;
    GRandomSource = 0;
}

// appPreExit: saves the settings and ends the object system.
// The name is that of the same function in Versus.
void appPreExit()
{
    appClearRandomSource();
    FFileStream::Exit();
    FreeFileManager();
    if (GConfig) {
        GConfig->Exit();
        delete GConfig;
        GConfig = 0;
    }
    UObject::StaticExit();
}
