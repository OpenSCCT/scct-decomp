// keyframes.h -- the animated state of what an area shows
//
// The names of the attributes are the ones a package file gives them.
#ifndef CAMPAIGN_MAGMA_KEYFRAMES_H
#define CAMPAIGN_MAGMA_KEYFRAMES_H

#include "block_pool.h"
#include "geometry.h"
#include "interpolation.h"
#include "visitor.h"

namespace magma {

// What a keyframe starts from.
extern Color defaultFillColor;
extern Color defaultStateColor;
extern Region defaultRegion;
extern Point defaultPosition;

// Vtable at VA 0x1113a694.
class Keyframe : public Object {
public:
    Keyframe() : stateColor(defaultStateColor) {}
    virtual void Accept(Visitor &visitor) { visitor.VisitKeyframe(*this); }
    virtual void Interpolate(const Blend &blend);
    virtual void CopyFrom(const Keyframe &other);
    virtual void Translate(const PositionKeyframe &offset) {}
    virtual void GetPosition(Point &out) const = 0;
    virtual void SetPosition(const Point &in) = 0;

    void SetStateColor(Color value) { stateColor = value; }

    Color stateColor;
};

// Vtable at VA 0x1113a6b0.
class PositionKeyframe : public Keyframe {
public:
    DECLARE_MAGMA_POOL(PositionKeyframe)

    PositionKeyframe() : position(defaultPosition) {}
    PositionKeyframe(const Point &inPosition) { position = inPosition; }
    virtual void Accept(Visitor &visitor) { visitor.VisitPositionKeyframe(*this); }
    virtual void Interpolate(const Blend &blend);
    virtual void CopyFrom(const Keyframe &other);
    virtual void Translate(const PositionKeyframe &offset);
    virtual void GetPosition(Point &out) const { out = position; }
    virtual void SetPosition(const Point &in) { position = in; }

    Point position;
};

// Vtable at VA 0x1113a6cc.
class RectKeyframe : public Keyframe {
public:
    DECLARE_MAGMA_POOL(RectKeyframe)

    RectKeyframe() : region(defaultRegion) {}
    virtual void Accept(Visitor &visitor) { visitor.VisitRectKeyframe(*this); }
    virtual void Interpolate(const Blend &blend);
    virtual void CopyFrom(const Keyframe &other);
    virtual void Translate(const PositionKeyframe &offset);
    virtual void GetPosition(Point &out) const
    {
        out.x = region.left;
        out.y = region.top;
    }
    virtual void SetPosition(const Point &in) { region.SetPosition(in); }

    Region region;
};

// The state of a text. Vtable at VA 0x1113b7f4.
class TextKeyframe : public RectKeyframe {
public:
    DECLARE_MAGMA_POOL(TextKeyframe)

    TextKeyframe();
    virtual void Accept(Visitor &visitor);
    virtual void Interpolate(const Blend &blend);
    virtual void CopyFrom(const Keyframe &other);

    unsigned short GetHeight() const { return height; }
    float GetOffsetY() const { return offsetY; }
    short GetScrollOffset() const { return scrollOffset; }
    short GetLeading() const { return leading; }
    short GetTracking() const { return tracking; }
    void SetLeading(short value) { leading = value; }
    void SetTracking(short value) { tracking = value; }
    void SetHeight(unsigned short value) { height = value; }
    void SetOffsetY(float value) { offsetY = value; }
    void SetScrollOffset(short value) { scrollOffset = value; }

    short leading;
    short tracking;
    short scrollOffset;
    unsigned short height;
    float offsetY;
};

struct AxisPair {
    float x, y;
};

// The state of an image. Vtable at VA 0x1113a950.
class ImageKeyframe : public RectKeyframe {
public:
    DECLARE_MAGMA_POOL(ImageKeyframe)

    ImageKeyframe();
    virtual void Accept(Visitor &visitor);
    virtual void Interpolate(const Blend &blend);
    virtual void CopyFrom(const Keyframe &other);

    void SetRotation(float value) { rotation = value; }
    void SetTilingX(float value) { tiling.x = value; }
    void SetTilingY(float value) { tiling.y = value; }
    void SetOffsetX(float value) { offset.x = value; }
    void SetOffsetY(float value) { offset.y = value; }

    float rotation;
    AxisPair tiling;
    AxisPair offset;
};

// The state of a drawn rectangle. Vtable at VA 0x1113b4c0.
class RectShapeKeyframe : public RectKeyframe {
public:
    DECLARE_MAGMA_POOL(RectShapeKeyframe)

    RectShapeKeyframe();
    virtual void Accept(Visitor &visitor);
    virtual void Interpolate(const Blend &blend);
    virtual void CopyFrom(const Keyframe &other);

    void SetRotation(float value) { rotation = value; }
    void SetOutlineWeight(unsigned char value) { outlineWeight = value; }
    void SetFillColor(Color value) { fillColor = value; }

    float rotation;
    unsigned char outlineWeight;
    Color fillColor;
};

} // namespace magma

#endif // CAMPAIGN_MAGMA_KEYFRAMES_H
