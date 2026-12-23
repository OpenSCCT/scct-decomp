// Work item 0262: Versus RVA 0x62370.
// FD3DRenderInterface::SetDynamicIndexBuffer: makes the render device's dynamic buffer of
// 16-bit indices on first use, adds the indices to it and binds it. Built with /GL /LTCG
// (the callees take `this` in EAX or on the stack). Field offsets come from the
// retail code.

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../lib/directx/d3d8_device.h"

typedef unsigned __int64 QWORD;

#pragma pack(push, 4)

inline void *operator new(unsigned int Size) { return GMalloc->Malloc(Size, L"new"); }
inline void operator delete(void *Ptr) { GMalloc->Free(Ptr); }

class FIndexBuffer {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual INT GetSize();
    virtual void GetStreamData(void *Dest);
};

void appMemcpy(void *Dest, const void *Src, INT Count);
struct FScratch { BYTE *Data; INT ArrayNum; INT ArrayMax; void Empty(INT Slack); };
class UD3DRenderDevice;
class FD3DResource;

class FD3DResource {
public:
    UD3DRenderDevice *RenDev;   // +0x04
    QWORD CacheId;              // +0x08
    INT CachedRevision;         // +0x10
    INT HashIndex;              // +0x14
    FD3DResource *NextResource; // +0x18
    FD3DResource *HashNext;     // +0x1c
    INT LastFrameUsed;          // +0x20

    FD3DResource(UD3DRenderDevice *InRenDev, QWORD InCacheId);
    virtual ~FD3DResource();
};

class FD3DDynamicIndexBuffer : public FD3DResource {
public:
    IDirect3DIndexBuffer8 *Direct3DIndexBuffer8; // +0x24
    INT BufferSize;             // +0x28
    INT Tail;                   // +0x2c
    INT IndexSize;                   // +0x30

    FD3DDynamicIndexBuffer(UD3DRenderDevice *InRenDev, INT InIndexSize);
    void Reallocate(INT NewBufferSize);
    INT AddIndices(FIndexBuffer *IndexBuffer);
};

struct FD3DDeferredState {
    char unk_0[0x554];
    IDirect3DIndexBuffer8 *IndexBuffer;           // +0x554
    INT IndexBufferBase;                          // +0x558
    void SetIndexBuffer(IDirect3DIndexBuffer8 *InIndexBuffer, INT BaseVertexIndex);
};

class UD3DRenderDevice {
public:
    char unk_0[0xb0];
    FD3DResource *ResourceList;                   // +0xb0
    FD3DResource *ResourceHash[4096];             // +0xb4
    char unk_40b4[0x40c0 - 0x40b4];
    FD3DDynamicIndexBuffer *DynamicIndexBuffer16; // +0x40c0
    char unk_40c4[0x40d8 - 0x40c4];
    INT UseHardwareTL;                            // +0x40d8 (neutral)
    char unk_40dc[0x410c - 0x40dc];
    INT UseScratch;                               // +0x410c (neutral)
    char unk_4110[0x46a4 - 0x4110];
    IDirect3DDevice8 *Direct3DDevice8;            // +0x46a4
    char unk_46a8[0x2fb4c - 0x46a8];
    FScratch Scratch;                             // +0x2fb4c (neutral)
    FD3DDeferredState DeferredState;              // +0x2fb58
};

// Neutral: state block reached from the render interface at +0x2af10.
struct FUnnamedState_62370 {
    char unk_0[0x180];
    FD3DDynamicIndexBuffer *IndexBuffer; // +0x180
    INT BaseVertexIndex;                    // +0x184
};

class FD3DRenderInterface {
public:
    char unk_4[0x104];
    UD3DRenderDevice *RenDev;          // +0x108
    char unk_10c[0x2af10 - 0x10c];
    FUnnamedState_62370 *State;        // +0x2af10

    virtual INT SetDynamicIndexBuffer(FIndexBuffer *IndexBuffer, INT BaseVertexIndex);
};

INT FD3DRenderInterface::SetDynamicIndexBuffer(FIndexBuffer *IndexBuffer, INT BaseVertexIndex)
{
    // FAKEMATCH: the original is a discarded block of unknown content. Retail's unwind map has an
    // unused state 0 ahead of the new-expression, whose cleanup runs as state 1. This dead branch is
    // invented to have one state.
    if (0)
        RenDev->DynamicIndexBuffer16 = new FD3DDynamicIndexBuffer(RenDev, 1);
    if (!RenDev->DynamicIndexBuffer16)
        RenDev->DynamicIndexBuffer16 = new FD3DDynamicIndexBuffer(RenDev, 2);
    FD3DDynamicIndexBuffer *DynamicBuffer = RenDev->DynamicIndexBuffer16;
    INT FirstIndex = DynamicBuffer->AddIndices(IndexBuffer);
    State->IndexBuffer = DynamicBuffer;
    State->BaseVertexIndex = BaseVertexIndex;
    RenDev->DeferredState.SetIndexBuffer(DynamicBuffer->Direct3DIndexBuffer8, BaseVertexIndex);
    return FirstIndex;
}

void FD3DDeferredState::SetIndexBuffer(IDirect3DIndexBuffer8 *InIndexBuffer, INT BaseVertexIndex)
{
    IndexBuffer = InIndexBuffer;
    IndexBufferBase = BaseVertexIndex;
}

inline INT GetResourceHashIndex(QWORD CacheId)
{
    DWORD Lo = (DWORD)CacheId;
    return (((Lo >> 4) & 0xff0) + ((Lo >> 16) & 0xf)) ^ (Lo & 0xfff);
}

// Callees defined so the linker sees every caller and picks the retail
// conventions; their bodies are not part of this unit's match.
FD3DResource::FD3DResource(UD3DRenderDevice *InRenDev, QWORD InCacheId)
{
    RenDev = InRenDev;
    CacheId = InCacheId;
    CachedRevision = 0;
    NextResource = RenDev->ResourceList;
    RenDev->ResourceList = this;
    HashIndex = GetResourceHashIndex(CacheId);
    HashNext = RenDev->ResourceHash[HashIndex];
    RenDev->ResourceHash[HashIndex] = this;
    LastFrameUsed = 0;
}

void FD3DDynamicIndexBuffer::Reallocate(INT NewBufferSize)
{
    if (Direct3DIndexBuffer8) {
        Direct3DIndexBuffer8->Release();
        Direct3DIndexBuffer8 = 0;
    }
    BufferSize = NewBufferSize;
    Tail = 0;
    DWORD Usage = RenDev->UseHardwareTL ? 0x208 : 0x218;
    RenDev->Direct3DDevice8->CreateIndexBuffer(BufferSize, Usage, IndexSize == 4 ? D3DFMT_INDEX32 : D3DFMT_INDEX16, D3DPOOL_DEFAULT, &Direct3DIndexBuffer8);
}

FD3DDynamicIndexBuffer::FD3DDynamicIndexBuffer(UD3DRenderDevice *InRenDev, INT InIndexSize)
    : FD3DResource(InRenDev, 0)
{
    Direct3DIndexBuffer8 = 0;
    IndexSize = InIndexSize;
    Reallocate(0x4000);
}

INT FD3DDynamicIndexBuffer::AddIndices(FIndexBuffer *IndexBuffer)
{
    INT Size = IndexBuffer->GetSize();
    if (Size > BufferSize)
        Reallocate(Size);
    if (Tail + Size > BufferSize)
        Tail = 0;
    INT Start = Tail;
    BYTE *Data = 0;
    Direct3DIndexBuffer8->Lock(Start, Size, &Data, Start ? 0x1000 : 0x2000);
    if (RenDev->UseScratch) {
        if (Size + 4 > RenDev->Scratch.ArrayMax) {
            RenDev->Scratch.Empty(Size < 0xffff ? 0xffff * 2 : Size * 2);
        }
        *(DWORD *)(RenDev->Scratch.Data + Size + 1) = 0x3221977;
        Data = RenDev->Scratch.Data;
    }
    IndexBuffer->GetStreamData(Data);
    if (RenDev->UseScratch)
        appMemcpy(Data, Data, Size);
    Direct3DIndexBuffer8->Unlock();
    Tail = Start + Size;
    return Start / 2;
}

#pragma pack(pop)

// Scaffolding for the link, not part of the unit.
void Escape(void *);
INT Driver_62370(FD3DRenderInterface *RI, FIndexBuffer *I, INT BaseVertexIndex)
{
    Escape(&GMalloc);
    return RI->FD3DRenderInterface::SetDynamicIndexBuffer(I, BaseVertexIndex);
}
