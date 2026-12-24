// text_keyframe.cpp -- the animated state of a text
#include "keyframes.h"

namespace magma {

// TextKeyframe::Accept
void TextKeyframe::Accept(Visitor &visitor)
{
    visitor.VisitTextKeyframe(*this);
}

// TextKeyframe::CopyFrom
void TextKeyframe::CopyFrom(const Keyframe &other)
{
    const TextKeyframe &source = static_cast<const TextKeyframe &>(other);
    RectKeyframe::CopyFrom(other);
    height = source.height;
    offsetY = source.offsetY;
    scrollOffset = source.scrollOffset;
    leading = source.leading;
    tracking = source.tracking;
}

// TextKeyframe::TextKeyframe
TextKeyframe::TextKeyframe()
    : leading(10), tracking(0), scrollOffset(0), height(10), offsetY(0.0f)
{
}

// TextKeyframe::Interpolate
void TextKeyframe::Interpolate(const Blend &blend)
{
    RectKeyframe::Interpolate(blend);
    const TextKeyframe &from = static_cast<const TextKeyframe &>(*blend.from);
    const TextKeyframe &to = static_cast<const TextKeyframe &>(*blend.to);
    height = MixValue(from.GetHeight(), to.GetHeight(), blend);
    offsetY = MixValue(from.GetOffsetY(), to.GetOffsetY(), blend);
    scrollOffset = MixValue(from.GetScrollOffset(), to.GetScrollOffset(), blend);
    leading = MixValue(from.GetLeading(), to.GetLeading(), blend);
    tracking = MixValue(from.GetTracking(), to.GetTracking(), blend);
}

} // namespace magma
