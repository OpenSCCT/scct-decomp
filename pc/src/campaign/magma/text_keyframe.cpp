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
    scrollOffset = source.scrollOffset;
    tracking = source.tracking;
    size = source.size;
    leading = source.leading;
}

// TextKeyframe::TextKeyframe
TextKeyframe::TextKeyframe()
    : size(10), leading(0), tracking(0), height(10), scrollOffset(0.0f)
{
}

// TextKeyframe::Interpolate
void TextKeyframe::Interpolate(const Blend &blend)
{
    RectKeyframe::Interpolate(blend);
    const TextKeyframe &from = static_cast<const TextKeyframe &>(*blend.from);
    const TextKeyframe &to = static_cast<const TextKeyframe &>(*blend.to);
    height = MixValue(from.GetHeight(), to.GetHeight(), blend);
    scrollOffset = MixValue(from.GetScrollOffset(), to.GetScrollOffset(), blend);
    tracking = MixValue(from.GetTracking(), to.GetTracking(), blend);
    size = MixValue(from.GetSize(), to.GetSize(), blend);
    leading = MixValue(from.GetLeading(), to.GetLeading(), blend);
}

} // namespace magma
