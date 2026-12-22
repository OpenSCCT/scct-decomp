// versus_mgm_offset_drawing.cpp -- draws parts of the Magma library at an offset

#include "versus_mgm_heap.h"
#include "versus_mgm_drawables.h"

// The mouse pointer images of a page.
class MgmPointer {
public:
    virtual ~MgmPointer();
    virtual void PointerSlot1();
    virtual void PointerSlot2();
    virtual void Draw();
};

// An area placed at a point; vtable at VA 0x10bf0cd0.
class MgmPlacedArea : public MgmArea {
public:
    virtual void Render();

    MgmPoint Origin;
};

// A page seen by its pointer drawing.
class MgmPointerPage : public MgmPage {
public:
    void DrawPointer(const MgmPoint &Position);
};

// MgmPlacedArea::Render
void MgmPlacedArea::Render()
{
    MgmPositionKeyframe Combined;
    MgmPositionKeyframe Offset(Origin);
    GMgmPositionStack->Combine(Combined, Offset);
    GMgmPositionStack->Push(Combined);
    MgmArea::Render();
    GMgmPositionStack->Pop();
}

// MgmPointerPage::DrawPointer
void MgmPointerPage::DrawPointer(const MgmPoint &Position)
{
    if (!unk_60.empty()) {
        MgmPositionKeyframe Offset(Position);
        MgmPositionKeyframe Combined;
        GMgmPositionStack->Combine(Combined, Offset);
        GMgmPositionStack->Push(Combined);
        ((MgmPointer *)unk_60.back())->Draw();
        GMgmPositionStack->Pop();
    }
}
