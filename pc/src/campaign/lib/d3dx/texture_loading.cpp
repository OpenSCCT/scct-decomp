// texture_loading.cpp -- D3DX 9: textures from files, resources and memory
//
// The names are those of the public interface (surface_api.h). Those of the static functions are invented.
#include "surface_api.h"
#include "d3dx_error.h"
#include "mapped_file.h"

HRESULT __stdcall CreateTextureFromImage(IDirect3DDevice9 *device, const void *data, UINT size,
                                         UINT width, UINT height, UINT depth, UINT mipLevels,
                                         DWORD usage, D3DFORMAT format, D3DPOOL pool, DWORD filter,
                                         DWORD mipFilter, D3DCOLOR colorKey, D3DXIMAGE_INFO *info,
                                         PALETTEENTRY *palette, D3DRESOURCETYPE type,
                                         void **texture);

// D3DXCreateTextureFromFileInMemoryEx: makes a texture from an image in memory.
HRESULT __stdcall D3DXCreateTextureFromFileInMemoryEx(IDirect3DDevice9 *device, const void *data,
                                                      UINT size, UINT width, UINT height,
                                                      UINT mipLevels, DWORD usage, D3DFORMAT format,
                                                      D3DPOOL pool, DWORD filter, DWORD mipFilter,
                                                      D3DCOLOR colorKey, D3DXIMAGE_INFO *info,
                                                      PALETTEENTRY *palette,
                                                      IDirect3DTexture9 **texture)
{
    return CreateTextureFromImage(device, data, size, width, height, 1, mipLevels, usage, format,
                                  pool, filter, mipFilter, colorKey, info, palette,
                                  D3DRTYPE_TEXTURE, (void **)texture);
}

// D3DXCreateCubeTextureFromFileInMemoryEx: makes a cube texture from an image in memory.
HRESULT __stdcall D3DXCreateCubeTextureFromFileInMemoryEx(IDirect3DDevice9 *device,
                                                          const void *data, UINT size,
                                                          UINT edgeLength, UINT mipLevels,
                                                          DWORD usage, D3DFORMAT format,
                                                          D3DPOOL pool, DWORD filter,
                                                          DWORD mipFilter, D3DCOLOR colorKey,
                                                          D3DXIMAGE_INFO *info,
                                                          PALETTEENTRY *palette,
                                                          IDirect3DCubeTexture9 **texture)
{
    return CreateTextureFromImage(device, data, size, edgeLength, edgeLength, 1, mipLevels, usage,
                                  format, pool, filter, mipFilter, colorKey, info, palette,
                                  D3DRTYPE_CUBETEXTURE, (void **)texture);
}

// D3DXCreateVolumeTextureFromFileInMemoryEx: makes a volume texture from an image in memory.
HRESULT __stdcall D3DXCreateVolumeTextureFromFileInMemoryEx(IDirect3DDevice9 *device,
                                                            const void *data, UINT size, UINT width,
                                                            UINT height, UINT depth, UINT mipLevels,
                                                            DWORD usage, D3DFORMAT format,
                                                            D3DPOOL pool, DWORD filter,
                                                            DWORD mipFilter, D3DCOLOR colorKey,
                                                            D3DXIMAGE_INFO *info,
                                                            PALETTEENTRY *palette,
                                                            IDirect3DVolumeTexture9 **texture)
{
    return CreateTextureFromImage(device, data, size, width, height, depth, mipLevels, usage,
                                  format, pool, filter, mipFilter, colorKey, info, palette,
                                  D3DRTYPE_VOLUMETEXTURE, (void **)texture);
}

// SaveTexture: writes a texture with all its faces and levels to a file.
HRESULT __stdcall SaveTexture(const void *name, D3DXIMAGE_FILEFORMAT fileFormat,
                              IDirect3DBaseTexture9 *texture, const PALETTEENTRY *palette,
                              BOOL wide);

// D3DXSaveTextureToFileA: writes a texture to a file.
HRESULT __stdcall D3DXSaveTextureToFileA(LPCSTR name, D3DXIMAGE_FILEFORMAT fileFormat,
                                         IDirect3DBaseTexture9 *texture,
                                         const PALETTEENTRY *palette)
{
    return SaveTexture(name, fileFormat, texture, palette, 0);
}

// D3DXSaveTextureToFileW: writes a texture to a file with a wide name.
HRESULT __stdcall D3DXSaveTextureToFileW(LPCWSTR name, D3DXIMAGE_FILEFORMAT fileFormat,
                                         IDirect3DBaseTexture9 *texture,
                                         const PALETTEENTRY *palette)
{
    return SaveTexture(name, fileFormat, texture, palette, 1);
}
// D3DXCreateTextureFromFileExA: makes a texture from a file.
HRESULT __stdcall D3DXCreateTextureFromFileExA(IDirect3DDevice9 *device, LPCSTR name, UINT width,
                                               UINT height, UINT mipLevels, DWORD usage,
                                               D3DFORMAT format, D3DPOOL pool, DWORD filter,
                                               DWORD mipFilter, D3DCOLOR colorKey,
                                               D3DXIMAGE_INFO *info, PALETTEENTRY *palette,
                                               IDirect3DTexture9 **texture)
{
    CD3DXFile file;

    HRESULT hr = file.Open(name, 0);
    if (FAILED(hr)) {
        return hr;
    }
    return D3DXCreateTextureFromFileInMemoryEx(device, file.m_data, file.m_size, width, height,
                                               mipLevels, usage, format, pool, filter, mipFilter,
                                               colorKey, info, palette, texture);
}

// D3DXCreateTextureFromFileExW: makes a texture from a file with a wide name.
HRESULT __stdcall D3DXCreateTextureFromFileExW(IDirect3DDevice9 *device, LPCWSTR name, UINT width,
                                               UINT height, UINT mipLevels, DWORD usage,
                                               D3DFORMAT format, D3DPOOL pool, DWORD filter,
                                               DWORD mipFilter, D3DCOLOR colorKey,
                                               D3DXIMAGE_INFO *info, PALETTEENTRY *palette,
                                               IDirect3DTexture9 **texture)
{
    CD3DXFile file;

    HRESULT hr = file.Open(name, 1);
    if (FAILED(hr)) {
        return hr;
    }
    return D3DXCreateTextureFromFileInMemoryEx(device, file.m_data, file.m_size, width, height,
                                               mipLevels, usage, format, pool, filter, mipFilter,
                                               colorKey, info, palette, texture);
}

// D3DXCreateTextureFromResourceExA: makes a texture from a resource.
HRESULT __stdcall D3DXCreateTextureFromResourceExA(IDirect3DDevice9 *device, HMODULE module,
                                                   LPCSTR name, UINT width, UINT height,
                                                   UINT mipLevels, DWORD usage, D3DFORMAT format,
                                                   D3DPOOL pool, DWORD filter, DWORD mipFilter,
                                                   D3DCOLOR colorKey, D3DXIMAGE_INFO *info,
                                                   PALETTEENTRY *palette,
                                                   IDirect3DTexture9 **texture)
{
    CD3DXResource resource;

    HRESULT hr = resource.Open(module, name, 1, 0);
    if (FAILED(hr)) {
        return hr;
    }
    return D3DXCreateTextureFromFileInMemoryEx(device, resource.m_data, resource.m_size, width,
                                               height, mipLevels, usage, format, pool, filter,
                                               mipFilter, colorKey, info, palette, texture);
}

// D3DXCreateTextureFromResourceExW: makes a texture from a resource with a wide name.
HRESULT __stdcall D3DXCreateTextureFromResourceExW(IDirect3DDevice9 *device, HMODULE module,
                                                   LPCWSTR name, UINT width, UINT height,
                                                   UINT mipLevels, DWORD usage, D3DFORMAT format,
                                                   D3DPOOL pool, DWORD filter, DWORD mipFilter,
                                                   D3DCOLOR colorKey, D3DXIMAGE_INFO *info,
                                                   PALETTEENTRY *palette,
                                                   IDirect3DTexture9 **texture)
{
    CD3DXResource resource;

    HRESULT hr = resource.Open(module, name, 1, 1);
    if (FAILED(hr)) {
        return hr;
    }
    return D3DXCreateTextureFromFileInMemoryEx(device, resource.m_data, resource.m_size, width,
                                               height, mipLevels, usage, format, pool, filter,
                                               mipFilter, colorKey, info, palette, texture);
}

// D3DXCreateTextureFromFileInMemory: the same with the size, format and filters of the image itself.
HRESULT __stdcall D3DXCreateTextureFromFileInMemory(IDirect3DDevice9 *device, const void *data,
                                                    UINT size, IDirect3DTexture9 **texture)
{
    return D3DXCreateTextureFromFileInMemoryEx(device, data, size, D3DX_DEFAULT, D3DX_DEFAULT,
                                               D3DX_DEFAULT, 0, D3DFMT_UNKNOWN, D3DPOOL_MANAGED,
                                               D3DX_DEFAULT, D3DX_DEFAULT, 0, 0, 0, texture);
}

// D3DXCreateCubeTextureFromFileExA: makes a cube texture from a file.
HRESULT __stdcall D3DXCreateCubeTextureFromFileExA(IDirect3DDevice9 *device, LPCSTR name,
                                                   UINT edgeLength, UINT mipLevels, DWORD usage,
                                                   D3DFORMAT format, D3DPOOL pool, DWORD filter,
                                                   DWORD mipFilter, D3DCOLOR colorKey,
                                                   D3DXIMAGE_INFO *info, PALETTEENTRY *palette,
                                                   IDirect3DCubeTexture9 **texture)
{
    CD3DXFile file;

    HRESULT hr = file.Open(name, 0);
    if (FAILED(hr)) {
        return hr;
    }
    return D3DXCreateCubeTextureFromFileInMemoryEx(device, file.m_data, file.m_size, edgeLength,
                                                   mipLevels, usage, format, pool, filter,
                                                   mipFilter, colorKey, info, palette, texture);
}

// D3DXCreateCubeTextureFromFileExW: makes a cube texture from a file with a wide name.
HRESULT __stdcall D3DXCreateCubeTextureFromFileExW(IDirect3DDevice9 *device, LPCWSTR name,
                                                   UINT edgeLength, UINT mipLevels, DWORD usage,
                                                   D3DFORMAT format, D3DPOOL pool, DWORD filter,
                                                   DWORD mipFilter, D3DCOLOR colorKey,
                                                   D3DXIMAGE_INFO *info, PALETTEENTRY *palette,
                                                   IDirect3DCubeTexture9 **texture)
{
    CD3DXFile file;

    HRESULT hr = file.Open(name, 1);
    if (FAILED(hr)) {
        return hr;
    }
    return D3DXCreateCubeTextureFromFileInMemoryEx(device, file.m_data, file.m_size, edgeLength,
                                                   mipLevels, usage, format, pool, filter,
                                                   mipFilter, colorKey, info, palette, texture);
}

// D3DXCreateCubeTextureFromResourceExA: makes a cube texture from a resource.
HRESULT __stdcall D3DXCreateCubeTextureFromResourceExA(IDirect3DDevice9 *device, HMODULE module,
                                                       LPCSTR name, UINT edgeLength, UINT mipLevels,
                                                       DWORD usage, D3DFORMAT format, D3DPOOL pool,
                                                       DWORD filter, DWORD mipFilter,
                                                       D3DCOLOR colorKey, D3DXIMAGE_INFO *info,
                                                       PALETTEENTRY *palette,
                                                       IDirect3DCubeTexture9 **texture)
{
    CD3DXResource resource;

    HRESULT hr = resource.Open(module, name, 1, 0);
    if (FAILED(hr)) {
        return hr;
    }
    return D3DXCreateCubeTextureFromFileInMemoryEx(device, resource.m_data, resource.m_size,
                                                   edgeLength, mipLevels, usage, format, pool,
                                                   filter, mipFilter, colorKey, info, palette,
                                                   texture);
}

// D3DXCreateCubeTextureFromResourceExW: makes a cube texture from a resource with a wide name.
HRESULT __stdcall D3DXCreateCubeTextureFromResourceExW(IDirect3DDevice9 *device, HMODULE module,
                                                       LPCWSTR name, UINT edgeLength,
                                                       UINT mipLevels, DWORD usage,
                                                       D3DFORMAT format, D3DPOOL pool, DWORD filter,
                                                       DWORD mipFilter, D3DCOLOR colorKey,
                                                       D3DXIMAGE_INFO *info, PALETTEENTRY *palette,
                                                       IDirect3DCubeTexture9 **texture)
{
    CD3DXResource resource;

    HRESULT hr = resource.Open(module, name, 1, 1);
    if (FAILED(hr)) {
        return hr;
    }
    return D3DXCreateCubeTextureFromFileInMemoryEx(device, resource.m_data, resource.m_size,
                                                   edgeLength, mipLevels, usage, format, pool,
                                                   filter, mipFilter, colorKey, info, palette,
                                                   texture);
}

// D3DXCreateCubeTextureFromFileInMemory: the same with the size, format and filters of the image itself.
HRESULT __stdcall D3DXCreateCubeTextureFromFileInMemory(IDirect3DDevice9 *device, const void *data,
                                                        UINT size, IDirect3DCubeTexture9 **texture)
{
    return D3DXCreateCubeTextureFromFileInMemoryEx(device, data, size, D3DX_DEFAULT, D3DX_DEFAULT,
                                                   0, D3DFMT_UNKNOWN, D3DPOOL_MANAGED, D3DX_DEFAULT,
                                                   D3DX_DEFAULT, 0, 0, 0, texture);
}

// D3DXCreateVolumeTextureFromFileExA: makes a volume texture from a file.
HRESULT __stdcall D3DXCreateVolumeTextureFromFileExA(IDirect3DDevice9 *device, LPCSTR name,
                                                     UINT width, UINT height, UINT depth,
                                                     UINT mipLevels, DWORD usage, D3DFORMAT format,
                                                     D3DPOOL pool, DWORD filter, DWORD mipFilter,
                                                     D3DCOLOR colorKey, D3DXIMAGE_INFO *info,
                                                     PALETTEENTRY *palette,
                                                     IDirect3DVolumeTexture9 **texture)
{
    CD3DXFile file;

    HRESULT hr = file.Open(name, 0);
    if (FAILED(hr)) {
        return hr;
    }
    return D3DXCreateVolumeTextureFromFileInMemoryEx(device, file.m_data, file.m_size, width,
                                                     height, depth, mipLevels, usage, format,
                                                     pool, filter, mipFilter, colorKey, info,
                                                     palette, texture);
}

// D3DXCreateVolumeTextureFromFileExW: makes a volume texture from a file with a wide name.
HRESULT __stdcall D3DXCreateVolumeTextureFromFileExW(IDirect3DDevice9 *device, LPCWSTR name,
                                                     UINT width, UINT height, UINT depth,
                                                     UINT mipLevels, DWORD usage, D3DFORMAT format,
                                                     D3DPOOL pool, DWORD filter, DWORD mipFilter,
                                                     D3DCOLOR colorKey, D3DXIMAGE_INFO *info,
                                                     PALETTEENTRY *palette,
                                                     IDirect3DVolumeTexture9 **texture)
{
    CD3DXFile file;

    HRESULT hr = file.Open(name, 1);
    if (FAILED(hr)) {
        return hr;
    }
    return D3DXCreateVolumeTextureFromFileInMemoryEx(device, file.m_data, file.m_size, width,
                                                     height, depth, mipLevels, usage, format,
                                                     pool, filter, mipFilter, colorKey, info,
                                                     palette, texture);
}

// D3DXCreateVolumeTextureFromResourceExA: makes a volume texture from a resource.
HRESULT __stdcall D3DXCreateVolumeTextureFromResourceExA(IDirect3DDevice9 *device, HMODULE module,
                                                         LPCSTR name, UINT width, UINT height,
                                                         UINT depth, UINT mipLevels, DWORD usage,
                                                         D3DFORMAT format, D3DPOOL pool,
                                                         DWORD filter, DWORD mipFilter,
                                                         D3DCOLOR colorKey, D3DXIMAGE_INFO *info,
                                                         PALETTEENTRY *palette,
                                                         IDirect3DVolumeTexture9 **texture)
{
    CD3DXResource resource;

    HRESULT hr = resource.Open(module, name, 1, 0);
    if (FAILED(hr)) {
        return hr;
    }
    return D3DXCreateVolumeTextureFromFileInMemoryEx(device, resource.m_data, resource.m_size,
                                                     width, height, depth, mipLevels, usage,
                                                     format, pool, filter, mipFilter, colorKey,
                                                     info, palette, texture);
}

// D3DXCreateVolumeTextureFromResourceExW: makes a volume texture from a resource with a wide name.
HRESULT __stdcall D3DXCreateVolumeTextureFromResourceExW(IDirect3DDevice9 *device, HMODULE module,
                                                         LPCWSTR name, UINT width, UINT height,
                                                         UINT depth, UINT mipLevels, DWORD usage,
                                                         D3DFORMAT format, D3DPOOL pool,
                                                         DWORD filter, DWORD mipFilter,
                                                         D3DCOLOR colorKey, D3DXIMAGE_INFO *info,
                                                         PALETTEENTRY *palette,
                                                         IDirect3DVolumeTexture9 **texture)
{
    CD3DXResource resource;

    HRESULT hr = resource.Open(module, name, 1, 1);
    if (FAILED(hr)) {
        return hr;
    }
    return D3DXCreateVolumeTextureFromFileInMemoryEx(device, resource.m_data, resource.m_size,
                                                     width, height, depth, mipLevels, usage,
                                                     format, pool, filter, mipFilter, colorKey,
                                                     info, palette, texture);
}

// D3DXCreateVolumeTextureFromFileInMemory: the same with the size, format and filters of the image itself.
HRESULT __stdcall D3DXCreateVolumeTextureFromFileInMemory(IDirect3DDevice9 *device,
                                                          const void *data, UINT size,
                                                          IDirect3DVolumeTexture9 **texture)
{
    return D3DXCreateVolumeTextureFromFileInMemoryEx(device, data, size, D3DX_DEFAULT, D3DX_DEFAULT,
                                                     D3DX_DEFAULT, D3DX_DEFAULT, 0, D3DFMT_UNKNOWN,
                                                     D3DPOOL_MANAGED, D3DX_DEFAULT, D3DX_DEFAULT, 0,
                                                     0, 0, texture);
}

// D3DXCreateTextureFromFileA: the same with the size, format and filters of the image itself.
HRESULT __stdcall D3DXCreateTextureFromFileA(IDirect3DDevice9 *device, LPCSTR name,
                                             IDirect3DTexture9 **texture)
{
    return D3DXCreateTextureFromFileExA(device, name, D3DX_DEFAULT, D3DX_DEFAULT, D3DX_DEFAULT, 0,
                                        D3DFMT_UNKNOWN, D3DPOOL_MANAGED, D3DX_DEFAULT, D3DX_DEFAULT,
                                        0, 0, 0, texture);
}

// D3DXCreateTextureFromFileW: the same with the size, format and filters of the image itself.
HRESULT __stdcall D3DXCreateTextureFromFileW(IDirect3DDevice9 *device, LPCWSTR name,
                                             IDirect3DTexture9 **texture)
{
    return D3DXCreateTextureFromFileExW(device, name, D3DX_DEFAULT, D3DX_DEFAULT, D3DX_DEFAULT, 0,
                                        D3DFMT_UNKNOWN, D3DPOOL_MANAGED, D3DX_DEFAULT, D3DX_DEFAULT,
                                        0, 0, 0, texture);
}

// D3DXCreateTextureFromResourceA: the same with the size, format and filters of the image itself.
HRESULT __stdcall D3DXCreateTextureFromResourceA(IDirect3DDevice9 *device, HMODULE module,
                                                 LPCSTR name, IDirect3DTexture9 **texture)
{
    return D3DXCreateTextureFromResourceExA(device, module, name, D3DX_DEFAULT, D3DX_DEFAULT,
                                            D3DX_DEFAULT, 0, D3DFMT_UNKNOWN, D3DPOOL_MANAGED,
                                            D3DX_DEFAULT, D3DX_DEFAULT, 0, 0, 0, texture);
}

// D3DXCreateTextureFromResourceW: the same with the size, format and filters of the image itself.
HRESULT __stdcall D3DXCreateTextureFromResourceW(IDirect3DDevice9 *device, HMODULE module,
                                                 LPCWSTR name, IDirect3DTexture9 **texture)
{
    return D3DXCreateTextureFromResourceExW(device, module, name, D3DX_DEFAULT, D3DX_DEFAULT,
                                            D3DX_DEFAULT, 0, D3DFMT_UNKNOWN, D3DPOOL_MANAGED,
                                            D3DX_DEFAULT, D3DX_DEFAULT, 0, 0, 0, texture);
}

// D3DXCreateCubeTextureFromFileA: the same with the size, format and filters of the image itself.
HRESULT __stdcall D3DXCreateCubeTextureFromFileA(IDirect3DDevice9 *device, LPCSTR name,
                                                 IDirect3DCubeTexture9 **texture)
{
    return D3DXCreateCubeTextureFromFileExA(device, name, D3DX_DEFAULT, D3DX_DEFAULT, 0,
                                            D3DFMT_UNKNOWN, D3DPOOL_MANAGED, D3DX_DEFAULT,
                                            D3DX_DEFAULT, 0, 0, 0, texture);
}

// D3DXCreateCubeTextureFromFileW: the same with the size, format and filters of the image itself.
HRESULT __stdcall D3DXCreateCubeTextureFromFileW(IDirect3DDevice9 *device, LPCWSTR name,
                                                 IDirect3DCubeTexture9 **texture)
{
    return D3DXCreateCubeTextureFromFileExW(device, name, D3DX_DEFAULT, D3DX_DEFAULT, 0,
                                            D3DFMT_UNKNOWN, D3DPOOL_MANAGED, D3DX_DEFAULT,
                                            D3DX_DEFAULT, 0, 0, 0, texture);
}

// D3DXCreateCubeTextureFromResourceA: the same with the size, format and filters of the image itself.
HRESULT __stdcall D3DXCreateCubeTextureFromResourceA(IDirect3DDevice9 *device, HMODULE module,
                                                     LPCSTR name, IDirect3DCubeTexture9 **texture)
{
    return D3DXCreateCubeTextureFromResourceExA(device, module, name, D3DX_DEFAULT, D3DX_DEFAULT, 0,
                                                D3DFMT_UNKNOWN, D3DPOOL_MANAGED, D3DX_DEFAULT,
                                                D3DX_DEFAULT, 0, 0, 0, texture);
}

// D3DXCreateCubeTextureFromResourceW: the same with the size, format and filters of the image itself.
HRESULT __stdcall D3DXCreateCubeTextureFromResourceW(IDirect3DDevice9 *device, HMODULE module,
                                                     LPCWSTR name, IDirect3DCubeTexture9 **texture)
{
    return D3DXCreateCubeTextureFromResourceExW(device, module, name, D3DX_DEFAULT, D3DX_DEFAULT, 0,
                                                D3DFMT_UNKNOWN, D3DPOOL_MANAGED, D3DX_DEFAULT,
                                                D3DX_DEFAULT, 0, 0, 0, texture);
}

// D3DXCreateVolumeTextureFromFileA: the same with the size, format and filters of the image itself.
HRESULT __stdcall D3DXCreateVolumeTextureFromFileA(IDirect3DDevice9 *device, LPCSTR name,
                                                   IDirect3DVolumeTexture9 **texture)
{
    return D3DXCreateVolumeTextureFromFileExA(device, name, D3DX_DEFAULT, D3DX_DEFAULT,
                                              D3DX_DEFAULT, D3DX_DEFAULT, 0, D3DFMT_UNKNOWN,
                                              D3DPOOL_MANAGED, D3DX_DEFAULT, D3DX_DEFAULT, 0, 0, 0,
                                              texture);
}

// D3DXCreateVolumeTextureFromFileW: the same with the size, format and filters of the image itself.
HRESULT __stdcall D3DXCreateVolumeTextureFromFileW(IDirect3DDevice9 *device, LPCWSTR name,
                                                   IDirect3DVolumeTexture9 **texture)
{
    return D3DXCreateVolumeTextureFromFileExW(device, name, D3DX_DEFAULT, D3DX_DEFAULT,
                                              D3DX_DEFAULT, D3DX_DEFAULT, 0, D3DFMT_UNKNOWN,
                                              D3DPOOL_MANAGED, D3DX_DEFAULT, D3DX_DEFAULT, 0, 0, 0,
                                              texture);
}

// D3DXCreateVolumeTextureFromResourceA: the same with the size, format and filters of the image itself.
HRESULT __stdcall D3DXCreateVolumeTextureFromResourceA(IDirect3DDevice9 *device, HMODULE module,
                                                       LPCSTR name,
                                                       IDirect3DVolumeTexture9 **texture)
{
    return D3DXCreateVolumeTextureFromResourceExA(device, module, name, D3DX_DEFAULT, D3DX_DEFAULT,
                                                  D3DX_DEFAULT, D3DX_DEFAULT, 0, D3DFMT_UNKNOWN,
                                                  D3DPOOL_MANAGED, D3DX_DEFAULT, D3DX_DEFAULT, 0, 0,
                                                  0, texture);
}

// D3DXCreateVolumeTextureFromResourceW: the same with the size, format and filters of the image itself.
HRESULT __stdcall D3DXCreateVolumeTextureFromResourceW(IDirect3DDevice9 *device, HMODULE module,
                                                       LPCWSTR name,
                                                       IDirect3DVolumeTexture9 **texture)
{
    return D3DXCreateVolumeTextureFromResourceExW(device, module, name, D3DX_DEFAULT, D3DX_DEFAULT,
                                                  D3DX_DEFAULT, D3DX_DEFAULT, 0, D3DFMT_UNKNOWN,
                                                  D3DPOOL_MANAGED, D3DX_DEFAULT, D3DX_DEFAULT, 0, 0,
                                                  0, texture);
}
