// versus_mgm_list_draw_parts.cpp -- draws the parts of the Magma list

#include "versus_mgm_heap.h"
#include "versus_mgm_contents.h"
#include "versus_mgm_draw_colors.h"

// MgmList::Draw
void MgmList::Draw()
{
    DrawnLine = 0;
    if (bUnk_20) {
        RefreshUp();
        RefreshDown();
        bUnk_20 = 0;
    }
    Layout();
    GMgmRenderState->PushColor();
    GMgmRenderState->MultiplyColor(FMagmaColor(GetStateColor(*GetKeyframe())));
    MgmPositionKeyframe Position;
    if (Up.Area) {
        Up.Area->SetTime(UpTime, false);
        Position.Position.X = UpBounds.Left;
        Position.Position.Y = UpBounds.Top;
        GMgmRenderState->PushPosition(Position);
        GMgmRenderState->PushDepth();
        Up.Area->Render();
        GMgmRenderState->PopDepth();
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
        Down.Area->SetTime(DownTime, false);
        Position.Position.X = DownBounds.Left;
        Position.Position.Y = DownBounds.Top;
        GMgmRenderState->PushPosition(Position);
        GMgmRenderState->PushDepth();
        Down.Area->Render();
        GMgmRenderState->PopDepth();
        GMgmRenderState->PopPosition();
    }
    GMgmRenderState->PopColor();
}
