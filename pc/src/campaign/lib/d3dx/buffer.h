// buffer.h -- the counted block of memory that D3DX returns results in
#ifndef CAMPAIGN_LIB_D3DX_BUFFER_H
#define CAMPAIGN_LIB_D3DX_BUFFER_H

#include "../../core/windows_com.h"

extern "C" __declspec(selectany) const GUID IID_ID3DXBuffer =
    {0x932e6a7e, 0xc68e, 0x45dd, {0xa7, 0xbf, 0x53, 0xd1, 0x9c, 0x86, 0xdb, 0x1f}};

struct ID3DXBuffer : public IUnknown {
    virtual void *__stdcall GetBufferPointer() = 0;
    virtual unsigned long __stdcall GetBufferSize() = 0;
};

class CD3DXBuffer : public ID3DXBuffer {
public:
    CD3DXBuffer();
    HRESULT __stdcall QueryInterface(const GUID &iid, void **out);
    unsigned long __stdcall AddRef();
    unsigned long __stdcall Release();
    void *__stdcall GetBufferPointer();
    unsigned long __stdcall GetBufferSize();
    virtual ~CD3DXBuffer();
    virtual HRESULT Init(unsigned long size);

protected:
    unsigned long ReferenceCount;
    unsigned long BufferSize;
    unsigned char *Buffer;
};

// A buffer whose block starts at a multiple of 16. The byte in front of the block says by how much
// it was moved. The name is invented.
class CD3DXAlignedBuffer : public CD3DXBuffer {
public:
    CD3DXAlignedBuffer() {}
    virtual ~CD3DXAlignedBuffer();                                                  // 0x69771f
    virtual HRESULT Init(unsigned long size);                                       // 0x697756
};

// A buffer that holds pointers to strings at its start and the strings at its end. The names of
// its members are invented.
class CD3DXStringBuffer : public CD3DXBuffer {
public:
    CD3DXStringBuffer();                                                            // 0x69799f
    virtual HRESULT Init(unsigned long size);                                       // 0x697787
    virtual HRESULT Add(const char *string);                                        // 0x6977ab

private:
    char **NextPointer;
    char *Strings;
};

HRESULT D3DXCreateBuffer(unsigned long size, ID3DXBuffer **buffer);                 // 0x697933
HRESULT CreateBuffer(unsigned long size, ID3DXBuffer **buffer);                     // 0x697a2f
HRESULT CreateStringBuffer(unsigned long size, CD3DXStringBuffer **buffer);         // 0x6979d1
HRESULT CreateAlignedBuffer(unsigned long size, ID3DXBuffer **buffer);              // 0x697a34

#endif
