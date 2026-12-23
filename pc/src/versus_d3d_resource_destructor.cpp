// versus_d3d_resource_destructor.cpp -- taking a resource out of the lists of the Direct3D device
#include "versus_build.h"
#include "versus_d3d_interface.h"
#include "versus_memory_operators.h"

// FD3DResource::~FD3DResource
// Unlinks the resource from the list of all resources and from the list of its hash.
FD3DResource::~FD3DResource()
{
    if (RenDev->ResourceList != this) {
        for (FD3DResource *Resource = RenDev->ResourceList; Resource;
            Resource = Resource->NextResource) {
            if (Resource->NextResource == this) {
                Resource->NextResource = NextResource;
                break;
            }
        }
    } else {
        RenDev->ResourceList = NextResource;
    }
    NextResource = 0;

    FD3DResource *&HashHead = RenDev->ResourceHash[HashIndex];
    if (HashHead != this) {
        for (FD3DResource *Resource = HashHead; Resource; Resource = Resource->HashNext) {
            if (Resource->HashNext == this) {
                Resource->HashNext = HashNext;
                HashNext = 0;
                return;
            }
        }
    } else {
        HashHead = HashNext;
    }
    HashNext = 0;
}
