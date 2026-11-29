// versus_hardware_config_defaults.cpp -- probes memory, video memory and the Direct3D 8 adapter,
// then writes detail defaults to the config
#include "versus_build.h"
#include "unreal_types.h"
#include "versus_app_memzero.h"
#include "versus_hardware_config_defaults.h"

// WriteHardwareConfigDefaults_00b440 (invented name)
// Reads physical memory, the CPU speed in MHz, the available video memory through DirectDraw 7
// and the HAL caps and adapter identifier through Direct3D 8, then lowers the detail settings
// in the config to suit them.
void WriteHardwareConfigDefaults_00b440()
{
    FLOAT CPUSpeed = 0.000001 / GSecondsPerCycle;
    INT VideoMemory = MAXINT;
    UBOOL HardwareTL = 1;
    UBOOL HasDeviceCaps = 0;
    MEMORYSTATUS MemoryStatus;
    MemoryStatus.dwLength = sizeof(MemoryStatus);
    GlobalMemoryStatus(&MemoryStatus);
    INT PhysicalMemory = MemoryStatus.dwTotalPhys / 1024 / 1024;
    D3DCAPS8 DeviceCaps8;
    D3DADAPTER_IDENTIFIER8 DeviceIdentifier;

    // The stack layout shows the DirectDraw pointer scoped in a block with the caps clear.
    {
        appMemzero(&DeviceCaps8, sizeof(DeviceCaps8));

        IDirectDraw *DirectDraw;
        if (SUCCEEDED(DirectDrawCreate(NULL, &DirectDraw, NULL))) {
            IDirectDraw7 *DirectDraw7;
            if (SUCCEEDED(DirectDraw->QueryInterface(IID_IDirectDraw7, (void **)&DirectDraw7))) {
                DDSCAPS2 SurfaceCaps;
                DWORD Total;
                DWORD Free;

                appMemzero(&SurfaceCaps, sizeof(SurfaceCaps));
                SurfaceCaps.dwCaps = DDSCAPS_3DDEVICE | DDSCAPS_LOCALVIDMEM | DDSCAPS_TEXTURE
                    | DDSCAPS_VIDEOMEMORY;
                DirectDraw7->GetAvailableVidMem(&SurfaceCaps, &Total, &Free);
                if (Total) {
                    VideoMemory = Min<DWORD>(VideoMemory, Total);
                }

                appMemzero(&SurfaceCaps, sizeof(SurfaceCaps));
                SurfaceCaps.dwCaps = DDSCAPS_LOCALVIDMEM | DDSCAPS_TEXTURE | DDSCAPS_VIDEOMEMORY;
                DirectDraw7->GetAvailableVidMem(&SurfaceCaps, &Total, &Free);
                if (Total) {
                    VideoMemory = Min<DWORD>(VideoMemory, Total);
                }

                appMemzero(&SurfaceCaps, sizeof(SurfaceCaps));
                SurfaceCaps.dwCaps = DDSCAPS_LOCALVIDMEM | DDSCAPS_OFFSCREENPLAIN
                    | DDSCAPS_VIDEOMEMORY;
                DirectDraw7->GetAvailableVidMem(&SurfaceCaps, &Total, &Free);
                if (Total) {
                    VideoMemory = Min<DWORD>(VideoMemory, Total);
                }

                DirectDraw7->Release();
            }
            DirectDraw->Release();
            if (VideoMemory != MAXINT) {
                VideoMemory = VideoMemory / 1024 / 1024;
            }
        }
    }

    IDirect3D8 *Direct3D8 = Direct3DCreate8(D3D_SDK_VERSION);
    if (Direct3D8) {
        if (SUCCEEDED(Direct3D8->GetDeviceCaps(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, &DeviceCaps8))) {
            HasDeviceCaps = 1;
            if (!(DeviceCaps8.DevCaps & D3DDEVCAPS_HWTRANSFORMANDLIGHT)) {
                HardwareTL = 0;
            }
            if (DeviceCaps8.MaxStreams < 8) {
                HardwareTL = 0;
            }
        }
        if (FAILED(Direct3D8->CheckDeviceFormat(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL,
                D3DFMT_X8R8G8B8, 0, D3DRTYPE_TEXTURE, D3DFMT_DXT3))) {
            VideoMemory /= 2;
        }
        if (FAILED(Direct3D8->GetAdapterIdentifier(D3DADAPTER_DEFAULT, D3DENUM_NO_WHQL_LEVEL,
                &DeviceIdentifier))) {
            appMemzero(&DeviceIdentifier, sizeof(DeviceIdentifier));
        }
        Direct3D8->Release();
    } else {
        appMemzero(&DeviceIdentifier, sizeof(DeviceIdentifier));
    }

    if (HasDeviceCaps && DeviceCaps8.MaxSimultaneousTextures < 4) {
        GConfig->SetString(TEXT("D3DDrv.D3DRenderDevice"), NULL, TEXT("DetailTextures"),
            TEXT("False"), NULL);
    }

    if (VideoMemory < 8) {
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("FullScreenViewportX"),
            TEXT("320"), NULL);
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("FullScreenViewportY"),
            TEXT("240"), NULL);
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("TextureDetailInterface"),
            TEXT("Normal"), NULL);
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("TextureDetailTerrain"),
            TEXT("VeryLow"), NULL);
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("TextureDetailWeaponSkin"),
            TEXT("VeryLow"), NULL);
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("TextureDetailPlayerSkin"),
            TEXT("VeryLow"), NULL);
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("TextureDetailWorld"),
            TEXT("Low"), NULL);
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("TextureDetailRenderMap"),
            TEXT("VeryLow"), NULL);
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("TextureDetailLightmap"),
            TEXT("VeryLow"), NULL);
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("Decals"), TEXT("False"), NULL);
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("DecoLayers"),
            TEXT("False"), NULL);
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("Coronas"),
            TEXT("False"), NULL);
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("Projectors"),
            TEXT("False"), NULL);
        GConfig->SetString(TEXT("D3DDrv.D3DRenderDevice"), NULL, TEXT("UseTrilinear"),
            TEXT("False"), NULL);
        GConfig->SetString(TEXT("D3DDrv.D3DRenderDevice"), NULL, TEXT("UseCubemaps"),
            TEXT("False"), NULL);
        GConfig->SetString(TEXT("D3DDrv.D3DRenderDevice"), NULL, TEXT("HighDetailActors"),
            TEXT("False"), NULL);
        GConfig->SetString(TEXT("D3DDrv.D3DRenderDevice"), NULL, TEXT("SuperHighDetailActors"),
            TEXT("False"), NULL);
        GConfig->SetString(TEXT("D3DDrv.D3DRenderDevice"), NULL, TEXT("Use16bit"),
            TEXT("True"), NULL);
        GConfig->SetString(TEXT("D3DDrv.D3DRenderDevice"), NULL, TEXT("Use16bitTextures"),
            TEXT("True"), NULL);
        GConfig->SetString(TEXT("D3DDrv.D3DRenderDevice"), NULL, TEXT("DetailTextures"),
            TEXT("False"), NULL);
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("NoFractalAnim"),
            TEXT("True"), NULL);
    } else if (VideoMemory <= 16) {
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("FullScreenViewportX"),
            TEXT("512"), NULL);
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("FullScreenViewportY"),
            TEXT("384"), NULL);
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("TextureDetailInterface"),
            TEXT("Normal"), NULL);
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("TextureDetailTerrain"),
            TEXT("Low"), NULL);
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("TextureDetailWeaponSkin"),
            TEXT("Low"), NULL);
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("TextureDetailPlayerSkin"),
            TEXT("Low"), NULL);
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("TextureDetailWorld"),
            TEXT("VeryLow"), NULL);
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("TextureDetailRenderMap"),
            TEXT("Low"), NULL);
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("TextureDetailLightmap"),
            TEXT("Low"), NULL);
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("Decals"), TEXT("False"), NULL);
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("DecoLayers"),
            TEXT("False"), NULL);
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("Coronas"),
            TEXT("False"), NULL);
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("Projectors"),
            TEXT("False"), NULL);
        GConfig->SetString(TEXT("D3DDrv.D3DRenderDevice"), NULL, TEXT("UseTrilinear"),
            TEXT("False"), NULL);
        GConfig->SetString(TEXT("D3DDrv.D3DRenderDevice"), NULL, TEXT("UseCubemaps"),
            TEXT("False"), NULL);
        GConfig->SetString(TEXT("D3DDrv.D3DRenderDevice"), NULL, TEXT("HighDetailActors"),
            TEXT("False"), NULL);
        GConfig->SetString(TEXT("D3DDrv.D3DRenderDevice"), NULL, TEXT("SuperHighDetailActors"),
            TEXT("False"), NULL);
        GConfig->SetString(TEXT("D3DDrv.D3DRenderDevice"), NULL, TEXT("Use16bit"),
            TEXT("True"), NULL);
        GConfig->SetString(TEXT("D3DDrv.D3DRenderDevice"), NULL, TEXT("Use16bitTextures"),
            TEXT("True"), NULL);
        GConfig->SetString(TEXT("D3DDrv.D3DRenderDevice"), NULL, TEXT("DetailTextures"),
            TEXT("False"), NULL);
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("NoFractalAnim"),
            TEXT("True"), NULL);
    } else if (VideoMemory <= 32) {
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("TextureDetailInterface"),
            TEXT("Normal"), NULL);
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("TextureDetailTerrain"),
            TEXT("Lower"), NULL);
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("TextureDetailWeaponSkin"),
            TEXT("Lower"), NULL);
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("TextureDetailPlayerSkin"),
            TEXT("Low"), NULL);
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("TextureDetailWorld"),
            TEXT("Low"), NULL);
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("TextureDetailRenderMap"),
            TEXT("Lower"), NULL);
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("TextureDetailLightmap"),
            TEXT("Lower"), NULL);
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("DecoLayers"),
            TEXT("False"), NULL);
        GConfig->SetString(TEXT("D3DDrv.D3DRenderDevice"), NULL, TEXT("UseTrilinear"),
            TEXT("False"), NULL);
        GConfig->SetString(TEXT("D3DDrv.D3DRenderDevice"), NULL, TEXT("HighDetailActors"),
            TEXT("False"), NULL);
        GConfig->SetString(TEXT("D3DDrv.D3DRenderDevice"), NULL, TEXT("SuperHighDetailActors"),
            TEXT("False"), NULL);
        GConfig->SetString(TEXT("D3DDrv.D3DRenderDevice"), NULL, TEXT("Use16bit"),
            TEXT("True"), NULL);
        GConfig->SetString(TEXT("D3DDrv.D3DRenderDevice"), NULL, TEXT("DetailTextures"),
            TEXT("False"), NULL);
    } else if (VideoMemory <= 64) {
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("TextureDetailInterface"),
            TEXT("Normal"), NULL);
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("TextureDetailTerrain"),
            TEXT("Normal"), NULL);
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("TextureDetailWeaponSkin"),
            TEXT("Normal"), NULL);
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("TextureDetailPlayerSkin"),
            TEXT("Lower"), NULL);
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("TextureDetailWorld"),
            TEXT("Normal"), NULL);
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("TextureDetailRenderMap"),
            TEXT("Lower"), NULL);
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("TextureDetailLightmap"),
            TEXT("Normal"), NULL);
        GConfig->SetString(TEXT("D3DDrv.D3DRenderDevice"), NULL, TEXT("SuperHighDetailActors"),
            TEXT("False"), NULL);
    } else if (PhysicalMemory <= 128) {
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("TextureDetailInterface"),
            TEXT("Normal"), NULL);
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("TextureDetailTerrain"),
            TEXT("Normal"), NULL);
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("TextureDetailWeaponSkin"),
            TEXT("Normal"), NULL);
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("TextureDetailWorld"),
            TEXT("Normal"), NULL);
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("TextureDetailRenderMap"),
            TEXT("Normal"), NULL);
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("TextureDetailLightmap"),
            TEXT("Normal"), NULL);
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("TextureDetailPlayerSkin"),
            TEXT("Lower"), NULL);
    } else if (VideoMemory <= 128) {
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("TextureDetailInterface"),
            TEXT("Higher"), NULL);
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("TextureDetailTerrain"),
            TEXT("Higher"), NULL);
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("TextureDetailWeaponSkin"),
            TEXT("Higher"), NULL);
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("TextureDetailPlayerSkin"),
            TEXT("Higher"), NULL);
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("TextureDetailWorld"),
            TEXT("Higher"), NULL);
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("TextureDetailRenderMap"),
            TEXT("Higher"), NULL);
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("TextureDetailLightmap"),
            TEXT("Higher"), NULL);
    } else {
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("TextureDetailInterface"),
            TEXT("UltraHigh"), NULL);
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("TextureDetailTerrain"),
            TEXT("UltraHigh"), NULL);
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("TextureDetailWeaponSkin"),
            TEXT("UltraHigh"), NULL);
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("TextureDetailPlayerSkin"),
            TEXT("UltraHigh"), NULL);
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("TextureDetailWorld"),
            TEXT("UltraHigh"), NULL);
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("TextureDetailRenderMap"),
            TEXT("UltraHigh"), NULL);
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("TextureDetailLightmap"),
            TEXT("UltraHigh"), NULL);
    }

    if (CPUSpeed < 700.0f) {
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("Coronas"),
            TEXT("False"), NULL);
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("Decals"), TEXT("False"), NULL);
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("DecoLayers"),
            TEXT("False"), NULL);
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("NoFractalAnim"),
            TEXT("True"), NULL);
        GConfig->SetString(TEXT("Engine.LevelInfo"), NULL, TEXT("PhysicsDetailLevel"),
            TEXT("PDL_Low"), NULL);
        GConfig->SetString(TEXT("D3DDrv.D3DRenderDevice"), NULL, TEXT("HighDetailActors"),
            TEXT("False"), NULL);
        GConfig->SetString(TEXT("D3DDrv.D3DRenderDevice"), NULL, TEXT("SuperHighDetailActors"),
            TEXT("False"), NULL);
    } else if (CPUSpeed < 1000.0f) {
        if (!HardwareTL) {
            GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("Coronas"),
                TEXT("False"), NULL);
            GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("NoFractalAnim"),
                TEXT("True"), NULL);
            GConfig->SetString(TEXT("Engine.LevelInfo"), NULL, TEXT("PhysicsDetailLevel"),
                TEXT("PDL_Low"), NULL);
            GConfig->SetString(TEXT("D3DDrv.D3DRenderDevice"), NULL, TEXT("HighDetailActors"),
                TEXT("False"), NULL);
            GConfig->SetString(TEXT("D3DDrv.D3DRenderDevice"), NULL, TEXT("SuperHighDetailActors"),
                TEXT("False"), NULL);
        } else {
            GConfig->SetString(TEXT("Engine.LevelInfo"), NULL, TEXT("PhysicsDetailLevel"),
                TEXT("PDL_Medium"), NULL);
        }
    } else if (CPUSpeed < 1500.0f) {
        if (!HardwareTL) {
            GConfig->SetString(TEXT("Engine.LevelInfo"), NULL, TEXT("PhysicsDetailLevel"),
                TEXT("PDL_Medium"), NULL);
        }
    }

    // PCI vendor identifiers: 0x1002 ATI, 0x121a 3dfx, 0x8086 Intel, 0x10de NVIDIA.
    // The ATI and Intel branches change nothing; retail still tests for them in this order.
    if (DeviceIdentifier.VendorId == 0x1002) {
    } else if (DeviceIdentifier.VendorId == 0x121a) {
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("FullScreenViewportX"),
            TEXT("640"), NULL);
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("FullScreenViewportY"),
            TEXT("480"), NULL);
        GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("Projectors"),
            TEXT("False"), NULL);
    } else if (DeviceIdentifier.VendorId == 0x8086) {
    } else if (DeviceIdentifier.VendorId == 0x10de) {
        if (DeviceIdentifier.DeviceId == 0x20) {
            GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("DecoLayers"),
                TEXT("False"), NULL);
        }
        if (DeviceIdentifier.DeviceId >= 0x28 && DeviceIdentifier.DeviceId <= 0x2f) {
            GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("DecoLayers"),
                TEXT("False"), NULL);
        }
        if (DeviceIdentifier.DeviceId >= 0x100 && DeviceIdentifier.DeviceId <= 0x103) {
            GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("DecoLayers"),
                TEXT("False"), NULL);
        }
        if (DeviceIdentifier.DeviceId >= 0x110 && DeviceIdentifier.DeviceId <= 0x113) {
            GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("DecoLayers"),
                TEXT("False"), NULL);
        }
        if (DeviceIdentifier.DeviceId >= 0x150 && DeviceIdentifier.DeviceId <= 0x153) {
            GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("DecoLayers"),
                TEXT("False"), NULL);
        }
        if (DeviceIdentifier.DeviceId >= 0x170 && DeviceIdentifier.DeviceId <= 0x179) {
            GConfig->SetString(TEXT("WinDrv.WindowsClient"), NULL, TEXT("DecoLayers"),
                TEXT("False"), NULL);
        }
    }

    // Retail makes both comparisons, in this order.
    if (PhysicalMemory < 64 || PhysicalMemory < 128) {
        GConfig->SetString(TEXT("UNIAudio.UNIAudioSubsystem"), NULL, TEXT("LowQualitySound"),
            TEXT("True"), NULL);
        GConfig->SetString(TEXT("Engine.LevelInfo"), NULL, TEXT("bLowSoundDetail"),
            TEXT("True"), NULL);
    }
}
