// d3d_resources.h -- what the Direct3D device keeps of the engine's textures, vertices and indices
//
// The class names are those of the allocation tags and of Versus. The member names are from Versus or invented.
#ifndef CAMPAIGN_D3D_D3D_RESOURCES_H
#define CAMPAIGN_D3D_D3D_RESOURCES_H

#include "../render/render_textures.h"
#include "../render/vertex_streams.h"
#include "d3d_render_device.h"

class FD3DIndexBuffer;
class FD3DTexture;
class FD3DVertexStream;

// The place of a cache identifier in the hash table of the device.
DWORD GetResourceHash(QWORD CacheId);                               // 0x38c400

#pragma pack(push, 4)

// One resource of the device (table 0x11110c20).
class FD3DResource {
public:
    UD3DRenderDevice *RenDev;       // 0x4
    QWORD CacheId;                  // 0x8
    INT CachedRevision;             // 0x10
    DWORD HashIndex;                // 0x14
    FD3DResource *NextResource;     // 0x18, in the list of all resources
    FD3DResource *HashNext;         // 0x1c
    INT LastFrameUsed;              // 0x20

    FD3DResource(UD3DRenderDevice *InRenDev, QWORD InCacheId);      // 0x38c430
    virtual ~FD3DResource();                                        // 0x38c4b0
    // The resource is not a texture unless its class says otherwise. The name is from Versus.
    virtual FD3DTexture *GetTexture() { return 0; }                 // 1: 0x38c8d0
    // The resource is not a vertex buffer unless its class says otherwise. The name is from Versus.
    virtual FD3DVertexStream *GetVertexStream() { return 0; }       // 2: 0x38c8e0
    // The resource is not an index buffer unless its class says otherwise. The name is from Versus.
    virtual FD3DIndexBuffer *GetIndexBuffer() { return 0; }         // 3: 0x38c8f0
    // The bytes that the resource takes. The name is from Versus.
    virtual INT GetSize() { return 0; }                             // 4: 0x38c900
    // The next use of the resource makes it again. The name is from Versus.
    virtual void Flush() { CachedRevision--; }                      // 5: 0x38c910
};

// Table 0x11110c38.
class FD3DTexture : public FD3DResource {
public:
    IDirect3DSurface9 *RenderTarget;        // 0x24
    IDirect3DSurface9 *DepthBuffer;         // 0x28
    IDirect3DTexture9 *Texture;             // 0x2c
    IDirect3DCubeTexture9 *CubeTexture;     // 0x30
    IDirect3DVolumeTexture9 *VolumeTexture; // 0x34
    INT USize, VSize;                       // 0x38
    INT FirstMip;                           // 0x40
    INT NumMips;                            // 0x44, the depth of a volume texture
    D3DFORMAT Format;                       // 0x48

    FD3DTexture(UD3DRenderDevice *InRenDev, QWORD InCacheId);       // 0x38c540
    virtual ~FD3DTexture() { Flush(); }
    // The resource is a texture. The name is from Versus.
    virtual FD3DTexture *GetTexture() { return this; }              // 0x38c920
    virtual INT GetSize();                                          // 0x38ca70
    virtual void Flush();                                           // 0x38c9f0

    // The format of the device for a texture of the engine, by way of the format to convert to.
    void GetFormat(FBaseTexture *Source, ETextureFormat &SourceFormat, ETextureFormat &DestFormat,
                   D3DFORMAT &DeviceFormat);                        // 0x38c590
    INT Unk_38c650(FBaseTexture *Source, INT, INT);                 // 0x38c650: always 0
    void Cache(FBaseTexture *Source);                               // 0x38caf0
};

// Table 0x11110c50.
class FD3DVertexStream : public FD3DResource {
public:
    IDirect3DVertexBuffer9 *VertexBuffer;   // 0x24
    INT Size;                               // 0x28

    FD3DVertexStream(UD3DRenderDevice *InRenDev, QWORD InCacheId);  // 0x38c660
    virtual ~FD3DVertexStream();
    // The resource is a vertex buffer. The name is from Versus.
    virtual FD3DVertexStream *GetVertexStream() { return this; }    // 0x38c930
    // The bytes that the buffer takes. The name is from Versus.
    virtual INT GetSize() { return Size; }                          // 0x38c690
    virtual void Flush();                                           // 0x38d0d0

    void Cache(FVertexStream *Source);                              // 0x38d0f0
};

// Table 0x11110c68.
class FD3DIndexBuffer : public FD3DResource {
public:
    IDirect3DIndexBuffer9 *IndexBuffer;     // 0x24
    INT Size;                               // 0x28

    FD3DIndexBuffer(UD3DRenderDevice *InRenDev, QWORD InCacheId);   // 0x38c6a0
    virtual ~FD3DIndexBuffer();
    // The resource is an index buffer. The name is from Versus.
    virtual FD3DIndexBuffer *GetIndexBuffer() { return this; }      // 0x38c940
    // The bytes that the buffer takes. The name is from Versus.
    virtual INT GetSize() { return Size; }                          // 0x38c6d0
    virtual void Flush();                                           // 0x38d2f0

    void Cache(FIndexBuffer *Source);                               // 0x38d310
};

// A buffer that takes the vertices of many draw calls, one behind the other (table 0x11110c80).
class FD3DDynamicVertexStream : public FD3DVertexStream {
public:
    INT Offset;                             // 0x2c, where the next vertices go

    FD3DDynamicVertexStream(UD3DRenderDevice *InRenDev);            // 0x38d520
    virtual ~FD3DDynamicVertexStream();

    void Allocate(INT NewSize);                                     // 0x38d1c0
    INT AddVertices(FVertexStream *Source);                         // 0x38d210
};

// Table 0x11110c98.
class FD3DDynamicIndexBuffer : public FD3DIndexBuffer {
public:
    INT Offset;                             // 0x2c

    FD3DDynamicIndexBuffer(UD3DRenderDevice *InRenDev);             // 0x38d5e0
    virtual ~FD3DDynamicIndexBuffer();

    void Allocate(INT NewSize);                                     // 0x38d3f0
    INT AddIndices(FIndexBuffer *Source);                           // 0x38d440
};

#pragma pack(pop)

#endif // CAMPAIGN_D3D_D3D_RESOURCES_H
