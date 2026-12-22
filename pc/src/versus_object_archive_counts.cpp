// versus_object_archive_counts.cpp -- adding up an object's memory and the references to it
#include "versus_object_archives.h"

// FObjectSizeArchive::CountBytes
void FObjectSizeArchive::CountBytes(DWORD InNum, DWORD InMax)
{
    Num += InNum;
    Max += InMax;
}

// FReferenceCountArchive::operator<<
FArchive &FReferenceCountArchive::operator<<(UObject *&Object)
{
    if (Object == Target)
        Count++;
    return *this;
}
