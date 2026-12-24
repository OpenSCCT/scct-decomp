// rect_shape_keyframe.cpp -- the animated state of a drawn rectangle
#include "keyframes.h"

namespace magma {

// RectShapeKeyframe::Accept
void RectShapeKeyframe::Accept(Visitor &visitor)
{
    visitor.VisitRectShapeKeyframe(*this);
}

// RectShapeKeyframe::CopyFrom
void RectShapeKeyframe::CopyFrom(const Keyframe &other)
{
    const RectShapeKeyframe &source = static_cast<const RectShapeKeyframe &>(other);
    RectKeyframe::CopyFrom(other);
    rotation = source.rotation;
    outlineWeight = source.outlineWeight;
    fillColor = source.fillColor;
}

// MixColor gives the color between two colors, part by part.
Color MixColor(Color from, Color to, const Blend &blend)
{
    Color mixed;
    mixed.blue = MixValue(from.blue, to.blue, blend);
    mixed.green = MixValue(from.green, to.green, blend);
    mixed.red = MixValue(from.red, to.red, blend);
    mixed.alpha = MixValue(from.alpha, to.alpha, blend);
    return mixed;
}

// RectShapeKeyframe::RectShapeKeyframe
RectShapeKeyframe::RectShapeKeyframe()
    : rotation(0.0f), outlineWeight(1), fillColor(defaultFillColor)
{
}

// RectShapeKeyframe::Interpolate
void RectShapeKeyframe::Interpolate(const Blend &blend)
{
    RectKeyframe::Interpolate(blend);
    const RectShapeKeyframe &from = static_cast<const RectShapeKeyframe &>(*blend.from);
    const RectShapeKeyframe &to = static_cast<const RectShapeKeyframe &>(*blend.to);
    rotation = MixValue(from.rotation, to.rotation, blend);
    outlineWeight = MixValue(from.outlineWeight, to.outlineWeight, blend);
    fillColor = MixColor(from.fillColor, to.fillColor, blend);
}

} // namespace magma
