// surface_api.h -- D3DX 9: the public functions that load, save and make surfaces, volumes and textures
//
// The names D3DXLoadSurfaceFromFileInMemory, D3DXCreateTextureFromFileExA and W and
// D3DXCreateCubeTextureFromFileExA and W are those of the library's symbols. The others belong to the same
// public interface: their arguments and what they call identify them. The parameter names are invented.
#ifndef CAMPAIGN_LIB_D3DX_SURFACE_API_H
#define CAMPAIGN_LIB_D3DX_SURFACE_API_H

#include "../win32/user32.h"
#include "image.h"

#define D3DX_DEFAULT ((UINT)-1)
#define D3DX_FILTER_NONE 1
#define D3DX_FILTER_POINT 2
#define D3DX_FILTER_LINEAR 3
#define D3DX_FILTER_TRIANGLE 4
#define D3DX_FILTER_BOX 5
#define D3DX_FILTER_MIRROR_U 0x10000
#define D3DX_FILTER_MIRROR_V 0x20000
#define D3DX_FILTER_MIRROR_W 0x40000
#define D3DX_FILTER_DITHER 0x80000
#define D3DX_FILTER_SRGB_IN 0x100000
#define D3DX_FILTER_SRGB_OUT 0x200000

extern "C" {
HRESULT __stdcall D3DXGetImageInfoFromFileInMemory(const void *data, UINT size,
                                                   D3DXIMAGE_INFO *info);
HRESULT __stdcall D3DXLoadSurfaceFromMemory(IDirect3DSurface9 *dest,
                                            const PALETTEENTRY *destPalette, const RECT *destRect,
                                            const void *data, D3DFORMAT format, UINT pitch,
                                            const PALETTEENTRY *palette, const RECT *sourceRect,
                                            DWORD filter, D3DCOLOR colorKey);
HRESULT __stdcall D3DXLoadSurfaceFromFileInMemory(IDirect3DSurface9 *dest,
                                                  const PALETTEENTRY *destPalette,
                                                  const RECT *destRect, const void *data, UINT size,
                                                  const RECT *sourceRect, DWORD filter,
                                                  D3DCOLOR colorKey, D3DXIMAGE_INFO *info);
HRESULT __stdcall D3DXLoadSurfaceFromSurface(IDirect3DSurface9 *dest,
                                             const PALETTEENTRY *destPalette, const RECT *destRect,
                                             IDirect3DSurface9 *source,
                                             const PALETTEENTRY *sourcePalette,
                                             const RECT *sourceRect, DWORD filter,
                                             D3DCOLOR colorKey);
HRESULT __stdcall D3DXSaveSurfaceToFileA(LPCSTR name, D3DXIMAGE_FILEFORMAT fileFormat,
                                         IDirect3DSurface9 *source, const PALETTEENTRY *palette,
                                         const RECT *rect);
HRESULT __stdcall D3DXSaveSurfaceToFileW(LPCWSTR name, D3DXIMAGE_FILEFORMAT fileFormat,
                                         IDirect3DSurface9 *source, const PALETTEENTRY *palette,
                                         const RECT *rect);
HRESULT __stdcall D3DXLoadVolumeFromMemory(IDirect3DVolume9 *dest, const PALETTEENTRY *destPalette,
                                           const D3DBOX *destBox, const void *data,
                                           D3DFORMAT format, UINT rowPitch, UINT slicePitch,
                                           const PALETTEENTRY *palette, const D3DBOX *sourceBox,
                                           DWORD filter, D3DCOLOR colorKey);
HRESULT __stdcall D3DXLoadVolumeFromFileInMemory(IDirect3DVolume9 *dest,
                                                 const PALETTEENTRY *destPalette,
                                                 const D3DBOX *destBox, const void *data, UINT size,
                                                 const D3DBOX *sourceBox, DWORD filter,
                                                 D3DCOLOR colorKey, D3DXIMAGE_INFO *info);
HRESULT __stdcall D3DXLoadVolumeFromVolume(IDirect3DVolume9 *dest, const PALETTEENTRY *destPalette,
                                           const D3DBOX *destBox, IDirect3DVolume9 *source,
                                           const PALETTEENTRY *sourcePalette,
                                           const D3DBOX *sourceBox, DWORD filter,
                                           D3DCOLOR colorKey);
HRESULT __stdcall D3DXSaveVolumeToFileA(LPCSTR name, D3DXIMAGE_FILEFORMAT fileFormat,
                                        IDirect3DVolume9 *source, const PALETTEENTRY *palette,
                                        const D3DBOX *box);
HRESULT __stdcall D3DXSaveVolumeToFileW(LPCWSTR name, D3DXIMAGE_FILEFORMAT fileFormat,
                                        IDirect3DVolume9 *source, const PALETTEENTRY *palette,
                                        const D3DBOX *box);
HRESULT __stdcall D3DXCheckTextureRequirements(IDirect3DDevice9 *device, UINT *width, UINT *height,
                                               UINT *mipLevels, DWORD usage, D3DFORMAT *format,
                                               D3DPOOL pool);
HRESULT __stdcall D3DXCheckCubeTextureRequirements(IDirect3DDevice9 *device, UINT *size,
                                                   UINT *mipLevels, DWORD usage, D3DFORMAT *format,
                                                   D3DPOOL pool);
HRESULT __stdcall D3DXCheckVolumeTextureRequirements(IDirect3DDevice9 *device, UINT *width,
                                                     UINT *height, UINT *depth, UINT *mipLevels,
                                                     DWORD usage, D3DFORMAT *format, D3DPOOL pool);
HRESULT __stdcall D3DXCreateTexture(IDirect3DDevice9 *device, UINT width, UINT height,
                                    UINT mipLevels, DWORD usage, D3DFORMAT format, D3DPOOL pool,
                                    IDirect3DTexture9 **texture);
HRESULT __stdcall D3DXCreateCubeTexture(IDirect3DDevice9 *device, UINT size, UINT mipLevels,
                                        DWORD usage, D3DFORMAT format, D3DPOOL pool,
                                        IDirect3DCubeTexture9 **texture);
HRESULT __stdcall D3DXCreateVolumeTexture(IDirect3DDevice9 *device, UINT width, UINT height,
                                          UINT depth, UINT mipLevels, DWORD usage, D3DFORMAT format,
                                          D3DPOOL pool, IDirect3DVolumeTexture9 **texture);
HRESULT __stdcall D3DXFilterTexture(IDirect3DBaseTexture9 *texture, const PALETTEENTRY *palette,
                                    UINT level, DWORD filter);
HRESULT __stdcall D3DXSaveTextureToFileA(LPCSTR name, D3DXIMAGE_FILEFORMAT fileFormat,
                                         IDirect3DBaseTexture9 *texture,
                                         const PALETTEENTRY *palette);
HRESULT __stdcall D3DXSaveTextureToFileW(LPCWSTR name, D3DXIMAGE_FILEFORMAT fileFormat,
                                         IDirect3DBaseTexture9 *texture,
                                         const PALETTEENTRY *palette);
HRESULT __stdcall D3DXGetImageInfoFromFileA(LPCSTR name, D3DXIMAGE_INFO *info);
HRESULT __stdcall D3DXGetImageInfoFromFileW(LPCWSTR name, D3DXIMAGE_INFO *info);
HRESULT __stdcall D3DXGetImageInfoFromResourceA(HMODULE module, LPCSTR name, D3DXIMAGE_INFO *info);
HRESULT __stdcall D3DXGetImageInfoFromResourceW(HMODULE module, LPCWSTR name, D3DXIMAGE_INFO *info);
HRESULT __stdcall D3DXLoadSurfaceFromFileA(IDirect3DSurface9 *dest, const PALETTEENTRY *destPalette,
                                           const RECT *destRect, LPCSTR name,
                                           const RECT *sourceRect, DWORD filter, D3DCOLOR colorKey,
                                           D3DXIMAGE_INFO *info);
HRESULT __stdcall D3DXLoadSurfaceFromFileW(IDirect3DSurface9 *dest, const PALETTEENTRY *destPalette,
                                           const RECT *destRect, LPCWSTR name,
                                           const RECT *sourceRect, DWORD filter, D3DCOLOR colorKey,
                                           D3DXIMAGE_INFO *info);
HRESULT __stdcall D3DXLoadSurfaceFromResourceA(IDirect3DSurface9 *dest,
                                               const PALETTEENTRY *destPalette,
                                               const RECT *destRect, HMODULE module, LPCSTR name,
                                               const RECT *sourceRect, DWORD filter,
                                               D3DCOLOR colorKey, D3DXIMAGE_INFO *info);
HRESULT __stdcall D3DXLoadSurfaceFromResourceW(IDirect3DSurface9 *dest,
                                               const PALETTEENTRY *destPalette,
                                               const RECT *destRect, HMODULE module, LPCWSTR name,
                                               const RECT *sourceRect, DWORD filter,
                                               D3DCOLOR colorKey, D3DXIMAGE_INFO *info);
HRESULT __stdcall D3DXLoadVolumeFromFileA(IDirect3DVolume9 *dest, const PALETTEENTRY *destPalette,
                                          const D3DBOX *destBox, LPCSTR name,
                                          const D3DBOX *sourceBox, DWORD filter, D3DCOLOR colorKey,
                                          D3DXIMAGE_INFO *info);
HRESULT __stdcall D3DXLoadVolumeFromFileW(IDirect3DVolume9 *dest, const PALETTEENTRY *destPalette,
                                          const D3DBOX *destBox, LPCWSTR name,
                                          const D3DBOX *sourceBox, DWORD filter, D3DCOLOR colorKey,
                                          D3DXIMAGE_INFO *info);
HRESULT __stdcall D3DXLoadVolumeFromResourceA(IDirect3DVolume9 *dest,
                                              const PALETTEENTRY *destPalette,
                                              const D3DBOX *destBox, HMODULE module, LPCSTR name,
                                              const D3DBOX *sourceBox, DWORD filter,
                                              D3DCOLOR colorKey, D3DXIMAGE_INFO *info);
HRESULT __stdcall D3DXLoadVolumeFromResourceW(IDirect3DVolume9 *dest,
                                              const PALETTEENTRY *destPalette,
                                              const D3DBOX *destBox, HMODULE module, LPCWSTR name,
                                              const D3DBOX *sourceBox, DWORD filter,
                                              D3DCOLOR colorKey, D3DXIMAGE_INFO *info);
HRESULT __stdcall D3DXCreateTextureFromFileInMemoryEx(IDirect3DDevice9 *device, const void *data,
                                                      UINT size, UINT width, UINT height,
                                                      UINT mipLevels, DWORD usage, D3DFORMAT format,
                                                      D3DPOOL pool, DWORD filter, DWORD mipFilter,
                                                      D3DCOLOR colorKey, D3DXIMAGE_INFO *info,
                                                      PALETTEENTRY *palette,
                                                      IDirect3DTexture9 **texture);
HRESULT __stdcall D3DXCreateTextureFromFileExA(IDirect3DDevice9 *device, LPCSTR name, UINT width,
                                               UINT height, UINT mipLevels, DWORD usage,
                                               D3DFORMAT format, D3DPOOL pool, DWORD filter,
                                               DWORD mipFilter, D3DCOLOR colorKey,
                                               D3DXIMAGE_INFO *info, PALETTEENTRY *palette,
                                               IDirect3DTexture9 **texture);
HRESULT __stdcall D3DXCreateTextureFromFileExW(IDirect3DDevice9 *device, LPCWSTR name, UINT width,
                                               UINT height, UINT mipLevels, DWORD usage,
                                               D3DFORMAT format, D3DPOOL pool, DWORD filter,
                                               DWORD mipFilter, D3DCOLOR colorKey,
                                               D3DXIMAGE_INFO *info, PALETTEENTRY *palette,
                                               IDirect3DTexture9 **texture);
HRESULT __stdcall D3DXCreateTextureFromResourceExA(IDirect3DDevice9 *device, HMODULE module,
                                                   LPCSTR name, UINT width, UINT height,
                                                   UINT mipLevels, DWORD usage, D3DFORMAT format,
                                                   D3DPOOL pool, DWORD filter, DWORD mipFilter,
                                                   D3DCOLOR colorKey, D3DXIMAGE_INFO *info,
                                                   PALETTEENTRY *palette,
                                                   IDirect3DTexture9 **texture);
HRESULT __stdcall D3DXCreateTextureFromResourceExW(IDirect3DDevice9 *device, HMODULE module,
                                                   LPCWSTR name, UINT width, UINT height,
                                                   UINT mipLevels, DWORD usage, D3DFORMAT format,
                                                   D3DPOOL pool, DWORD filter, DWORD mipFilter,
                                                   D3DCOLOR colorKey, D3DXIMAGE_INFO *info,
                                                   PALETTEENTRY *palette,
                                                   IDirect3DTexture9 **texture);
HRESULT __stdcall D3DXCreateTextureFromFileInMemory(IDirect3DDevice9 *device, const void *data,
                                                    UINT size, IDirect3DTexture9 **texture);
HRESULT __stdcall D3DXCreateTextureFromFileA(IDirect3DDevice9 *device, LPCSTR name,
                                             IDirect3DTexture9 **texture);
HRESULT __stdcall D3DXCreateTextureFromFileW(IDirect3DDevice9 *device, LPCWSTR name,
                                             IDirect3DTexture9 **texture);
HRESULT __stdcall D3DXCreateTextureFromResourceA(IDirect3DDevice9 *device, HMODULE module,
                                                 LPCSTR name, IDirect3DTexture9 **texture);
HRESULT __stdcall D3DXCreateTextureFromResourceW(IDirect3DDevice9 *device, HMODULE module,
                                                 LPCWSTR name, IDirect3DTexture9 **texture);
HRESULT __stdcall D3DXCreateCubeTextureFromFileInMemoryEx(IDirect3DDevice9 *device,
                                                          const void *data, UINT size,
                                                          UINT edgeLength, UINT mipLevels,
                                                          DWORD usage, D3DFORMAT format,
                                                          D3DPOOL pool, DWORD filter,
                                                          DWORD mipFilter, D3DCOLOR colorKey,
                                                          D3DXIMAGE_INFO *info,
                                                          PALETTEENTRY *palette,
                                                          IDirect3DCubeTexture9 **texture);
HRESULT __stdcall D3DXCreateCubeTextureFromFileExA(IDirect3DDevice9 *device, LPCSTR name,
                                                   UINT edgeLength, UINT mipLevels, DWORD usage,
                                                   D3DFORMAT format, D3DPOOL pool, DWORD filter,
                                                   DWORD mipFilter, D3DCOLOR colorKey,
                                                   D3DXIMAGE_INFO *info, PALETTEENTRY *palette,
                                                   IDirect3DCubeTexture9 **texture);
HRESULT __stdcall D3DXCreateCubeTextureFromFileExW(IDirect3DDevice9 *device, LPCWSTR name,
                                                   UINT edgeLength, UINT mipLevels, DWORD usage,
                                                   D3DFORMAT format, D3DPOOL pool, DWORD filter,
                                                   DWORD mipFilter, D3DCOLOR colorKey,
                                                   D3DXIMAGE_INFO *info, PALETTEENTRY *palette,
                                                   IDirect3DCubeTexture9 **texture);
HRESULT __stdcall D3DXCreateCubeTextureFromResourceExA(IDirect3DDevice9 *device, HMODULE module,
                                                       LPCSTR name, UINT edgeLength, UINT mipLevels,
                                                       DWORD usage, D3DFORMAT format, D3DPOOL pool,
                                                       DWORD filter, DWORD mipFilter,
                                                       D3DCOLOR colorKey, D3DXIMAGE_INFO *info,
                                                       PALETTEENTRY *palette,
                                                       IDirect3DCubeTexture9 **texture);
HRESULT __stdcall D3DXCreateCubeTextureFromResourceExW(IDirect3DDevice9 *device, HMODULE module,
                                                       LPCWSTR name, UINT edgeLength,
                                                       UINT mipLevels, DWORD usage,
                                                       D3DFORMAT format, D3DPOOL pool, DWORD filter,
                                                       DWORD mipFilter, D3DCOLOR colorKey,
                                                       D3DXIMAGE_INFO *info, PALETTEENTRY *palette,
                                                       IDirect3DCubeTexture9 **texture);
HRESULT __stdcall D3DXCreateCubeTextureFromFileInMemory(IDirect3DDevice9 *device, const void *data,
                                                        UINT size, IDirect3DCubeTexture9 **texture);
HRESULT __stdcall D3DXCreateCubeTextureFromFileA(IDirect3DDevice9 *device, LPCSTR name,
                                                 IDirect3DCubeTexture9 **texture);
HRESULT __stdcall D3DXCreateCubeTextureFromFileW(IDirect3DDevice9 *device, LPCWSTR name,
                                                 IDirect3DCubeTexture9 **texture);
HRESULT __stdcall D3DXCreateCubeTextureFromResourceA(IDirect3DDevice9 *device, HMODULE module,
                                                     LPCSTR name, IDirect3DCubeTexture9 **texture);
HRESULT __stdcall D3DXCreateCubeTextureFromResourceW(IDirect3DDevice9 *device, HMODULE module,
                                                     LPCWSTR name, IDirect3DCubeTexture9 **texture);
HRESULT __stdcall D3DXCreateVolumeTextureFromFileInMemoryEx(IDirect3DDevice9 *device,
                                                            const void *data, UINT size, UINT width,
                                                            UINT height, UINT depth, UINT mipLevels,
                                                            DWORD usage, D3DFORMAT format,
                                                            D3DPOOL pool, DWORD filter,
                                                            DWORD mipFilter, D3DCOLOR colorKey,
                                                            D3DXIMAGE_INFO *info,
                                                            PALETTEENTRY *palette,
                                                            IDirect3DVolumeTexture9 **texture);
HRESULT __stdcall D3DXCreateVolumeTextureFromFileExA(IDirect3DDevice9 *device, LPCSTR name,
                                                     UINT width, UINT height, UINT depth,
                                                     UINT mipLevels, DWORD usage, D3DFORMAT format,
                                                     D3DPOOL pool, DWORD filter, DWORD mipFilter,
                                                     D3DCOLOR colorKey, D3DXIMAGE_INFO *info,
                                                     PALETTEENTRY *palette,
                                                     IDirect3DVolumeTexture9 **texture);
HRESULT __stdcall D3DXCreateVolumeTextureFromFileExW(IDirect3DDevice9 *device, LPCWSTR name,
                                                     UINT width, UINT height, UINT depth,
                                                     UINT mipLevels, DWORD usage, D3DFORMAT format,
                                                     D3DPOOL pool, DWORD filter, DWORD mipFilter,
                                                     D3DCOLOR colorKey, D3DXIMAGE_INFO *info,
                                                     PALETTEENTRY *palette,
                                                     IDirect3DVolumeTexture9 **texture);
HRESULT __stdcall D3DXCreateVolumeTextureFromResourceExA(IDirect3DDevice9 *device, HMODULE module,
                                                         LPCSTR name, UINT width, UINT height,
                                                         UINT depth, UINT mipLevels, DWORD usage,
                                                         D3DFORMAT format, D3DPOOL pool,
                                                         DWORD filter, DWORD mipFilter,
                                                         D3DCOLOR colorKey, D3DXIMAGE_INFO *info,
                                                         PALETTEENTRY *palette,
                                                         IDirect3DVolumeTexture9 **texture);
HRESULT __stdcall D3DXCreateVolumeTextureFromResourceExW(IDirect3DDevice9 *device, HMODULE module,
                                                         LPCWSTR name, UINT width, UINT height,
                                                         UINT depth, UINT mipLevels, DWORD usage,
                                                         D3DFORMAT format, D3DPOOL pool,
                                                         DWORD filter, DWORD mipFilter,
                                                         D3DCOLOR colorKey, D3DXIMAGE_INFO *info,
                                                         PALETTEENTRY *palette,
                                                         IDirect3DVolumeTexture9 **texture);
HRESULT __stdcall D3DXCreateVolumeTextureFromFileInMemory(IDirect3DDevice9 *device,
                                                          const void *data, UINT size,
                                                          IDirect3DVolumeTexture9 **texture);
HRESULT __stdcall D3DXCreateVolumeTextureFromFileA(IDirect3DDevice9 *device, LPCSTR name,
                                                   IDirect3DVolumeTexture9 **texture);
HRESULT __stdcall D3DXCreateVolumeTextureFromFileW(IDirect3DDevice9 *device, LPCWSTR name,
                                                   IDirect3DVolumeTexture9 **texture);
HRESULT __stdcall D3DXCreateVolumeTextureFromResourceA(IDirect3DDevice9 *device, HMODULE module,
                                                       LPCSTR name,
                                                       IDirect3DVolumeTexture9 **texture);
HRESULT __stdcall D3DXCreateVolumeTextureFromResourceW(IDirect3DDevice9 *device, HMODULE module,
                                                       LPCWSTR name,
                                                       IDirect3DVolumeTexture9 **texture);
}

#endif
