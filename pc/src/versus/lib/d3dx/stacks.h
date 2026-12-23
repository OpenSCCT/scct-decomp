/* stacks.h -- D3DX8 growing stacks of numbers and strings (cd3dxstack.obj) */

#ifndef VERSUS_LIB_D3DX_STACKS_H
#define VERSUS_LIB_D3DX_STACKS_H

#include "buffer.h"
#include "../unicows/windows_dispatch_types.h"

/* Growing stack of DWORDs. */
class CD3DXDwStack {
public:
    CD3DXDwStack();
    ~CD3DXDwStack();
    HRESULT Push(DWORD value);
    HRESULT Pop(DWORD *value);
    HRESULT GetLastError();

private:
    DWORD *values;
    unsigned int count;
    unsigned int capacity;
    HRESULT error;
};

/* Growing stack of strings it owns. */
class CD3DXSzStack {
public:
    CD3DXSzStack();
    ~CD3DXSzStack();
    HRESULT Push(char *value);
    HRESULT Pop(char **value);
    HRESULT GetLastError();
    HRESULT GenerateStringBuffer(ID3DXBuffer **buffer);

private:
    char **values;
    unsigned int count;
    unsigned int capacity;
    HRESULT error;
    unsigned int totalLength;
};

#endif
