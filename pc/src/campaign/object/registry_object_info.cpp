// registry_object_info.cpp -- the description of an object that a file of texts announces
#include "registry_object_info.h"

// Makes an empty one (0x3dbad0) and a copy (0x3dbf20), so that this file holds both constructors.
void CopyRegistryObjectInfo(void *Mem, void *OtherMem, const FRegistryObjectInfo &Other)
{
    new(Mem) FRegistryObjectInfo;
    new(OtherMem) FRegistryObjectInfo(Other);
}
