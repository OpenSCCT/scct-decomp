// versus_vd8_item_0102.cpp -- the end of a menu file's stream
#include "versus_core_archive.h"
#include "versus_magma_system.h"

// FMagmaStream::~FMagmaStream
FMagmaStream::~FMagmaStream()
{
    delete Archive;
    Archive = 0;
}
