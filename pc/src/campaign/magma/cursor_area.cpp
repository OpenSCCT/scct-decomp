// cursor_area.cpp -- the drawing of a mouse cursor
#include "areas.h"
#include "keyframes.h"
#include "render_state.h"

namespace magma {

// VIEW: part of Cursor, to be joined with areas.h
class DrawnCursor : public Cursor {
public:
    virtual void Draw();
};

// Cursor::Draw moves the cursor so that its hot spot lies at the mouse.
void DrawnCursor::Draw()
{
    PositionKeyframe position;
    renderState->Combine(position, PositionKeyframe(hotSpot));
    renderState->PushPosition(position);
    Area::Draw();
    renderState->PopPosition();
}

} // namespace magma
