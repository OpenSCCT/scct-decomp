// region.cpp -- members of a rectangle
#include "geometry.h"

namespace magma {

// Region::MoveTo keeps the size. The name is invented.
void Region::MoveTo(int x, int y)
{
    int width = GetWidth();
    int height = GetHeight();
    left = x;
    top = y;
    right = x + width;
    bottom = y + height;
}

// Region::Normalize exchanges the sides that are in the wrong order. The name is invented.
void Region::Normalize()
{
    if (right < left) {
        short other = right;
        right = left;
        left = other;
    }
    if (bottom < top) {
        short other = bottom;
        bottom = top;
        top = other;
    }
}

} // namespace magma
