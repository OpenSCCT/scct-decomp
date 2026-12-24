// image_keyframe.cpp -- the animated state of an image
#include "keyframes.h"

namespace magma {

// ImageKeyframe::Accept
void ImageKeyframe::Accept(Visitor &visitor)
{
    visitor.VisitImageKeyframe(*this);
}

// ImageKeyframe::CopyFrom
void ImageKeyframe::CopyFrom(const Keyframe &other)
{
    const ImageKeyframe &source = static_cast<const ImageKeyframe &>(other);
    RectKeyframe::CopyFrom(other);
    rotation = source.rotation;
    tiling.x = source.tiling.x;
    tiling.y = source.tiling.y;
    offset.x = source.offset.x;
    offset.y = source.offset.y;
}

// ImageKeyframe::ImageKeyframe starts without a rotation, tiled once.
ImageKeyframe::ImageKeyframe()
    : rotation(0.0f)
{
    tiling.x = 1.0f;
    tiling.y = 1.0f;
    offset.x = 0.0f;
    offset.y = 0.0f;
}

// ImageKeyframe::Interpolate
void ImageKeyframe::Interpolate(const Blend &blend)
{
    RectKeyframe::Interpolate(blend);
    const ImageKeyframe &from = static_cast<const ImageKeyframe &>(*blend.from);
    const ImageKeyframe &to = static_cast<const ImageKeyframe &>(*blend.to);
    rotation = MixValue(from.rotation, to.rotation, blend);
    tiling.x = MixValue(from.tiling.x, to.tiling.x, blend);
    tiling.y = MixValue(from.tiling.y, to.tiling.y, blend);
    offset.x = MixValue(from.offset.x, to.offset.x, blend);
    offset.y = MixValue(from.offset.y, to.offset.y, blend);
}

} // namespace magma
