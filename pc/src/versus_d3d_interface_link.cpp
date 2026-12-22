// versus_d3d_interface_link.cpp -- the small functions that the Direct3D render interface calls,
// linked in as context
//
// Never a unit of its own. The bodies follow the recorded units that the comments name, so that the
// linker sees what each call reads and writes.
#include "versus_build.h"
#include "versus_d3d_interface.h"

enum {
    D3DUSAGE_WRITEONLY = 8,
    D3DUSAGE_SOFTWAREPROCESSING = 0x10
};

// The list of the device's cache that holds an id.
inline INT GetResourceHashIndex(QWORD CacheId)
{
    return ((DWORD)CacheId & 0xfff) ^
           ((((DWORD)CacheId >> 16) & 0xf) + (((DWORD)CacheId >> 4) & 0xff0));
}

// 0x68f40, versus-vd-68f40. The noinline stands for the callers that this link does not have.
__declspec(noinline) FD3DResource::FD3DResource(UD3DRenderDevice *InRenDev, QWORD InCacheId)
    : RenDev(InRenDev), CacheId(InCacheId)
{
    CachedRevision = 0;
    NextResource = RenDev->ResourceList;
    RenDev->ResourceList = this;
    HashIndex = GetResourceHashIndex(CacheId);
    HashNext = RenDev->ResourceHash[HashIndex];
    RenDev->ResourceHash[HashIndex] = this;
    LastFrameUsed = 0;
}

// 0x5b7d0, versus-d3d-get-cached-resource
FD3DResource *UD3DRenderDevice::GetCachedResource(QWORD CacheId)
{
    for (FD3DResource *Resource = ResourceHash[GetResourceHashIndex(CacheId)]; Resource;
         Resource = Resource->HashNext) {
        if (Resource->CacheId == CacheId) {
            return Resource;
        }
    }
    return 0;
}

template<class T> inline T Max(const T A, const T B)
{
    return A >= B ? A : B;
}

// 0x6a860, versus-vd-6a860
void FD3DIndexBuffer::Cache(FIndexBuffer *SourceIndexBuffer)
{
    INT NewIndexBufferSize = Max(2, SourceIndexBuffer->GetSize());

    if (!Direct3DIndexBuffer8 || IndexBufferSize != NewIndexBufferSize) {
        if (Direct3DIndexBuffer8) {
            Direct3DIndexBuffer8->Release();
        }
        DWORD Usage = D3DUSAGE_WRITEONLY;
        if (!RenDev->UseHardwareTL) {
            Usage |= D3DUSAGE_SOFTWAREPROCESSING;
        }
        RenDev->Direct3DDevice8->CreateIndexBuffer(NewIndexBufferSize, Usage,
            D3DFMT_INDEX16, D3DPOOL_MANAGED, &Direct3DIndexBuffer8);
    }

    if (CachedRevision != SourceIndexBuffer->GetRevision()) {
        BYTE *IndexBufferContents = 0;
        Direct3DIndexBuffer8->Lock(0, NewIndexBufferSize, &IndexBufferContents, 0);
        SourceIndexBuffer->GetContents(IndexBufferContents);
        Direct3DIndexBuffer8->Unlock();
    }

    CachedRevision = SourceIndexBuffer->GetRevision();
    IndexBufferSize = NewIndexBufferSize;
}

extern const FMatrix IdentityMatrix;

// 0x6ce90, versus-vd-6ce90
FD3DMaterialState::FD3DMaterialState()
{
    FD3DStageState *Stage = Stages;
    for (INT i = 8; i; i--, Stage++) {
        appMemcpy(&Stage->Matrix, &IdentityMatrix, sizeof(FMatrix));
        Stage->AddressU = 3;
        Stage->AddressV = 3;
        Stage->AddressW = 3;
        Stage->ColorOp = 2;
        Stage->AlphaOp = 2;
        Stage->UseMatrix = 0;
        Stage->TexCoordIndex = 0;
        Stage->TextureTransformFlags = 0;
        Stage->MipBias = -1000.0f;
        Stage->Texture = 0;
        Stage->ColorArg0 = 1;
        Stage->ColorArg1 = 1;
        Stage->ColorArg2 = 1;
        Stage->AlphaArg1 = 1;
        Stage->AlphaArg2 = 1;
    }
    ZTest = 1;
    ZWrite = 1;
    FillMode = 2;
    SrcBlend = 2;
    DestBlend = 1;
    AlphaBlending = 0;
    AlphaTest = 0;
    AlphaRef = 0;
    TwoSided = 0;
    TextureFactor = 0;
    StagesUsed = 0;
    OverrideFogColor = 0;
    PixelShader = 0;
    NumPixelShaderConstants = 0;
}
