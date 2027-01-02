// device_calls.cpp -- short functions of the Direct3D device that hand a call to Direct3D
#include "d3d_render_device.h"

// VIEW: part of UD3DRenderDevice, to be joined with d3d/d3d_render_device.h. The functions are named after the call
// that each one makes.
class UD3DRenderDeviceCalls : public UD3DRenderDevice {
public:
    HRESULT CreateCubeTexture(UINT EdgeLength, UINT Levels, DWORD Usage, D3DFORMAT Format, D3DPOOL Pool,
                              IDirect3DCubeTexture9 **Texture);
    HRESULT CreateVolumeTexture(UINT Width, UINT Height, UINT Depth, UINT Levels, DWORD Usage, D3DFORMAT Format,
                                D3DPOOL Pool, IDirect3DVolumeTexture9 **Texture);
    void RestoreTextureTransform(INT Index);
    void SetRenderTarget(DWORD Index, IDirect3DSurface9 *Target);
    void StretchRect(IDirect3DSurface9 *Source, const RECT *SourceRect, IDirect3DSurface9 *Target,
                     const RECT *TargetRect);
};

// UD3DRenderDevice::CreateCubeTexture: makes a texture with six sides.
HRESULT UD3DRenderDeviceCalls::CreateCubeTexture(UINT EdgeLength, UINT Levels, DWORD Usage, D3DFORMAT Format,
                                                 D3DPOOL Pool, IDirect3DCubeTexture9 **Texture)
{
    return Device->CreateCubeTexture(EdgeLength, Levels, Usage, Format, Pool, Texture, 0);
}

// UD3DRenderDevice::CreateVolumeTexture: makes a texture with a depth.
HRESULT UD3DRenderDeviceCalls::CreateVolumeTexture(UINT Width, UINT Height, UINT Depth, UINT Levels, DWORD Usage,
                                                   D3DFORMAT Format, D3DPOOL Pool, IDirect3DVolumeTexture9 **Texture)
{
    return Device->CreateVolumeTexture(Width, Height, Depth, Levels, Usage, Format, Pool, Texture, 0);
}

// UD3DRenderDevice::RestoreTextureTransform: hands the shader constants of a texture transform to the device again.
// The name is invented.
void UD3DRenderDeviceCalls::RestoreTextureTransform(INT Index)
{
    Device->SetVertexShaderConstantF(12 + Index * 2, TextureTransforms[Index], 2);
}

// UD3DRenderDevice::SetRenderTarget: chooses one of the surfaces that the device draws to.
void UD3DRenderDeviceCalls::SetRenderTarget(DWORD Index, IDirect3DSurface9 *Target)
{
    Device->SetRenderTarget(Index, Target);
}

// UD3DRenderDevice::StretchRect: copies a part of a surface to another one without a filter.
void UD3DRenderDeviceCalls::StretchRect(IDirect3DSurface9 *Source, const RECT *SourceRect, IDirect3DSurface9 *Target,
                                        const RECT *TargetRect)
{
    Device->StretchRect(Source, SourceRect, Target, TargetRect, D3DTEXF_NONE);
}
