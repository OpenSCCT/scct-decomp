// setups_link.cpp -- the small functions that every material setup calls, linked in as
// context
//
// Never a unit of its own. The bodies follow the recorded units that the comments name, so that the
// linker sees what each call reads and writes.

#include "setups.h"

// Sets one of the device's matrices (0x6ccd0, versus-vd-6ccd0). The noinline stands for the callers
// that this link does not have.
void FD3DDeferredState::SetMatrix(INT Index, const FMatrix *Matrix)
{
    appMemcpy(&Matrices[Index], Matrix, sizeof(FMatrix));
    DirtyMatrices |= 1 << Index;
}

// Adds the channels and keeps each in range (0x7ac20, versus-vd-7ac20).
FColor FColor::operator+(FColor C) const
{
    return FColor(
        (BYTE)Clamp((INT)R + (INT)C.R, 0, 255),
        (BYTE)Clamp((INT)G + (INT)C.G, 0, 255),
        (BYTE)Clamp((INT)B + (INT)C.B, 0, 255),
        (BYTE)Clamp((INT)A + (INT)C.A, 0, 255));
}

// The vertex stream cache of the device, as d3d/shader_declaration.cpp has it.

__declspec(noinline) FD3DResource::FD3DResource(UD3DRenderDevice *InRenDev, QWORD InCacheId)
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
__declspec(noinline) FD3DVertexStream::FD3DVertexStream(UD3DRenderDevice *InRenDev, QWORD InCacheId)
    : FD3DResource(InRenDev, InCacheId)
{
    Direct3DVertexBuffer8 = 0;
}
// Fills the buffer from a stream (0x69f00).
__declspec(noinline) void FD3DVertexStream::Cache(FVertexStream *SourceStream)
{
    INT StreamSize = SourceStream->GetSize();
    DWORD Usage = 8, LockFlags = 0;
    if (SourceStream->HintDynamic()) {
        Usage = 0x208;
        LockFlags = 0x2000;
    }
    if (SourceStream->UseNPatches() && RenDev->UseNPatches)
        Usage |= 0x100;
    if (!RenDev->UseHardwareTL)
        Usage |= 0x10;
    if (!Direct3DVertexBuffer8 || CachedSize != StreamSize) {
        if (Direct3DVertexBuffer8)
            Direct3DVertexBuffer8->Release();
        D3DPOOL Pool = D3DPOOL_DEFAULT;
        for (INT Retry = 0; Retry < 3; Retry++) {
            if (Retry == 2)
                Pool = D3DPOOL_SYSTEMMEM;
            if (RenDev->Direct3DDevice8->CreateVertexBuffer(StreamSize, Usage, 0, Pool, &Direct3DVertexBuffer8) >= 0)
                break;
            RenDev->Direct3DDevice8->ResourceManagerDiscardBytes(0);
        }
    }
    BYTE *Data;
    Direct3DVertexBuffer8->Lock(0, StreamSize, &Data, LockFlags);
    SourceStream->GetStreamData(Data);
    Direct3DVertexBuffer8->Unlock();
    CachedRevision = SourceStream->GetRevision();
    CachedSize = StreamSize;
}
__declspec(noinline) FD3DDynamicVertexStream::FD3DDynamicVertexStream(UD3DRenderDevice *InRenDev)
    : FD3DVertexStream(InRenDev)
{
    Reallocate(0x20000);
}

inline INT Max(INT A, INT B) { return (A >= B) ? A : B; }
inline INT Abs(INT A) { return (A >= 0) ? A : -A; }
// 0x6a0c0
void FD3DDynamicVertexStream::Reallocate(INT NewBufferSize)
{
    if (Direct3DVertexBuffer8) {
        RenDev->DeferredState.UnSetVertexBuffer(Direct3DVertexBuffer8);
        Direct3DVertexBuffer8->Release();
        Direct3DVertexBuffer8 = 0;
    }
    CachedSize = NewBufferSize;
    Tail = 0;
    DWORD Usage = 0x208;
    if (!RenDev->UseHardwareTL)
        Usage = 0x218;
    D3DPOOL Pool = D3DPOOL_DEFAULT;
    for (INT Attempt = 0; Attempt < 3; Attempt++) {
        if (Attempt == 2)
            Pool = D3DPOOL_SYSTEMMEM;
        if (RenDev->Direct3DDevice8->CreateVertexBuffer(CachedSize, Usage, 0, Pool, &Direct3DVertexBuffer8) >= 0)
            break;
        RenDev->Direct3DDevice8->ResourceManagerDiscardBytes(0);
    }
}
// 0x6a160
INT FD3DDynamicVertexStream::AddVertices(FVertexStream *Stream)
{
    INT Size = Abs(Stream->GetSize());
    DWORD Stride = Stream->GetStride();
    DWORD LockFlags = 0x1000;
    if (Size > CachedSize) {
        Reallocate(Size);
        LockFlags = 0x2000;
    }
    if (Stream->GetSize() < 0 || (INT)(Tail + Stride + Size) > CachedSize
        || (Tail + Stride + Size) / Stride > RenDev->MaxVertexIndex) {
        Tail = 0;
        LockFlags = 0x2000;
    }
    INT Start = ((INT)(Tail + Stride - 1) / (INT)Stride) * Stride;
    BYTE *LockedData = 0;
    Direct3DVertexBuffer8->Lock(Start, Size, &LockedData, LockFlags);
    BYTE *Dest = LockedData;
    if (RenDev->unk_410c) {
        if (Size + 4 > RenDev->ScratchVertices.ArrayNum) {
            RenDev->ScratchVertices.Empty();
            RenDev->ScratchVertices.Add(Max(Size, 0xffff) * 2, 1);
        }
        *(DWORD *)((BYTE *)RenDev->ScratchVertices.Data + Size + 1) = 0x3221977;
        Dest = (BYTE *)RenDev->ScratchVertices.Data;
    }
    Stream->GetStreamData(Dest);
    if (RenDev->unk_410c)
        appMemcpy(LockedData, Dest, Size);
    Direct3DVertexBuffer8->Unlock();
    Tail = Start + Size;
    return Start / (INT)Stride;
}
// 0x6cd00
void FD3DDeferredState::UnSetVertexBuffer(IDirect3DVertexBuffer8 *VertexBuffer)
{
    for (INT i = 0; i < Min(RenDev->MaxStreams, 16); i++) {
        if (HardwareStreams[i].Buffer == VertexBuffer) {
            HardwareStreams[i].Buffer = 0;
            HardwareStreams[i].Stride = 0;
            RenDev->Direct3DDevice8->SetStreamSource(i, 0, 0);
        }
        if (Streams[i].Buffer == VertexBuffer) {
            Streams[i].Buffer = 0;
            Streams[i].Stride = 0;
        }
    }
}
// 0x602e0
UBOOL FShaderDeclaration::operator==(const FShaderDeclaration &Other) const
{
    if (NumStreams != Other.NumStreams) {
        return 0;
    }
    for (INT i = 0; i < NumStreams; i++) {
        if (Streams[i].NumComponents != Other.Streams[i].NumComponents) {
            return 0;
        }
        for (INT j = 0; j < Streams[i].NumComponents; j++) {
            if (Streams[i].Components[j].Type != Other.Streams[i].Components[j].Type ||
                Streams[i].Components[j].Function != Other.Streams[i].Components[j].Function) {
                return 0;
            }
        }
    }
    return 1;
}

// 0x6a700
FD3DFixedVertexShader::FD3DFixedVertexShader(UD3DRenderDevice *InRenDev,
    const FShaderDeclaration &InDeclaration)
    : FD3DVertexShader(InRenDev, InDeclaration)
{
    Type = 0;
    RenDev->Direct3DDevice8->CreateVertexShader(Tokens, 0, &Handle,
        InRenDev->UseHardwareTL ? 0 : 0x10);
}

// Finds or makes the vertex shader for a declaration (0x5b850).
extern const TCHAR FD3DVertexShaderTag[];
FD3DVertexShader *UD3DRenderDevice::GetVertexShader(DWORD Type,
    const FShaderDeclaration &Declaration)
{
    for (FD3DVertexShader *Shader = VertexShaders; Shader; Shader = Shader->NextShader) {
        if (Shader->Type == Type && Declaration == Shader->Declaration) {
            return Shader;
        }
    }
    if (Type == 0) {
        return new(FD3DVertexShaderTag) FD3DFixedVertexShader(this, Declaration);
    }
    return 0;
}

// 0x6ac30
__declspec(noinline) FShaderDeclaration::FShaderDeclaration() : NumStreams(0) {}
