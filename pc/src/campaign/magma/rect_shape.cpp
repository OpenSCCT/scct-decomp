// rect_shape.cpp -- a content that is a drawn rectangle
#include "contents.h"

namespace magma {

// RectShape::RectShape
RectShape::RectShape()
    : Content(&key), hasFill(true), hasOutline(false)
{
}

// RectShape::Accept
void RectShape::Accept(Visitor &visitor)
{
    visitor.VisitRectShape(*this);
}

// RectShape::Draw
void RectShape::Draw()
{
}

// RectShape::GetType
int RectShape::GetType() const
{
    return CONTENT_RectShape;
}

} // namespace magma
