// stream_magma_stream_destructor.cpp -- the end of a menu file's stream
#include "../../core/archive.h"
#include "system.h"

// FMagmaStream::~FMagmaStream
FMagmaStream::~FMagmaStream()
{
    delete Archive;
    Archive = 0;
}
