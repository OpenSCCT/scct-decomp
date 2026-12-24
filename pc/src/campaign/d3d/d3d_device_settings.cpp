// d3d_device_settings.cpp -- the settings and small questions of the Direct3D render device
#include "d3d_render_device.h"
#include "multi_gpu.h"
#include "../canvas/ucanvas.h"
#include "../core/config_cache.h"
#include "../materials/textures.h"

extern "C" __declspec(dllimport) void __stdcall BinkClose(HBINK Video);
extern "C" __declspec(dllimport) void __stdcall BinkGoto(HBINK Video, UINT Frame, INT Flags);

// Sets the two values at 0x4cbc. Vtable slot 81 of UD3DRenderDevice; the name is invented.
void UD3DRenderDevice::VirtualSlot81(INT Value1, INT Value2)
{
    unk_4cbc = Value1;
    unk_4cc0 = Value2;
}

// Closes a viewport and deletes the object at 0x4c98. Vtable slot 28 of UD3DRenderDevice; the name is invented.
void UD3DRenderDevice::CloseViewport(UViewport *Viewport)
{
    Flush(Viewport);
    if (MultiGpu)
        delete MultiGpu;
    MultiGpu = 0;
}

// Writes two settings to the configuration. Vtable slot 34 of UD3DRenderDevice; the name is invented.
void UD3DRenderDevice::SaveSettings()
{
    GConfig->SetBool(L"D3DDrv.D3DRenderDevice", L"UseHWShadowMapping", UseHWShadowMapping);
    GConfig->SetBool(L"D3DDrv.D3DRenderDevice", L"UseVSync", UseVSync);
}

// Goes on to the next shader level that the hardware has. Vtable slot 47 of UD3DRenderDevice; the name is invented.
void UD3DRenderDevice::ToggleShaderLevel()
{
    switch (ShaderLevel) {
    case 1:
        if (MaxShaderLevel >= 2)
            ShaderLevel = 2;
        break;
    case 2:
        ShaderLevel = MaxShaderLevel >= 4 ? 4 : 1;
        break;
    case 4:
        ShaderLevel = 1;
        break;
    }
}

// Chooses a shader level, if the hardware has it. Vtable slot 75 of UD3DRenderDevice; the name is invented.
void UD3DRenderDevice::SetShaderLevel(INT Level)
{
    ShaderLevel = 1;
    switch (Level) {
    case 2:
        if (MaxShaderLevel >= 2)
            ShaderLevel = 2;
        break;
    case 3:
        if (MaxShaderLevel >= 4)
            ShaderLevel = 4;
        break;
    }
}

// Sets the flag at 0x4c5d. Vtable slot 88 of UD3DRenderDevice; the name is invented.
void UD3DRenderDevice::VirtualSlot88(bool Value)
{
    unk_4c5d = Value;
}

// Sets the switch at 0x4cc4. Vtable slot 82 of UD3DRenderDevice; the name is invented.
void UD3DRenderDevice::VirtualSlot82(bool Value)
{
    unk_4cc4 = Value != 0;
}

// Returns the switch at 0x4cc4. Vtable slot 86 of UD3DRenderDevice; the name is invented.
UBOOL UD3DRenderDevice::VirtualSlot86()
{
    return unk_4cc4;
}

// Toggles the flag at 0x4d4c. Vtable slot 48 of UD3DRenderDevice; the name is invented.
void UD3DRenderDevice::VirtualSlot48()
{
    unk_4d4c = !unk_4d4c;
}

// Sets the flag at 0x4d4c. Vtable slot 87 of UD3DRenderDevice; the name is invented.
void UD3DRenderDevice::VirtualSlot87(bool Value)
{
    unk_4d4c = Value;
}

// Sets the flag at 0x4c5c through slot 53. Vtable slot 89 of UD3DRenderDevice; the name is invented.
void UD3DRenderDevice::VirtualSlot89(bool Value)
{
    if (unk_4c5c != Value)
        VirtualSlot53();
}

// Sets the flag at 0x4d4d. Vtable slot 90 of UD3DRenderDevice; the name is invented.
void UD3DRenderDevice::VirtualSlot90(bool Value)
{
    unk_4d4d = Value;
}

// Toggles the flag at 0x4d4d. Vtable slot 49 of UD3DRenderDevice; the name is invented.
void UD3DRenderDevice::VirtualSlot49()
{
    unk_4d4d = !unk_4d4d;
}

// Toggles the flag at 0x4d4e. Vtable slot 50 of UD3DRenderDevice; the name is invented.
void UD3DRenderDevice::VirtualSlot50()
{
    unk_4d4e = !unk_4d4e;
}

// Toggles the flag at 0x4c5c. Vtable slot 53 of UD3DRenderDevice; the name is invented.
void UD3DRenderDevice::VirtualSlot53()
{
    unk_4c5c = !unk_4c5c;
}

// Makes all cached resources stale. Vtable slot 61 of UD3DRenderDevice; the name is invented.
void UD3DRenderDevice::FlushAllResources()
{
    RenderInterface.ResourceRevision++;
}

// Whether the hardware reads textures of a format. Vtable slot 92 of UD3DRenderDevice; the name is invented.
UBOOL UD3DRenderDevice::SupportsTextureFormat(ETextureFormat Format)
{
    switch (Format) {
    case TEXF_DXT1:
        return SupportsDXT1;
    case TEXF_DXT3:
        return SupportsDXT3;
    case TEXF_DXT5:
        return SupportsDXT5;
    default:
        return 1;
    }
}

// Closes the video of a canvas. Vtable slot 67 of UD3DRenderDevice; the name is invented.
void UD3DRenderDevice::CloseVideo(UCanvas *Canvas)
{
    if (VideoTexture) {
        VideoTexture->Release();
        VideoTexture = 0;
    }
    Canvas->m_bPlaying = 0;
    IsVideoShown = 0;
    if (Canvas->m_hBink) {
        BinkClose(Canvas->m_hBink);
        Canvas->m_hBink = 0;
        FVideoFunctor *Functor = Canvas->GetVideoFunctor();
        if (Functor)
            Functor->Ended(0);
    }
}

// Goes to a frame of the video of a canvas. Vtable slot 68 of UD3DRenderDevice; the name is invented.
void UD3DRenderDevice::GotoVideoFrame(UCanvas *Canvas, INT Frame)
{
    BinkGoto(Canvas->m_hBink, Frame, 0);
}

// Stops the video of a canvas. Vtable slot 71 of UD3DRenderDevice; the name is invented.
void UD3DRenderDevice::StopVideo(UCanvas *Canvas, INT unused_1)
{
    Canvas->m_bPlaying = 0;
    IsVideoShown = 0;
}

// Sets the filter between the mipmaps of all samplers. Vtable slot 78 of UD3DRenderDevice; the name is invented.
void UD3DRenderDevice::VirtualSlot78(bool Value)
{
    unk_4d68 = Value;
    DWORD Count = MaxShaderLevel >= 2 ? 16 : 4;
    for (DWORD i = 0; i < Count; i++)
        Device->SetSamplerState(i, D3DSAMP_MIPFILTER, Value ? D3DTEXF_LINEAR : D3DTEXF_POINT);
}

// Whether the value at 0x4c6c is set. Vtable slot 40 of UD3DRenderDevice; the name is invented.
UBOOL UD3DRenderDevice::VirtualSlot40()
{
    return ShadowMapFormat != 0;
}

// The same as slot 40. Vtable slot 41 of UD3DRenderDevice; the name is invented.
UBOOL UD3DRenderDevice::VirtualSlot41()
{
    return VirtualSlot40();
}

// Switches shadow maps in hardware. Vtable slot 42 of UD3DRenderDevice; the name is invented.
void UD3DRenderDevice::SetHWShadowMapping(bool Enable)
{
    UseHWShadowMapping = Enable;
}

// Switches the wait for the screen. Vtable slot 43 of UD3DRenderDevice; the name is invented.
void UD3DRenderDevice::SetVSync(bool Enable)
{
    UseVSync = Enable;
}

// Whether shadow maps in hardware are used. Vtable slot 44 of UD3DRenderDevice; the name is invented.
UBOOL UD3DRenderDevice::GetHWShadowMapping()
{
    return UseHWShadowMapping != 0;
}

// Whether the device waits for the screen. Vtable slot 45 of UD3DRenderDevice; the name is invented.
UBOOL UD3DRenderDevice::GetVSync()
{
    return UseVSync != 0;
}

// Starts anew what 0x4cc8 to 0x4cd0 hold. Vtable slot 55 of UD3DRenderDevice; the name is invented.
void UD3DRenderDevice::VirtualSlot55()
{
    unk_4cc8 = 1;
    unk_4cd0 = 0;
    unk_4ccc = 0;
}

// Returns the flag at 0x4cc9. Vtable slot 56 of UD3DRenderDevice; the name is invented.
bool UD3DRenderDevice::VirtualSlot56()
{
    return unk_4cc9;
}

// Chooses a multisample mode. Vtable slot 77 of UD3DRenderDevice; the name is invented.
void UD3DRenderDevice::SetMultiSampleMode(INT Index)
{
    MultiSampleType = MultiSampleModes(Index).Type;
    MultiSampleQuality = MultiSampleModes(Index).Quality;
}

// Tells that this command is switched off. Vtable slot 63 of UD3DRenderDevice; the name is invented.
FString UD3DRenderDevice::VirtualSlot63(INT, INT, INT &Size)
{
    Size = 0;
    return FString(L"Disabled\n");
}

// The best anisotropic filter of the hardware. Vtable slot 80 of UD3DRenderDevice; the name is invented.
DWORD UD3DRenderDevice::GetMaxAnisotropy()
{
    return MaxAnisotropy;
}

// Returns the value at 0x4cbc. Vtable slot 83 of UD3DRenderDevice; the name is invented.
INT UD3DRenderDevice::VirtualSlot83()
{
    return unk_4cbc;
}

// Returns the value at 0x4cc0. Vtable slot 84 of UD3DRenderDevice; the name is invented.
INT UD3DRenderDevice::VirtualSlot84()
{
    return unk_4cc0;
}

// Clears the flag at 0x4d4f. Vtable slot 29 of UD3DRenderDevice; the name is invented.
void UD3DRenderDevice::VirtualSlot29()
{
    unk_4d4f = 0;
}

// Sets the flag at 0x4d38. Vtable slot 46 of UD3DRenderDevice; the name is invented.
void UD3DRenderDevice::VirtualSlot46(bool Value)
{
    unk_4d38 = Value;
}

// Whether a video is on the screen. Vtable slot 93 of UD3DRenderDevice; the name is invented.
bool UD3DRenderDevice::IsVideoVisible()
{
    return IsVideoShown;
}

// Returns the flag at 0x7491. Vtable slot 35 of UD3DRenderDevice; the name is invented.
bool UD3DRenderDevice::VirtualSlot35()
{
    return unk_7491;
}

// Whether pixel shaders of version 3 work. Vtable slot 37 of UD3DRenderDevice; the name is invented.
UBOOL UD3DRenderDevice::SupportsShaderModel3()
{
    return MaxShaderLevel >= 4;
}

// Whether two flags are set. Vtable slot 38 of UD3DRenderDevice; the name is invented.
bool UD3DRenderDevice::VirtualSlot38()
{
    return unk_4c5e && unk_4c61;
}

// Whether a mode of three flags is in use. Vtable slot 36 of UD3DRenderDevice; the name is invented.
bool UD3DRenderDevice::VirtualSlot36()
{
    return (unk_4c4a || unk_4c48) && unk_4c49 && unk_4c61;
}

// Whether one of two flags is set, and a third. Vtable slot 39 of UD3DRenderDevice; the name is invented.
bool UD3DRenderDevice::VirtualSlot39()
{
    return (unk_4c4a || unk_4c48) && unk_4c61;
}

// Returns the flag at 0x4c4a. Vtable slot 91 of UD3DRenderDevice; the name is invented.
bool UD3DRenderDevice::VirtualSlot91()
{
    return unk_4c4a;
}

// Toggles the flag at 0x4c5d. Vtable slot 52 of UD3DRenderDevice; the name is invented.
void UD3DRenderDevice::VirtualSlot52()
{
    unk_4c5d = !unk_4c5d;
}

// Returns the names of the multisample modes. Vtable slot 76 of UD3DRenderDevice; the name is invented.
void UD3DRenderDevice::GetMultiSampleNames(TArray<FString> &Names)
{
    Names = MultiSampleNames;
}
