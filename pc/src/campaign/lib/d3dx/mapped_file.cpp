// mapped_file.cpp -- D3DX 9: opens a file or a resource of a module as a block of memory
//
// The name CD3DXResource::Close is the library's own. The others are invented.
#include "mapped_file.h"
#include "d3dx_error.h"

#define CP_UTF8 65001
#define GENERIC_WRITE 0x40000000
#define CREATE_ALWAYS 2
#define FILE_FLAG_RANDOM_ACCESS 0x10000000
#define PAGE_READONLY 2
#define FILE_MAP_READ 4
#define RT_BITMAP 2
#define RT_RCDATA 10

extern "C" {
void *__cdecl _alloca(unsigned int size);
__declspec(dllimport) HANDLE __stdcall CreateFileMappingA(HANDLE file, SECURITY_ATTRIBUTES *security,
                                                          DWORD protection, DWORD sizeHigh, DWORD sizeLow,
                                                          LPCSTR name);
__declspec(dllimport) LPVOID __stdcall MapViewOfFile(HANDLE mapping, DWORD access, DWORD offsetHigh,
                                                     DWORD offsetLow, DWORD size);
__declspec(dllimport) BOOL __stdcall UnmapViewOfFile(LPCVOID address);
__declspec(dllimport) DWORD __stdcall GetFileSize(HANDLE file, LPDWORD sizeHigh);
__declspec(dllimport) HANDLE __stdcall FindResourceA(HMODULE module, const void *name, UINT type);
__declspec(dllimport) HANDLE __stdcall FindResourceW(HMODULE module, const void *name, UINT type);
__declspec(dllimport) DWORD __stdcall SizeofResource(HMODULE module, HANDLE resource);
__declspec(dllimport) HANDLE __stdcall LoadResource(HMODULE module, HANDLE resource);
__declspec(dllimport) LPVOID __stdcall LockResource(HANDLE resource);
__declspec(dllimport) BOOL __stdcall DeleteObject(HANDLE object);
}

// CD3DXFile::CD3DXFile: starts without a file.
CD3DXFile::CD3DXFile()
{
    m_file = INVALID_HANDLE_VALUE;
    m_mapping = INVALID_HANDLE_VALUE;
    m_data = 0;
    m_size = 0;
}

// CD3DXFile::Open: maps a file into memory to read it. On Windows 9x a wide name is converted first.
HRESULT CD3DXFile::Open(const void *name, BOOL wide)
{
    if (!name) {
        return D3DERR_INVALIDCALL;
    }

    if (wide) {
        OSVERSIONINFOA version;
        version.dwOSVersionInfoSize = sizeof(version);
        GetVersionExA(&version);
        if (version.dwPlatformId != VER_PLATFORM_WIN32_NT) {
            int length = WideCharToMultiByte(CP_UTF8, 0, (LPCWSTR)name, -1, 0, 0, 0, 0);
            char *narrow = (char *)_alloca(length);
            WideCharToMultiByte(CP_UTF8, 0, (LPCWSTR)name, -1, narrow, length, 0, 0);
            name = narrow;
            wide = 0;
        }
    }

    if (wide) {
        m_file = CreateFileW((LPCWSTR)name, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING,
                             FILE_FLAG_RANDOM_ACCESS, 0);
    } else {
        m_file = CreateFileA((LPCSTR)name, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING,
                             FILE_FLAG_RANDOM_ACCESS, 0);
    }
    if (m_file == INVALID_HANDLE_VALUE) {
        GetLastError();
        return D3DXERR_INVALIDDATA;
    }

    m_mapping = CreateFileMappingA(m_file, 0, PAGE_READONLY, 0, 0, 0);
    if (m_mapping == INVALID_HANDLE_VALUE) {
        GetLastError();
        return D3DXERR_INVALIDDATA;
    }

    m_size = GetFileSize(m_file, 0);
    if (m_size == (DWORD)-1) {
        GetLastError();
        return D3DXERR_INVALIDDATA;
    }

    if (m_size != 0) {
        m_data = MapViewOfFile(m_mapping, FILE_MAP_READ, 0, 0, 0);
        if (!m_data) {
            GetLastError();
            return D3DXERR_INVALIDDATA;
        }
    } else {
        m_data = 0;
    }
    return S_OK;
}

// CD3DXFile::Create: makes an empty file to write to. On Windows 9x a wide name is converted first.
HRESULT CD3DXFile::Create(const void *name, BOOL wide)
{
    if (!name) {
        return D3DERR_INVALIDCALL;
    }

    if (wide) {
        OSVERSIONINFOA version;
        version.dwOSVersionInfoSize = sizeof(version);
        GetVersionExA(&version);
        if (version.dwPlatformId != VER_PLATFORM_WIN32_NT) {
            int length = WideCharToMultiByte(CP_UTF8, 0, (LPCWSTR)name, -1, 0, 0, 0, 0);
            char *narrow = (char *)_alloca(length);
            WideCharToMultiByte(CP_UTF8, 0, (LPCWSTR)name, -1, narrow, length, 0, 0);
            name = narrow;
            wide = 0;
        }
    }

    if (wide) {
        m_file = CreateFileW((LPCWSTR)name, GENERIC_WRITE, 0, 0, CREATE_ALWAYS, 0, 0);
    } else {
        m_file = CreateFileA((LPCSTR)name, GENERIC_WRITE, 0, 0, CREATE_ALWAYS, 0, 0);
    }
    if (m_file == INVALID_HANDLE_VALUE) {
        GetLastError();
        return D3DXERR_INVALIDDATA;
    }
    return S_OK;
}

// CD3DXFile::Close: gives the memory and the file back.
HRESULT CD3DXFile::Close()
{
    if (m_data) {
        UnmapViewOfFile(m_data);
        m_data = 0;
        m_size = 0;
    }
    if (m_mapping != INVALID_HANDLE_VALUE) {
        CloseHandle(m_mapping);
        m_mapping = INVALID_HANDLE_VALUE;
    }
    if (m_file != INVALID_HANDLE_VALUE) {
        CloseHandle(m_file);
        m_file = INVALID_HANDLE_VALUE;
    }
    return S_OK;
}

// CD3DXFile::~CD3DXFile: closes the file if one is open.
CD3DXFile::~CD3DXFile()
{
    if (m_file != INVALID_HANDLE_VALUE) {
        Close();
    }
}

// CD3DXResource::CD3DXResource: starts without a resource.
CD3DXResource::CD3DXResource()
{
    m_resource = 0;
    m_data = 0;
    m_size = 0;
}

// CD3DXResource::~CD3DXResource: gives the resource back if one is loaded.
CD3DXResource::~CD3DXResource()
{
    if (m_resource) {
        DeleteObject(m_resource);
    }
}

// CD3DXResource::Close: gives the resource back.
HRESULT CD3DXResource::Close()
{
    if (m_resource) {
        DeleteObject(m_resource);
    }
    m_resource = 0;
    m_data = 0;
    m_size = 0;
    return S_OK;
}

// CD3DXResource::Open: loads a bitmap or else raw data from the resources of a module.
HRESULT CD3DXResource::Open(HMODULE module, const void *name, BOOL bitmap, BOOL wide)
{
    HANDLE resource = 0;

    if (m_resource) {
        Close();
    }

    if (wide) {
        if (bitmap) {
            resource = FindResourceW(module, name, RT_BITMAP);
        }
        if (!resource) {
            resource = FindResourceW(module, name, RT_RCDATA);
        }
    } else {
        if (bitmap) {
            resource = FindResourceA(module, name, RT_BITMAP);
        }
        if (!resource) {
            resource = FindResourceA(module, name, RT_RCDATA);
        }
    }
    if (!resource) {
        GetLastError();
        return D3DXERR_INVALIDDATA;
    }

    m_size = SizeofResource(module, resource);
    if (!m_size) {
        GetLastError();
        return D3DXERR_INVALIDDATA;
    }
    m_resource = LoadResource(module, resource);
    if (!m_resource) {
        GetLastError();
        return D3DXERR_INVALIDDATA;
    }
    m_data = LockResource(m_resource);
    if (!m_data) {
        GetLastError();
        return D3DXERR_INVALIDDATA;
    }
    return S_OK;
}
