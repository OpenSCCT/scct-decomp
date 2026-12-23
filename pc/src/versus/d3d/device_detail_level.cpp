// device_detail_level.cpp -- the functions of the Direct3D render device that limit it
// to an older video card, put the desktop's gamma back and look a cached texture up
#include "../build.h"
#include "../lib/directx/d3d8_device.h"
#include "../object/object_iterator.h"

struct _D3DGAMMARAMP {
    WORD red[256];
    WORD green[256];
    WORD blue[256];
};

const DWORD D3DSGR_CALIBRATE = 1;
const DWORD D3DCAPS2_FULLSCREENGAMMA = 0x20000;

class UViewport : public UObject {
public:
    virtual void Virtual22();
    virtual void Virtual23();
    virtual void Virtual24();
static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    BYTE unk_28[0x9c - 0x28];
    UBOOL unk_9c;                       // 0x9c
};

class UMaterial {
public:
    static void ClearFallbacks();
};

// A cached resource that knows whether it is a texture.
class FD3DTexture;
class FD3DResource {
public:
    virtual ~FD3DResource();
    virtual FD3DTexture *GetTexture();

    BYTE unk_04[0x28 - 0x4];
};

class FD3DTexture : public FD3DResource {
public:
    BYTE unk_28[4];
    IDirect3DTexture8 *Texture;         // 0x2c
    IDirect3DTexture8 *CubeTexture;     // 0x30
};

// Only the functions and the members of this file.
class UD3DRenderDevice {
public:
    virtual UBOOL ResourceCached(unsigned __int64 CacheId);
    virtual void RestoreGamma();
    virtual void SetDetailLevel(INT Level);

    FD3DResource *GetCachedResource(unsigned __int64 CacheId);

    BYTE unk_0004[0x413c - 0x4];
    D3DCAPS8 Caps;                      // 0x413c
    BYTE unk_4210[0x4664 - 0x4210];
    INT PixelShaderVersion;             // 0x4664
    BYTE unk_4668[0x4678 - 0x4668];
    INT Adapter;                        // 0x4678
    BYTE unk_467c[0x46a0 - 0x467c];
    IDirect3D8 *Direct3D8;              // 0x46a0
    IDirect3DDevice8 *Direct3DDevice8;  // 0x46a4
};

// Sets the flag at 0x9c of every viewport. The name is ours.
void MarkViewports()
{
    for (TObjectIterator<UViewport> It; It; ++It) {
        It->unk_9c = 1;
    }
}

// Gives the display a straight gamma ramp.
void UD3DRenderDevice::RestoreGamma()
{
    if (Direct3DDevice8 && (Caps.Caps2 & D3DCAPS2_FULLSCREENGAMMA)) {
        D3DGAMMARAMP Ramp;
        for (INT i = 0; i < 256; i++) {
            Ramp.red[i] = Ramp.green[i] = Ramp.blue[i] = i << 8;
        }
        Direct3DDevice8->SetGammaRamp(D3DSGR_CALIBRATE, &Ramp);
    }
}

// Takes the limits of the video card, or those of an older one: level 1 has two textures and no pixel
// shaders, level 2 has four textures.
void UD3DRenderDevice::SetDetailLevel(INT Level)
{
    D3DCAPS8 DeviceCaps;
    Direct3D8->GetDeviceCaps(Adapter, D3DDEVTYPE_HAL, &DeviceCaps);
    if (DeviceCaps.MaxTextureBlendStages > 8) {
        DeviceCaps.MaxTextureBlendStages = 8;
    }
    if (DeviceCaps.MaxSimultaneousTextures > 8) {
        DeviceCaps.MaxSimultaneousTextures = 8;
    }
    Caps.MaxSimultaneousTextures = DeviceCaps.MaxSimultaneousTextures;
    Caps.MaxTextureBlendStages = DeviceCaps.MaxTextureBlendStages;
    PixelShaderVersion = ((DeviceCaps.PixelShaderVersion >> 8) * 10
                          + DeviceCaps.PixelShaderVersion) & 0xff;
    switch (Level) {
    case 1:
        Caps.MaxSimultaneousTextures = 2;
        Caps.MaxTextureBlendStages = 3;
        PixelShaderVersion = 0;
        break;
    case 2:
        Caps.MaxSimultaneousTextures = 4;
        Caps.MaxTextureBlendStages = 4;
        break;
    }
    UMaterial::ClearFallbacks();
    MarkViewports();
}

// Whether the device holds the resource with the id. A texture must have been made as well.
UBOOL UD3DRenderDevice::ResourceCached(unsigned __int64 CacheId)
{
    FD3DResource *Resource = GetCachedResource(CacheId);
    if (!Resource) {
        return 0;
    }
    FD3DTexture *Texture = Resource->GetTexture();
    if (Texture && !Texture->Texture && !Texture->CubeTexture) {
        return 0;
    }
    return 1;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
inline void *operator new(unsigned int, void *Place) { return Place; }
void Driver_5dc60(void *Memory)
{
    Escape(new(Memory) UD3DRenderDevice);
}
