// interface_object_factory.cpp -- creating the stream a menu file is read through
#include "system.h"
#include "interface_text.h"

// FMagmaHost::CreateStream
MgmStream *FMagmaHost::CreateStream()
{
    return new FMagmaStream;
}
