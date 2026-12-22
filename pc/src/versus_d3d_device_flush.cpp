// versus_d3d_device_flush.cpp -- dropping everything the Direct3D device has cached
#include "versus_d3d_device_detail.h"

extern "C" void *__cdecl memset(void *, int, unsigned int);
#pragma intrinsic(memset)

inline void operator delete(void *Original)
{
    GMalloc->Free(Original);
}

class UMaterial {
public:
    static void ClearFallbacks();
};

// UD3DRenderDevice::Flush: every resource and shader unlinks itself from its list when deleted.
void UD3DRenderDevice::Flush(UViewport *Viewport)
{
    DynamicStreams[0] = 0;
    DynamicStreams[1] = 0;
    DynamicStreams[2] = 0;
    while (ResourceList)
        delete ResourceList;
    while (VertexShaders)
        delete VertexShaders;
    while (PixelShaders)
        delete PixelShaders;
    PrecacheOnFlip = UsePrecaching;
    UMaterial::ClearFallbacks();
    memset(unk_30eac, 0, sizeof(unk_30eac));
    if (Viewport->unk_68 && Viewport->unk_68->unk_7c) {
        Viewport->unk_68->unk_7c->unk_08 = 0;
        Viewport->unk_68->unk_7c->unk_94.Reset();
        Viewport->unk_68->unk_7c->unk_0c = 0;
    }
}
