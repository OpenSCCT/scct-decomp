// versus_d3d_texture_upload_link.cpp -- the allocation functions FD3DTexture::Cache calls

#include "versus_d3d_texture.h"

// operator new (0x42e0)
void *operator new(unsigned int Size)
{
    return GMalloc->Malloc(Size, L"new");
}

// operator delete, which the link expands where it is called
void operator delete(void *Data)
{
    GMalloc->Free(Data);
}
