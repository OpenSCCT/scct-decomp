// buffer.cpp -- CD3DXBuffer: the counted block of memory that D3DX returns results in
// The names of its members are those of the same D3DX class in Versus.

#include <string.h>

#include "../../core/windows_com.h"
#include "buffer.h"
#include "d3dx_error.h"

// CD3DXBuffer::CD3DXBuffer: the constructor.
CD3DXBuffer::CD3DXBuffer()
{
    ReferenceCount = 1;
    Buffer = 0;
    BufferSize = 0;
}

// CD3DXBuffer::~CD3DXBuffer: the destructor.
CD3DXBuffer::~CD3DXBuffer()
{
    delete[] Buffer;
}

// CD3DXBuffer::Init: allocates the block.
HRESULT CD3DXBuffer::Init(unsigned long size)
{
    Buffer = new unsigned char[size];
    if (!Buffer) {
        return E_OUTOFMEMORY;
    }
    BufferSize = size;
    return S_OK;
}

// CD3DXBuffer::QueryInterface: the interface with an identifier.
HRESULT __stdcall CD3DXBuffer::QueryInterface(const GUID &iid, void **out)
{
    *out = 0;
    if (!memcmp(&iid, &IID_IUnknown, sizeof(GUID))) {
        *out = static_cast<IUnknown *>(this);
        AddRef();
        return S_OK;
    }
    if (!memcmp(&iid, &IID_ID3DXBuffer, sizeof(GUID))) {
        *out = static_cast<ID3DXBuffer *>(this);
        AddRef();
        return S_OK;
    }
    return E_NOINTERFACE;
}

// CD3DXBuffer::AddRef: one more reference.
unsigned long __stdcall CD3DXBuffer::AddRef()
{
    return ++ReferenceCount;
}

// CD3DXBuffer::Release: one reference less. The last one deletes the buffer.
unsigned long __stdcall CD3DXBuffer::Release()
{
    unsigned long references = ReferenceCount--;
    if (references == 1)
        delete this;
    return references - 1;
}

// CD3DXBuffer::GetBufferPointer: the block.
void *__stdcall CD3DXBuffer::GetBufferPointer()
{
    return Buffer;
}

// CD3DXBuffer::GetBufferSize: its size in bytes.
unsigned long __stdcall CD3DXBuffer::GetBufferSize()
{
    return BufferSize;
}

// Moves the block back to where the memory starts.
CD3DXAlignedBuffer::~CD3DXAlignedBuffer()
{
    if (Buffer) {
        Buffer -= Buffer[-1];
    }
}

// Takes the memory and moves the block to the next multiple of 16.
HRESULT CD3DXAlignedBuffer::Init(unsigned long size)
{
    BufferSize = size;
    HRESULT result = CD3DXBuffer::Init(size + 16);
    if (FAILED(result)) {
        return result;
    }
    unsigned char distance = (unsigned char)(16 - ((unsigned char)Buffer & 15));
    Buffer += distance;
    Buffer[-1] = distance;
    return result;
}

// Constructs a buffer without strings.
CD3DXStringBuffer::CD3DXStringBuffer()
{
    NextPointer = NULL;
    Strings = NULL;
}

// Takes the memory. The strings fill it from the end.
HRESULT CD3DXStringBuffer::Init(unsigned long size)
{
    HRESULT result = CD3DXBuffer::Init(size);
    if (FAILED(result)) {
        return result;
    }
    NextPointer = (char **)Buffer;
    Strings = (char *)Buffer + BufferSize;
    return S_OK;
}

// Adds a copy of a string. A full buffer grows by a fifth at least. Invented name.
HRESULT CD3DXStringBuffer::Add(const char *string)
{
    unsigned int length = strlen(string);
    if ((char *)(NextPointer + 1) > Strings - length - 1) {
        unsigned long grown = (unsigned long)(BufferSize * 1.2f);
        unsigned long needed = BufferSize + length;
        unsigned long size = needed > grown ? needed : grown;
        char **pointers = new char *[(size + 3) / sizeof(char *)];
        if (!pointers) {
            return E_OUTOFMEMORY;
        }
        unsigned int used = (char *)Buffer - Strings + BufferSize;
        char *strings = (char *)pointers - used + size;
        memcpy(strings, Strings, used);
        char **target = pointers;
        char **source = (char **)Buffer;
        int moved = strings - Strings;
        while (source < NextPointer) {
            *target = *source + moved;
            target++;
            source++;
        }
        delete[] Buffer;
        Buffer = (unsigned char *)pointers;
        BufferSize = size;
        NextPointer = target;
        Strings = strings;
    }
    Strings -= length + 1;
    strcpy(Strings, string);
    *NextPointer = Strings;
    NextPointer++;
    return S_OK;
}

// D3DXCreateBuffer: creates a buffer of a size.
HRESULT D3DXCreateBuffer(unsigned long size, ID3DXBuffer **buffer)
{
    if (!buffer) {
        return D3DERR_INVALIDCALL;
    }
    CD3DXBuffer *created = new CD3DXBuffer;
    if (!created) {
        return E_OUTOFMEMORY;
    }
    HRESULT result = created->Init(size);
    if (FAILED(result)) {
        delete created;
        return result;
    }
    *buffer = created;
    return S_OK;
}

// Creates a buffer for strings. Invented name.
HRESULT CreateStringBuffer(unsigned long size, CD3DXStringBuffer **buffer)
{
    if (!buffer) {
        return D3DERR_INVALIDCALL;
    }
    CD3DXStringBuffer *created = new CD3DXStringBuffer;
    if (!created) {
        return E_OUTOFMEMORY;
    }
    HRESULT result = created->Init(size);
    if (FAILED(result)) {
        delete created;
        return result;
    }
    *buffer = created;
    return S_OK;
}

// Creates a buffer of a size, as the function above does. Invented name.
HRESULT CreateBuffer(unsigned long size, ID3DXBuffer **buffer)
{
    return D3DXCreateBuffer(size, buffer);
}

// Creates a buffer whose block starts at a multiple of 16. Invented name.
HRESULT CreateAlignedBuffer(unsigned long size, ID3DXBuffer **buffer)
{
    if (!buffer) {
        return D3DERR_INVALIDCALL;
    }
    CD3DXAlignedBuffer *created = new CD3DXAlignedBuffer;
    if (!created) {
        return E_OUTOFMEMORY;
    }
    HRESULT result = created->Init(size);
    if (FAILED(result)) {
        delete created;
        return result;
    }
    *buffer = created;
    return S_OK;
}
