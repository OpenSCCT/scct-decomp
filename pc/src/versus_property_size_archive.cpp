// versus_property_size_archive.cpp -- counts the bytes a property would take

#include "versus_property_size_archive.h"

// FArchivePropertySize::Serialize
void FArchivePropertySize::Serialize(void *Data, INT Num)
{
    Size += Num;
}
