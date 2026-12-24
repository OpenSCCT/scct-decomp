// d3d_resources.cpp -- the vertex and index buffers that the Direct3D device keeps, and how it finds them
#include "d3d_resources.h"

enum {
    DYNAMIC_VertexBytes = 0x10000,      // the size of a new dynamic vertex buffer
    DYNAMIC_IndexBytes = 0x4000
};

// Gives the memory of a buffer to write to. The name is invented.
template <class T> inline void *LockBuffer(T *Buffer, UINT Offset, UINT Size, DWORD Flags)
{
    void *Data = 0;
    Buffer->Lock(Offset, Size, &Data, Flags);
    return Data;
}

// GetResourceHash: the place of a cache identifier in the hash table. The name is invented.
DWORD GetResourceHash(QWORD CacheId)
{
    return ((((DWORD)CacheId >> 4) & 0xff0) + (((DWORD)CacheId >> 16) & 0xf)) ^ ((DWORD)CacheId & 0xfff);
}

// FD3DResource::FD3DResource: enters the resource into the list and the hash table of the device. The name is
// from Versus.
FD3DResource::FD3DResource(UD3DRenderDevice *InRenDev, QWORD InCacheId)
    : RenDev(InRenDev), CacheId(InCacheId), CachedRevision(0)
{
    NextResource = RenDev->ResourceList;
    RenDev->ResourceList = this;
    HashIndex = GetResourceHash(CacheId);
    HashNext = RenDev->ResourceHash[HashIndex];
    RenDev->ResourceHash[HashIndex] = this;
    LastFrameUsed = 0;
}

// FD3DResource::~FD3DResource: takes the resource out of the list and the hash table. The name is from Versus.
FD3DResource::~FD3DResource()
{
    if (RenDev->ResourceList != this) {
        for (FD3DResource *Resource = RenDev->ResourceList; Resource; Resource = Resource->NextResource) {
            if (Resource->NextResource == this) {
                Resource->NextResource = NextResource;
                break;
            }
        }
    } else {
        RenDev->ResourceList = NextResource;
    }
    NextResource = 0;

    FD3DResource *&HashHead = RenDev->ResourceHash[HashIndex];
    if (HashHead != this) {
        for (FD3DResource *Resource = HashHead; Resource; Resource = Resource->HashNext) {
            if (Resource->HashNext == this) {
                Resource->HashNext = HashNext;
                HashNext = 0;
                return;
            }
        }
    } else {
        HashHead = HashNext;
    }
    HashNext = 0;
}

// FD3DTexture::FD3DTexture: a texture without contents. The name is from Versus.
FD3DTexture::FD3DTexture(UD3DRenderDevice *InRenDev, QWORD InCacheId)
    : FD3DResource(InRenDev, InCacheId), RenderTarget(0), DepthBuffer(0), Texture(0), CubeTexture(0),
      VolumeTexture(0)
{
    USize = VSize = FirstMip = NumMips = 0;
    Format = D3DFMT_UNKNOWN;
}

// FD3DVertexStream::FD3DVertexStream: a stream without contents. The name is from Versus.
FD3DVertexStream::FD3DVertexStream(UD3DRenderDevice *InRenDev, QWORD InCacheId)
    : FD3DResource(InRenDev, InCacheId), VertexBuffer(0), Size(0)
{
}

// FD3DIndexBuffer::FD3DIndexBuffer: a buffer without contents. The name is from Versus.
FD3DIndexBuffer::FD3DIndexBuffer(UD3DRenderDevice *InRenDev, QWORD InCacheId)
    : FD3DResource(InRenDev, InCacheId), IndexBuffer(0)
{
}

// FD3DVertexStream::Flush: gives the buffer back. The name is from Versus.
void FD3DVertexStream::Flush()
{
    CachedRevision--;
    if (VertexBuffer) {
        VertexBuffer->Release();
        VertexBuffer = 0;
    }
}

// FD3DVertexStream::Cache: copies the vertices of the engine's stream. The name is from Versus.
void FD3DVertexStream::Cache(FVertexStream *Source)
{
    INT NewSize = Source->GetSize();
    if (NewSize) {
        if (!VertexBuffer || Size != NewSize) {
            if (VertexBuffer)
                VertexBuffer->Release();
            RenDev->CreateVertexBuffer(NewSize, D3DUSAGE_WRITEONLY, D3DPOOL_MANAGED, &VertexBuffer);
            Size = NewSize;
        }
        void *Data = LockBuffer(VertexBuffer, 0, NewSize, 0);
        if (Source->VirtualSlot1())
            appMemcpy(Data, (void *)Source->VirtualSlot1(), NewSize);
        else
            Source->GetStreamData(Data, 0, NewSize / Source->GetStride());
        VertexBuffer->Unlock();
        CachedRevision = Source->GetRevision();
    }
}

// FD3DDynamicVertexStream::Allocate: replaces the buffer with one of another size. The name is from Versus.
void FD3DDynamicVertexStream::Allocate(INT NewSize)
{
    if (VertexBuffer) {
        VertexBuffer->Release();
        VertexBuffer = 0;
    }
    Size = NewSize;
    Offset = 0;
    RenDev->CreateVertexBuffer(NewSize, D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY, D3DPOOL_DEFAULT,
                               &VertexBuffer);
}

// FD3DDynamicVertexStream::AddVertices: copies a stream behind the last one and returns the number of its first
// vertex. The name is from Versus.
INT FD3DDynamicVertexStream::AddVertices(FVertexStream *Source)
{
    INT NewSize = Source->GetSize();
    INT Stride = Source->GetStride();
    DWORD Flags = D3DLOCK_NOOVERWRITE;
    if (NewSize > Size) {
        Allocate(NewSize);
        Flags = D3DLOCK_DISCARD;
    }
    if (Offset + NewSize + Stride > Size
        || (DWORD)(Offset + NewSize + Stride) / Stride > RenDev->Caps.MaxVertexIndex) {
        Offset = 0;
        Flags = D3DLOCK_DISCARD;
    }
    INT Start = (Offset + Stride - 1) / Stride * Stride;
    Offset = Start + NewSize;
    if (NewSize) {
        void *Data = LockBuffer(VertexBuffer, Start, NewSize, Flags);
        Source->GetStreamData(Data, 0, NewSize / Stride);
        VertexBuffer->Unlock();
    }
    return Start / Stride;
}

// FD3DIndexBuffer::Flush: gives the buffer back. The name is from Versus.
void FD3DIndexBuffer::Flush()
{
    CachedRevision--;
    if (IndexBuffer) {
        IndexBuffer->Release();
        IndexBuffer = 0;
    }
}

// FD3DIndexBuffer::Cache: copies the indices of the engine's buffer. The name is from Versus.
void FD3DIndexBuffer::Cache(FIndexBuffer *Source)
{
    INT NewSize = Source->GetSize();
    if (NewSize) {
        if (!IndexBuffer || Size != NewSize) {
            if (IndexBuffer)
                IndexBuffer->Release();
            RenDev->CreateIndexBuffer(NewSize, D3DUSAGE_WRITEONLY, D3DPOOL_MANAGED, &IndexBuffer);
        }
        if (CachedRevision != Source->GetRevision()) {
            void *Data = LockBuffer(IndexBuffer, 0, NewSize, 0);
            if (Source->VirtualSlot1())
                appMemcpy(Data, (void *)Source->VirtualSlot1(), Source->GetSize());
            else
                Source->GetContents(Data);
            IndexBuffer->Unlock();
        }
        CachedRevision = Source->GetRevision();
        Size = NewSize;
    }
}

// FD3DDynamicIndexBuffer::Allocate: replaces the buffer with one of another size. The name is invented.
void FD3DDynamicIndexBuffer::Allocate(INT NewSize)
{
    if (IndexBuffer) {
        IndexBuffer->Release();
        IndexBuffer = 0;
    }
    Size = NewSize;
    Offset = 0;
    RenDev->CreateIndexBuffer(NewSize, D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY, D3DPOOL_DEFAULT,
                               &IndexBuffer);
}

// FD3DDynamicIndexBuffer::AddIndices: copies a buffer behind the last one and returns the number of its first
// index. The name is invented.
INT FD3DDynamicIndexBuffer::AddIndices(FIndexBuffer *Source)
{
    INT NewSize = Source->GetSize();
    DWORD Flags = D3DLOCK_NOOVERWRITE;
    if (NewSize > Size) {
        Allocate(NewSize);
        Flags = D3DLOCK_DISCARD;
    }
    if (Offset + NewSize > Size) {
        Offset = 0;
        Flags = D3DLOCK_DISCARD;
    }
    INT Start = Offset;
    void *Data = LockBuffer(IndexBuffer, Start, NewSize, Flags);
    Source->GetContents(Data);
    IndexBuffer->Unlock();
    Offset = Start + NewSize;
    return Start / 2;
}

// FD3DVertexStream::~FD3DVertexStream: gives the buffer back. The name is from Versus.
FD3DVertexStream::~FD3DVertexStream()
{
    Flush();
}

// FD3DDynamicVertexStream::FD3DDynamicVertexStream: makes the buffer. The name is from Versus.
FD3DDynamicVertexStream::FD3DDynamicVertexStream(UD3DRenderDevice *InRenDev) : FD3DVertexStream(InRenDev, 0)
{
    Size = DYNAMIC_VertexBytes;
    Offset = 0;
    RenDev->CreateVertexBuffer(DYNAMIC_VertexBytes, D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY, D3DPOOL_DEFAULT,
                               &VertexBuffer);
}

// FD3DDynamicVertexStream::~FD3DDynamicVertexStream: the base class gives the buffer back. The name is from Versus.
FD3DDynamicVertexStream::~FD3DDynamicVertexStream()
{
}

// FD3DIndexBuffer::~FD3DIndexBuffer: gives the buffer back. The name is from Versus.
FD3DIndexBuffer::~FD3DIndexBuffer()
{
    Flush();
}

// FD3DDynamicIndexBuffer::FD3DDynamicIndexBuffer: makes the buffer. The name is invented.
FD3DDynamicIndexBuffer::FD3DDynamicIndexBuffer(UD3DRenderDevice *InRenDev) : FD3DIndexBuffer(InRenDev, 0)
{
    Size = DYNAMIC_IndexBytes;
    Offset = 0;
    RenDev->CreateIndexBuffer(DYNAMIC_IndexBytes, D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY, D3DPOOL_DEFAULT,
                               &IndexBuffer);
}

// FD3DDynamicIndexBuffer::~FD3DDynamicIndexBuffer: the base class gives the buffer back. The name is invented.
FD3DDynamicIndexBuffer::~FD3DDynamicIndexBuffer()
{
}
