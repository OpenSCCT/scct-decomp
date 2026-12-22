// versus_mgm_list_draw_parts.cpp -- draws the parts of the Magma list

#include "versus_mgm_heap.h"
#include "versus_mgm_list.h"

// The four color components of a draw call.
class FMagmaColor {
public:
    FMagmaColor() {}
    FMagmaColor(DWORD Color);

    FMagmaColor &operator*=(const FMagmaColor &Other)
    {
        B *= Other.B;
        G *= Other.G;
        R *= Other.R;
        A *= Other.A;
        return *this;
    }

    FLOAT B, G, R, A;
};

// FMagmaColor::FMagmaColor: splits a packed color, lowest byte blue. The program keeps the copy
// at 0x154290.
inline FMagmaColor::FMagmaColor(DWORD Color)
{
    const FLOAT Scale = 1.0f / 255.0f;
    B = (FLOAT)(Color & 0xff) * Scale;
    G = (FLOAT)((Color >> 8) & 0xff) * Scale;
    R = (FLOAT)((Color >> 16) & 0xff) * Scale;
    A = (FLOAT)(Color >> 24) * Scale;
}

// The drawing state: stacks of positions, depth levels and colors.
class MgmRenderState {
public:
    void PushPosition(const MgmPositionKeyframe &Position);
    void PopPosition();
    void PushLevel();
    void PopLevel();
    void PushColor()
    {
        ++ColorCount;
        Colors[ColorCount] = Colors[ColorCount - 1];
    }
    void MultiplyColor(const FMagmaColor &Color) { Colors[ColorCount] *= Color; }
    void PopColor() { --ColorCount; }

    BYTE unk_00[0xb0];
    BYTE ColorCount;
    FMagmaColor Colors[10];
};

extern MgmRenderState *GMgmRenderState;

// GetStateColor: the color a keyframe gives its element.
inline DWORD GetStateColor(const MgmKeyframe &Keyframe)
{
    return Keyframe.StateColor;
}

// The list with its drawing slot.
class MgmDrawnList : public MgmList {
public:
    virtual void Draw();

    const MgmKeyframe &GetKeyframe() const { return *Keyframe; }
};

// MgmDrawnList::Draw
void MgmDrawnList::Draw()
{
    DrawnLine = 0;
    if (bUnk_20) {
        RefreshUp();
        RefreshDown();
        bUnk_20 = 0;
    }
    Layout();
    GMgmRenderState->PushColor();
    GMgmRenderState->MultiplyColor(FMagmaColor(GetStateColor(GetKeyframe())));
    MgmPositionKeyframe Position;
    if (Up.Area) {
        Up.Area->SetTime(UpTime, 0);
        Position.Position.X = UpBounds.Left;
        Position.Position.Y = UpBounds.Top;
        GMgmRenderState->PushPosition(Position);
        GMgmRenderState->PushLevel();
        Up.Area->Render();
        GMgmRenderState->PopLevel();
        GMgmRenderState->PopPosition();
    }
    if (Item.Area) {
        MgmImageRegion Bounds;
        Item.Area->GetBounds(Bounds);
        INT Height = Bounds.GetHeight();
        Position.Position.X = ItemBounds.Left;
        Position.Position.Y = ItemBounds.Top;
        for (INT i = 0; i < Shown.Count; i++) {
            DrawLine(Shown.First + i, Position);
            Position.Position.Y += Height;
        }
    }
    if (Down.Area) {
        Down.Area->SetTime(DownTime, 0);
        Position.Position.X = DownBounds.Left;
        Position.Position.Y = DownBounds.Top;
        GMgmRenderState->PushPosition(Position);
        GMgmRenderState->PushLevel();
        Down.Area->Render();
        GMgmRenderState->PopLevel();
        GMgmRenderState->PopPosition();
    }
    GMgmRenderState->PopColor();
}
