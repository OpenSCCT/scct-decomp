// mapped_file.h -- D3DX 9: a file or a resource of a module as a block of memory
//
// The name CD3DXResource is that of the library's own object. CD3DXFile and the names of the members are
// invented in the same pattern.
#ifndef CAMPAIGN_LIB_D3DX_MAPPED_FILE_H
#define CAMPAIGN_LIB_D3DX_MAPPED_FILE_H

#include "../../core/windows_api.h"
#include "../../core/windows_com.h"

class CD3DXFile {
public:
    CD3DXFile();
    ~CD3DXFile();

    HRESULT Open(const void *name, BOOL wide);
    HRESULT Create(const void *name, BOOL wide);
    HRESULT Close();

    HANDLE m_file;
    HANDLE m_mapping;
    void *m_data;
    DWORD m_size;
};

class CD3DXResource {
public:
    CD3DXResource();
    ~CD3DXResource();

    HRESULT Open(HMODULE module, const void *name, BOOL bitmap, BOOL wide);
    HRESULT Close();

    HANDLE m_resource;
    void *m_data;
    DWORD m_size;
};

#endif
