// window_anchors.cpp -- FWindowAnchors: windows that keep their distance from the edges of their parents
//
// The executable holds none of these names.
#include "window.h"
#include "window_resources.h"
#include "../core/config_maps.h"
#include "../core/memory_allocator.h"

// The edges that a window is held by. The first four count from the edges of its parent, the last two from its own
// upper left corner.
enum {
    ANCHOR_Top    = 0x01,
    ANCHOR_Left   = 0x02,
    ANCHOR_Bottom = 0x04,
    ANCHOR_Right  = 0x08,
    ANCHOR_Width  = 0x10,
    ANCHOR_Height = 0x20
};

// Where one window stands in its parent
struct FWindowAnchor {
    HWND  Parent;
    HWND  Window;
    DWORD CornerEdges;              // the edges for the upper left corner
    INT   X;
    INT   Y;
    DWORD SizeEdges;                // the edges for the lower right corner
    INT   Width;
    INT   Height;
};

// A change of several windows at once. Apply opens one and never uses it.
class FDeferredWindows {
public:
    FDeferredWindows() : Handle(BeginDeferWindowPos(1)) {}
    ~FDeferredWindows() { EndDeferWindowPos(Handle); }

    HDWP Handle;
};

// The anchors, by the number of the window
typedef TMap<INT, FWindowAnchor> FWindowAnchorMap;

inline INT GetTypeHash(INT Value) { return Value; }

// FWindowAnchors::Apply: moves every window to its place
void FWindowAnchors::Apply()
{
    if (!unk_0)
        return;

    FDeferredWindows *Deferred = new FDeferredWindows;
    HWND Parent = 0;
    for (TMapIterator<INT, FWindowAnchor> It(*(FWindowAnchorMap *)unk_0); It; ++It) {
        FWindowAnchor &Anchor = It.Value();
        if (Parent != Anchor.Parent) {
            if (Parent) {
                delete Deferred;
                Deferred = new FDeferredWindows;
            }
            Parent = Anchor.Parent;
        }

        RECT Client;
        ::GetClientRect(Anchor.Parent, &Client);
        RECT Rect;
        ::GetWindowRect(Anchor.Window, &Rect);
        ::ScreenToClient(Anchor.Parent, (POINT *)&Rect.left);
        ::ScreenToClient(Anchor.Parent, (POINT *)&Rect.right);

        if (Anchor.CornerEdges & ANCHOR_Left)
            Rect.left = Client.left + Anchor.X;
        else if (Anchor.CornerEdges & ANCHOR_Right)
            Rect.left = Client.right + Anchor.X;
        if (Anchor.CornerEdges & ANCHOR_Top)
            Rect.top = Client.top + Anchor.Y;
        else if (Anchor.CornerEdges & ANCHOR_Bottom)
            Rect.top = Client.bottom + Anchor.Y;

        if (Anchor.SizeEdges & ANCHOR_Width)
            Rect.right = Rect.left + Anchor.Width;
        else if (Anchor.SizeEdges & ANCHOR_Left)
            Rect.right = Client.left + Anchor.Width;
        else if (Anchor.SizeEdges & ANCHOR_Right)
            Rect.right = Client.right + Anchor.Width;
        if (Anchor.SizeEdges & ANCHOR_Height)
            Rect.bottom = Rect.top + Anchor.Height;
        else if (Anchor.SizeEdges & ANCHOR_Top)
            Rect.bottom = Client.top + Anchor.Height;
        else if (Anchor.SizeEdges & ANCHOR_Bottom)
            Rect.bottom = Client.bottom + Anchor.Height;

        ::MoveWindow(Anchor.Window, Rect.left, Rect.top, Rect.right - Rect.left, Rect.bottom - Rect.top, 1);
    }
    delete Deferred;
}
