// shadow_bitmap_destroy.cpp -- UShadowBitmapMaterial::Destroy (0xe3840), vtable slot 9
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../object/object.h"
#include "base_texture.h"

inline void operator delete(void *Ptr) { GMalloc->Free(Ptr); }
inline void *operator new(unsigned int, void *Mem) { return Mem; }

#define SLOT(n) virtual void VirtualSlot##n();

class URenderDevice {
public:
    SLOT(0) SLOT(1) SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9)
    SLOT(10) SLOT(11) SLOT(12) SLOT(13) SLOT(14) SLOT(15) SLOT(16) SLOT(17) SLOT(18) SLOT(19)
    SLOT(20) SLOT(21) SLOT(22) SLOT(23) SLOT(24) SLOT(25) SLOT(26) SLOT(27) SLOT(28) SLOT(29)
    SLOT(30)
    virtual void FlushResource(QWORD CacheId);
};
#undef SLOT

class UClient {
public:
    BYTE           unk_00[0x38];
    URenderDevice *RenDev;
};

class UEngine {
public:
    BYTE     unk_00[0x28];
    UClient *Client;
};
extern UEngine *GEngine;

// A texture that a scene can be drawn into, of which the render device may hold a copy.
#pragma pack(push, 4)
class FAuxRenderTarget : public FRenderTarget {
public:
    virtual INT GetRevision();
    virtual INT GetWidth();
    virtual INT GetHeight();
    virtual INT GetFirstMip();
    virtual INT GetNumMips();
    virtual ETextureFormat GetFormat();
    virtual ETexClampMode GetUClamp();
    virtual ETexClampMode GetVClamp();
    virtual QWORD GetCacheId();
    ~FAuxRenderTarget()
    {
        if (GEngine && GEngine->Client && GEngine->Client->RenDev && CacheId)
            GEngine->Client->RenDev->FlushResource(CacheId);
    }

    QWORD CacheId;
};
#pragma pack(pop)

class UShadowBitmapMaterial : public UObject {
public:
    virtual void Destroy();

    BYTE unk_28[0x64 - 0x28];
    FAuxRenderTarget *TextureInterfaces[2];
};

// UShadowBitmapMaterial::Destroy
void UShadowBitmapMaterial::Destroy()
{
    if (TextureInterfaces[0]) {
        delete TextureInterfaces[0];
        TextureInterfaces[0] = 0;
    }
    if (TextureInterfaces[1]) {
        delete TextureInterfaces[1];
        TextureInterfaces[1] = 0;
    }
    UObject::Destroy();
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_ShadowBitmapDestroy(void *Mem)
{
    Escape(&GMalloc);
    Escape(new (Mem) UShadowBitmapMaterial);
}
