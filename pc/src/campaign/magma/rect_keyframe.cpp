// rect_keyframe.cpp -- the keyframe of what has a rectangle
#include "keyframes.h"

namespace magma {

// RectKeyframe::CopyFrom
void RectKeyframe::CopyFrom(const Keyframe &other)
{
    Keyframe::CopyFrom(other);
    region.Assign(static_cast<const RectKeyframe &>(other).region);
}

// RectKeyframe::Translate
void RectKeyframe::Translate(const PositionKeyframe &offset)
{
    region.Translate(offset.position.x, offset.position.y);
}

// RectKeyframe::Interpolate
void RectKeyframe::Interpolate(const Blend &blend)
{
    Keyframe::Interpolate(blend);
    const RectKeyframe &from = static_cast<const RectKeyframe &>(*blend.from);
    const RectKeyframe &to = static_cast<const RectKeyframe &>(*blend.to);
    region.left = MixValue(from.region.left, to.region.left, blend);
    region.right = MixValue(from.region.right, to.region.right, blend);
    region.top = MixValue(from.region.top, to.region.top, blend);
    region.bottom = MixValue(from.region.bottom, to.region.bottom, blend);
}

} // namespace magma
