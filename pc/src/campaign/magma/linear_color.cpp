// linear_color.cpp -- from a color of four floats to a packed one
#include "render_state.h"

// The nearest byte to a part of a color. The part is read again at each place, so the original had
// a macro. Its name is invented.
#define PART_TO_BYTE(part) \
    ((part) >= 1.0f ? 255 : (part) <= 0.0f ? 0 : (unsigned char)((part) * 255.0f + 0.5f))

namespace magma {

// LinearColor::ToColor gives the nearest packed color. The name is invented.
Color LinearColor::ToColor() const
{
    return Color(PART_TO_BYTE(blue), PART_TO_BYTE(green), PART_TO_BYTE(red), PART_TO_BYTE(alpha));
}

} // namespace magma
