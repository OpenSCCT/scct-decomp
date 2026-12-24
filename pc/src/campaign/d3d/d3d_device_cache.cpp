// d3d_device_cache.cpp -- how the Direct3D device finds and refreshes its copies of buffers
#include "d3d_resources.h"

// UD3DRenderDevice::GetCachedResource: finds a resource by its identifier. The name is from Versus.
FD3DResource *UD3DRenderDevice::GetCachedResource(QWORD CacheId)
{
    FD3DResource *Resource = ResourceHash[GetResourceHash(CacheId)];
    while (Resource && Resource->CacheId != CacheId)
        Resource = Resource->HashNext;
    return Resource;
}

// UD3DRenderDevice::CacheVertexStream: finds or makes the copy of a stream and brings it up to date. The name
// is invented.
FD3DVertexStream *UD3DRenderDevice::CacheVertexStream(FVertexStream *Stream)
{
    QWORD CacheId = Stream->CacheId;
    FD3DVertexStream *Resource = (FD3DVertexStream *)GetCachedResource(CacheId);
    if (!Resource)
        Resource = new (L"FD3DVertexStream") FD3DVertexStream(this, CacheId);
    if (Resource->CachedRevision != Stream->GetRevision())
        Resource->Cache(Stream);
    Resource->LastFrameUsed = FrameCounter;
    Stream->unk_c = (INT)Resource;
    Stream->unk_10 = RenderInterface.ResourceRevision;
    return Resource;
}

// UD3DRenderDevice::CacheIndexBuffer: finds or makes the copy of a buffer and brings it up to date. The name
// is invented.
FD3DIndexBuffer *UD3DRenderDevice::CacheIndexBuffer(FIndexBuffer *Buffer)
{
    QWORD CacheId = Buffer->CacheId;
    FD3DIndexBuffer *Resource = (FD3DIndexBuffer *)GetCachedResource(CacheId);
    if (!Resource)
        Resource = new (L"FD3DIndexBuffer") FD3DIndexBuffer(this, CacheId);
    if (Resource->CachedRevision != Buffer->GetRevision())
        Resource->Cache(Buffer);
    Resource->LastFrameUsed = FrameCounter;
    Buffer->unk_c = (INT)Resource;
    Buffer->unk_10 = RenderInterface.ResourceRevision;
    return Resource;
}
