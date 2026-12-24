// keyframe.cpp -- the base of all keyframes
#include "keyframes.h"

namespace magma {

// Keyframe::CopyFrom takes over another keyframe's state.
void Keyframe::CopyFrom(const Keyframe &other)
{
    stateColor = other.stateColor;
}

// Keyframe::Interpolate mixes the state color.
void Keyframe::Interpolate(const Blend &blend)
{
    const Keyframe &from = *blend.from;
    const Keyframe &to = *blend.to;
    stateColor = MixColor(from.stateColor, to.stateColor, blend);
}

} // namespace magma
