// versus_mgm_drawable_bounds.cpp -- the base of what Magma elements show

#include "versus_mgm_heap.h"
#include "unreal_types.h"
#include "versus_mgm_contents.h"

// MgmContent::~MgmContent
MgmContent::~MgmContent()
{
    delete Keyframe;
}

// MgmContent::GetBounds
MgmImageRegion &MgmContent::GetBounds(MgmImageRegion &Bounds)
{
    if (HasRectKeyframe(GetType())) {
        const MgmRectKeyframe *Rect = (const MgmRectKeyframe *)Keyframe;
        Bounds.Left = Rect->Region.Left;
        Bounds.Top = Rect->Region.Top;
        Bounds.Right = Rect->Region.Right;
        Bounds.Bottom = Rect->Region.Bottom;
    }
    return Bounds;
}

// MgmContent::GetAnchor
MgmPoint MgmContent::GetAnchor()
{
    MgmImageRegion Bounds;
    GetBounds(Bounds);
    return MgmPoint(Bounds.Left + (Bounds.Right - Bounds.Left) / 2,
        Bounds.Bottom - (Bounds.Bottom - Bounds.Top) / 4);
}
