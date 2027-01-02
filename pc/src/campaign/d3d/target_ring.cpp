// target_ring.cpp -- FD3DTargetRing, several copies of each render target that take turns
#include <vector>
#include "../core/memory_allocator.h"
#include "../lib/directx/d3d9_device.h"

// The allocator's form for arrays.
inline void *operator new[](unsigned int Size)
{
    return GMalloc->Malloc(Size, L"new");
}
inline void operator delete[](void *Object)
{
    GMalloc->Free(Object);
}

// VIEW: part of FD3DTargetRing with its list as it is, to be joined with d3d/d3d_render_device.h. All names are invented.
class FD3DTargetRing {
public:
    // A render target and its copies
    struct FEntry {
        IDirect3DTexture9 **Texture;
        IDirect3DSurface9 **Surface;
        IDirect3DTexture9 **Copies;

        FEntry(IDirect3DTexture9 **InTexture, IDirect3DSurface9 **InSurface) : Texture(InTexture), Surface(InSurface) {}
        bool operator==(IDirect3DTexture9 **Other) const { return Texture == Other; }
    };

    UINT Count;
    UINT Current;
    IDirect3DDevice9 *Device;
    std::vector<FEntry> Entries;

    FD3DTargetRing(UINT InCount, IDirect3DDevice9 *InDevice);
    ~FD3DTargetRing();
    void Add(IDirect3DTexture9 **Texture, IDirect3DSurface9 **Surface);
    void Forget(IDirect3DTexture9 **Texture);

    // Gives a target its first copy back and releases the others.
    __forceinline void Release(FEntry &Entry)
    {
        *Entry.Texture = Entry.Copies[0];
        if (Entry.Surface) {
            (*Entry.Surface)->Release();
            (*Entry.Texture)->GetSurfaceLevel(0, Entry.Surface);
        }
        for (UINT i = 1; i < Count; i++)
            Entry.Copies[i]->Release();
        delete[] Entry.Copies;
    }
};

// The destructor of the list and the function that frees its memory.
template std::vector<FD3DTargetRing::FEntry>::~vector();
template void std::vector<FD3DTargetRing::FEntry>::_Tidy();

// FD3DTargetRing::FD3DTargetRing: a ring without targets that makes InCount copies of each. The name is invented.
FD3DTargetRing::FD3DTargetRing(UINT InCount, IDirect3DDevice9 *InDevice) : Count(InCount), Current(0), Device(InDevice) {}

// FD3DTargetRing::~FD3DTargetRing: releases the copies of all render targets. The name is invented.
FD3DTargetRing::~FD3DTargetRing()
{
    for (UINT i = 0; i < Entries.size(); i++)
        Release(Entries[i]);
}

// FD3DTargetRing::Forget: releases the copies of one render target. The name is invented.
void FD3DTargetRing::Forget(IDirect3DTexture9 **Texture)
{
    std::vector<FEntry>::iterator Found = Entries.end();
    for (UINT i = 0; i < Entries.size(); i++) {
        if (Entries[i].Texture == Texture) {
            Found = Entries.begin() + i;
            break;
        }
    }
    if (Found != Entries.end()) {
        *Found->Texture = Found->Copies[0];
        if (Found->Surface) {
            (*Found->Surface)->Release();
            (*Found->Texture)->GetSurfaceLevel(0, Found->Surface);
        }
        for (UINT i = 1; i < Count; i++)
            Found->Copies[i]->Release();
        delete[] Found->Copies;
        Entries.erase(Found);
    }
}

// FD3DTargetRing::Add: makes the copies of a render target. The name is invented.
void FD3DTargetRing::Add(IDirect3DTexture9 **Texture, IDirect3DSurface9 **Surface)
{
    FEntry Entry(Texture, Surface);
    Entry.Copies = new IDirect3DTexture9 *[Count];
    Entry.Copies[0] = *Texture;
    IDirect3DSurface9 *First;
    (*Texture)->GetSurfaceLevel(0, &First);
    D3DSURFACE_DESC Desc;
    First->GetDesc(&Desc);
    First->Release();
    for (UINT i = 1; i < Count; i++)
        Device->CreateTexture(Desc.Width, Desc.Height, (*Texture)->GetLevelCount(), Desc.Usage, Desc.Format, Desc.Pool,
                              &Entry.Copies[i], 0);
    Entries.push_back(Entry);
}
