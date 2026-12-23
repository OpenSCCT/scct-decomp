// owned_object_query.cpp -- the size of a menu file
#include "../../core/archive.h"
#include "system.h"

// FMagmaStream::GetSize
INT FMagmaStream::GetSize()
{
    if (!Archive)
        return 0;
    return Archive->TotalSize();
}
