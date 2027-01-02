// hit_testing.cpp -- how the editor finds out what the mouse points at: each object is drawn over marked pixels
#include "../core/app_memory.h"
#include "../engine/viewport.h"
#include "d3d_render_device.h"

// What the pixels below the mouse are set to before an object is drawn. The name is invented.
enum { HIT_MARK = 0xfe0d };

// The pixels around the mouse that count. They lie at 0x1a0 of a viewport. The names are invented.
struct FHitArea {
    INT X, Y;
    INT Width, Height;
};

static __forceinline const FHitArea &GetHitArea(const UViewport *Viewport)
{
    return *(const FHitArea *)Viewport->unk_1a0;
}

// VIEW: part of FD3DRenderInterface, to be joined with d3d/d3d_render_interface.h. The names are those of Versus.
class FD3DHitTester : public FD3DRenderInterface {
public:
    void PushHit(const BYTE *Hit, INT Size);

    // The pixels that the marks replaced, by column and row. The name is invented.
    __forceinline DWORD &GetSavedPixel(INT X, INT Y) { return ((DWORD(*)[8])unk_348)[X][Y]; }
};

// FD3DRenderInterface::VirtualSlot7: puts a record on the stack and marks the pixels below the mouse. The name is that
// of Versus.
void FD3DHitTester::PushHit(const BYTE *Hit, INT Size)
{
    UViewport *Viewport = RenDev->LockedViewport;
    IDirect3DSurface9 *Target;
    RenDev->Device->GetRenderTarget(0, &Target);
    D3DLOCKED_RECT Lock;
    if (Target->LockRect(&Lock, 0, 0))
        return;
    INT Index = HitStack.Add(Size);
    appMemcpy(&HitStack(Index), Hit, Size);

    const FHitArea &Area = GetHitArea(Viewport);
    switch (Viewport->ColorBytes) {
    case 4: {
        DWORD *Row = (DWORD *)((BYTE *)Lock.pBits + Area.Y * Lock.Pitch) + Area.X;
        for (INT Y = 0; Y < Area.Height; Y++, Row = (DWORD *)((BYTE *)Row + Lock.Pitch)) {
            for (INT X = 0; X < Area.Width; X++) {
                GetSavedPixel(X, Y) = Row[X];
                Row[X] = HIT_MARK;
            }
        }
        break;
    }
    case 3: {
        BYTE *Row = (BYTE *)Lock.pBits + Area.Y * Lock.Pitch + Area.X * 3;
        for (INT Y = 0; Y < Area.Height; Y++, Row += Lock.Pitch) {
            for (INT X = 0; X < Area.Width; X++) {
                GetSavedPixel(X, Y) = *(DWORD *)&Row[X * 3];
                *(DWORD *)&Row[X * 3] = HIT_MARK;
            }
        }
        break;
    }
    case 2: {
        _WORD *Row = (_WORD *)((BYTE *)Lock.pBits + Area.Y * Lock.Pitch) + Area.X;
        for (INT Y = 0; Y < Area.Height; Y++, Row = (_WORD *)((BYTE *)Row + Lock.Pitch)) {
            for (INT X = 0; X < Area.Width; X++) {
                GetSavedPixel(X, Y) = Row[X];
                Row[X] = (_WORD)HIT_MARK;
            }
        }
        break;
    }
    }
    Target->UnlockRect();
    Target->Release();
}
