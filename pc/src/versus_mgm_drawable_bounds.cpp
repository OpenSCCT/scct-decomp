// versus_mgm_drawable_bounds.cpp -- the base of what Magma elements show

#include "versus_mgm_heap.h"
#include "unreal_types.h"

struct MgmPoint {
    MgmPoint() : X(0), Y(0) {}
    MgmPoint(short InX, short InY) : X(InX), Y(InY) {}

    short X, Y;
};

struct MgmImageRegion {
    MgmImageRegion() : Left(0), Right(0), Top(0), Bottom(0) {}

    short Left, Right, Top, Bottom;
};

class MgmInterface {
public:
    virtual ~MgmInterface() {}
};

class MgmKeyframe : public MgmInterface {
public:
    FLOAT Rotation;
    DWORD StateColor;
};

class MgmRectKeyframe : public MgmKeyframe {
public:
    MgmImageRegion Region;
};

extern "C" unsigned char __cdecl is_ui_type(int Type);

// The base of images, texts, sliders and lists: vtable at VA 0x10bf0e60. It owns its keyframe.
class MgmDrawable : public MgmInterface {
public:
    virtual ~MgmDrawable();
    virtual void Accept(void *Visitor);
    virtual void Draw() = 0;
    virtual INT GetType() const = 0;
    virtual MgmImageRegion &GetBounds(MgmImageRegion &Bounds);

    MgmPoint GetAnchor();

    MgmKeyframe *Keyframe;
};

// MgmDrawable::~MgmDrawable
MgmDrawable::~MgmDrawable()
{
    delete Keyframe;
}

// MgmDrawable::GetBounds
MgmImageRegion &MgmDrawable::GetBounds(MgmImageRegion &Bounds)
{
    if (is_ui_type(GetType())) {
        const MgmRectKeyframe *Rect = (const MgmRectKeyframe *)Keyframe;
        Bounds.Left = Rect->Region.Left;
        Bounds.Top = Rect->Region.Top;
        Bounds.Right = Rect->Region.Right;
        Bounds.Bottom = Rect->Region.Bottom;
    }
    return Bounds;
}

// MgmDrawable::GetAnchor
MgmPoint MgmDrawable::GetAnchor()
{
    MgmImageRegion Bounds;
    GetBounds(Bounds);
    return MgmPoint(Bounds.Left + (Bounds.Right - Bounds.Left) / 2,
        Bounds.Bottom - (Bounds.Bottom - Bounds.Top) / 4);
}
