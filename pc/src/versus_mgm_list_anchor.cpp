// versus_mgm_list_anchor.cpp -- where the Magma list points at its selected line

#include "versus_mgm_heap.h"
#include "unreal_types.h"

// Class and member names are invented.

struct MgmPoint {
    MgmPoint() : X(0), Y(0) {}
    MgmPoint(short InX, short InY) : X(InX), Y(InY) {}

    short X, Y;
};

struct MgmImageRegion {
    MgmImageRegion() : Left(0), Right(0), Top(0), Bottom(0) {}

    INT GetWidth() const { return Right - Left; }
    INT GetHeight() const { return Bottom - Top; }
    void MoveTo(INT X, INT Y);

    short Left, Right, Top, Bottom;
};

class MgmArea {
public:
    MgmImageRegion &GetBounds(MgmImageRegion &Bounds) const;
};

// A reference from a content to an area of a menu file.
class MgmAreaLink {
public:
    virtual ~MgmAreaLink();

    void *Timing;
    MgmArea *Area;
    void *File, *Names;
};

class MgmDrawable {
public:
    virtual ~MgmDrawable();
    virtual MgmPoint GetAnchor();

    void *Keyframe;
};

// The members this function reads. The whole class is in versus_mgm_list.h.
class MgmList : public MgmDrawable {
public:
    virtual MgmPoint GetAnchor();

    void Layout();

    BYTE unk_08[0xc];
    MgmAreaLink Item;
    BYTE unk_28[0x54 - 0x28];
    INT Selected;
    BYTE unk_58[0x90 - 0x58];
    MgmImageRegion ItemBounds;
    BYTE unk_98[0xa4 - 0x98];
    INT FirstShown;
};

// MgmList::GetAnchor
MgmPoint MgmList::GetAnchor()
{
    Layout();
    if (Item.Area && Selected != -1) {
        INT Row = Selected - FirstShown;
        MgmImageRegion Bounds;
        Item.Area->GetBounds(Bounds);
        Bounds.MoveTo(ItemBounds.Left, ItemBounds.Top);
        INT Offset = Bounds.GetHeight() * Row;
        Bounds.Bottom += Offset;
        Bounds.Top += Offset;
        return MgmPoint(Bounds.Left + Bounds.GetWidth() / 2,
            Bounds.Bottom - Bounds.GetHeight() / 4);
    }
    return MgmDrawable::GetAnchor();
}
