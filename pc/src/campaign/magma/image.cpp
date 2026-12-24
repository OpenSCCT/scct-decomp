// image.cpp -- the image content of an area
#include "contents.h"

namespace magma {

// Image::Accept
void Image::Accept(Visitor &visitor)
{
    visitor.VisitImage(*this);
}

// Image::Image
Image::Image() : Content(&key), material(0), blending(0), addressingU(0), addressingV(0)
{
}

// Image::Draw is left to the host of the library.
void Image::Draw()
{
}

} // namespace magma
