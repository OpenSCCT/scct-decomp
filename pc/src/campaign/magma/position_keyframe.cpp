// position_keyframe.cpp -- the keyframe of what only moves
#include "keyframes.h"

namespace magma {

// PositionKeyframe::CopyFrom
void PositionKeyframe::CopyFrom(const Keyframe &other)
{
    Keyframe::CopyFrom(other);
    position = static_cast<const PositionKeyframe &>(other).position;
}

// PositionKeyframe::Translate
void PositionKeyframe::Translate(const PositionKeyframe &offset)
{
    position.x += offset.position.x;
    position.y += offset.position.y;
}

// PositionKeyframe::Interpolate
void PositionKeyframe::Interpolate(const Blend &blend)
{
    Keyframe::Interpolate(blend);
    const PositionKeyframe &from = static_cast<const PositionKeyframe &>(*blend.from);
    const PositionKeyframe &to = static_cast<const PositionKeyframe &>(*blend.to);
    position.x = MixValue(from.position.x, to.position.x, blend);
    position.y = MixValue(from.position.y, to.position.y, blend);
}

} // namespace magma
