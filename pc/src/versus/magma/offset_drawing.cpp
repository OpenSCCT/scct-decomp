// offset_drawing.cpp -- draws parts of the Magma library at an offset

#include "heap.h"
#include "draw_state.h"
#include "contents.h"

// MgmCursor::Render
void MgmCursor::Render()
{
    MgmPositionKeyframe Combined;
    MgmPositionKeyframe Offset(Origin);
    GMgmRenderState->Combine(Combined, Offset);
    GMgmRenderState->PushPosition(Combined);
    MgmArea::Render();
    GMgmRenderState->PopPosition();
}

// MgmPage::DrawCursor
void MgmPage::DrawCursor(const MgmPoint &Position)
{
    if (!Cursors.empty()) {
        MgmPositionKeyframe Offset(Position);
        MgmPositionKeyframe Combined;
        GMgmRenderState->Combine(Combined, Offset);
        GMgmRenderState->PushPosition(Combined);
        Cursors.back()->Render();
        GMgmRenderState->PopPosition();
    }
}
