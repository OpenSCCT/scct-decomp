// versus_magma_object_factory.cpp -- creating the stream a menu file is read through
#include "versus_magma_system.h"
#include "versus_magma_text.h"

// FMagmaHost::CreateStream
MgmStream *FMagmaHost::CreateStream()
{
    return new FMagmaStream;
}
