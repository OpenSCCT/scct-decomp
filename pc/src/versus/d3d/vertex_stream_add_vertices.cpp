// Work item 0277: Versus RVA 0x6a0c0 and 0x6a160.
// FD3DDynamicVertexStream::Reallocate and ::AddVertices, after Unreal Engine 2's
// D3DDrv dynamic vertex stream (D3D8 CreateVertexBuffer is vtable slot 23,
// Lock 11, Unlock 12). Built with /GL /LTCG: Reallocate takes this in ESI,
// AddVertices takes this in EAX. Offsets come from the retail code.

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/containers.h"
#include "../core/array_empty_all.h"
#include "../lib/directx/d3d8_device.h"

#pragma pack(push, 4)

void appMemcpy(void *Dest, const void *Src, INT Count);

class FVertexStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual INT GetStride();
    virtual INT GetSize();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void GetStreamData(void *Dest);
};

class UD3DRenderDevice;

struct FD3DStreamState {
    IDirect3DVertexBuffer8 *StreamData;
    INT StreamStride;
};

// Deferred device state embedded in the render device at +0x2fb58.
struct FD3DDeferredState {
    UD3DRenderDevice *RenDev;            // +0x000
    char unk_4[0x4d4 - 4];
    FD3DStreamState StreamState[16];     // +0x4d4 (pending)
    char unk_554[0xdac - 0x554];
    FD3DStreamState HardwareStream[16];  // +0xdac (set on the device)
    void UnSetVertexBuffer(IDirect3DVertexBuffer8 *VertexBuffer);
};

class UD3DRenderDevice {
public:
    char unk_0[0x40d8];
    INT UseHardwareTL;                   // +0x40d8 (neutral)
    char unk_40dc[0x410c - 0x40dc];
    INT UseScratch;                      // +0x410c (neutral)
    char unk_4110[0x41f4 - 0x4110];
    DWORD MaxVertexIndex;                // +0x41f4 (neutral)
    INT MaxStreams;                      // +0x41f8 (neutral)
    char unk_41fc[0x46a4 - 0x41fc];
    IDirect3DDevice8 *Direct3DDevice8;   // +0x46a4
    char unk_46a8[0x2fb4c - 0x46a8];
    TArray<BYTE> Scratch;                      // +0x2fb4c (neutral)
    FD3DDeferredState DeferredState;     // +0x2fb58
};

class FD3DResource {
public:
    UD3DRenderDevice *RenDev;            // +0x04
    char unk_8[0x24 - 8];
    virtual ~FD3DResource();
};

class FD3DDynamicVertexStream : public FD3DResource {
public:
    IDirect3DVertexBuffer8 *Direct3DVertexBuffer8; // +0x24
    INT BufferSize;                      // +0x28
    INT Tail;                            // +0x2c

    void Reallocate(INT NewBufferSize);
    INT AddVertices(FVertexStream *Stream);
};

inline INT Min(INT A, INT B) { return (A <= B) ? A : B; }
inline INT Max(INT A, INT B) { return (A >= B) ? A : B; }
inline INT Abs(INT A) { return (A >= 0) ? A : -A; }

void FD3DDynamicVertexStream::Reallocate(INT NewBufferSize)
{
    if (Direct3DVertexBuffer8) {
        RenDev->DeferredState.UnSetVertexBuffer(Direct3DVertexBuffer8);
        Direct3DVertexBuffer8->Release();
        Direct3DVertexBuffer8 = 0;
    }
    BufferSize = NewBufferSize;
    Tail = 0;
    DWORD Usage = 0x208;
    if (!RenDev->UseHardwareTL)
        Usage = 0x218;
    D3DPOOL Pool = D3DPOOL_DEFAULT;
    for (INT Attempt = 0; Attempt < 3; Attempt++) {
        if (Attempt == 2)
            Pool = D3DPOOL_SYSTEMMEM;
        if (RenDev->Direct3DDevice8->CreateVertexBuffer(BufferSize, Usage, 0, Pool, &Direct3DVertexBuffer8) >= 0)
            break;
        RenDev->Direct3DDevice8->ResourceManagerDiscardBytes(0);
    }
}

INT FD3DDynamicVertexStream::AddVertices(FVertexStream *Stream)
{
    INT Size = Abs(Stream->GetSize());
    DWORD Stride = Stream->GetStride();
    DWORD LockFlags = 0x1000;
    if (Size > BufferSize) {
        Reallocate(Size);
        LockFlags = 0x2000;
    }
    if (Stream->GetSize() < 0 || (INT)(Tail + Stride + Size) > BufferSize
        || (Tail + Stride + Size) / Stride > RenDev->MaxVertexIndex) {
        Tail = 0;
        LockFlags = 0x2000;
    }
    INT Start = ((INT)(Tail + Stride - 1) / (INT)Stride) * Stride;
    BYTE *LockedData = 0;
    Direct3DVertexBuffer8->Lock(Start, Size, &LockedData, LockFlags);
    BYTE *Dest = LockedData;
    if (RenDev->UseScratch) {
        if (Size + 4 > RenDev->Scratch.Num()) {
            RenDev->Scratch.Empty();
            RenDev->Scratch.Add(Max(Size, 0xffff) * 2);
        }
        *(DWORD *)&RenDev->Scratch(Size + 1) = 0x3221977;
        Dest = (BYTE *)RenDev->Scratch.Data;
    }
    Stream->GetStreamData(Dest);
    if (RenDev->UseScratch)
        appMemcpy(LockedData, Dest, Size);
    Direct3DVertexBuffer8->Unlock();
    Tail = Start + Size;
    return Start / (INT)Stride;
}

// Callee defined so the linker sees its callers and picks the retail
// convention (this in EBX); its body is not part of this unit's match.
void FD3DDeferredState::UnSetVertexBuffer(IDirect3DVertexBuffer8 *VertexBuffer)
{
    for (INT i = 0; i < Min(RenDev->MaxStreams, 16); i++) {
        if (HardwareStream[i].StreamData == VertexBuffer) {
            HardwareStream[i].StreamData = 0;
            HardwareStream[i].StreamStride = 0;
            RenDev->Direct3DDevice8->SetStreamSource(i, 0, 0);
        }
        if (StreamState[i].StreamData == VertexBuffer) {
            StreamState[i].StreamData = 0;
            StreamState[i].StreamStride = 0;
        }
    }
}

#pragma pack(pop)

// Scaffolding for the link, not part of the unit.
void Escape(void *);
INT Driver_6a160(FD3DDynamicVertexStream *VS, FVertexStream *S)
{
    Escape(&GMalloc);
    return VS->AddVertices(S);
}
