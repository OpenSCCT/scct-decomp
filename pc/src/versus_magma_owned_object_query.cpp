// versus_magma_owned_object_query.cpp -- the size of a menu file
#include "versus_core_archive.h"
#include "versus_magma_system.h"

// FMagmaStream::GetSize
INT FMagmaStream::GetSize()
{
    if (!Archive)
        return 0;
    return Archive->TotalSize();
}
