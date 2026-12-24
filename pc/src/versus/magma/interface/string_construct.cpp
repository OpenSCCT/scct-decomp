// string_construct.cpp -- a Magma string made from a range of characters
#include "../../build.h"
#include "interface_text.h"

// Scaffolding for the link, not part of the unit: takes ranges as the image loader does.
void Driver_UseParts(MagmaString &Text, int Middle, void (*Use)(const char *))
{
    MagmaString Left(Text.begin(), Text.begin() + Middle);
    MagmaString Right(Text.begin() + Middle, Text.end());
    Use(Left.c_str());
    Use(Right.c_str());
}
