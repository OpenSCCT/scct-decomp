// string_assignment.cpp -- the assignment of a plain text to hkString
//
// The compiled function calls getLength and copyMemory, so it does not stand with them in text_string.cpp.
#include "text_string.h"

hkString& hkString::operator=(const char* text)
{
    assign(text);
    return *this;
}
