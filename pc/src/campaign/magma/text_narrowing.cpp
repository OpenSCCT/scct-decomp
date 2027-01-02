// text_narrowing.cpp -- wide texts in the alphabet of a byte
#include "text_helpers.h"

namespace magma {

// NarrowCharacter gives the character as a byte, or 0x7f when a byte cannot hold it. The name is
// invented.
char NarrowCharacter(wchar_t character)
{
    return character <= 0xff ? character : 0x7f;
}

// GetLength counts the characters of a text. The name is invented.
inline int GetLength(const wchar_t *text)
{
    const wchar_t *end = text;
    while (*end)
        ++end;
    return end - text;
}

// Narrow gives a wide string in the alphabet of a byte. The name is invented.
String Narrow(const WideString &text)
{
    unsigned int length = text.size();
    String narrow(length, 0);
    for (unsigned int i = 0; i < length; ++i)
        narrow[i] = NarrowCharacter(text[i]);
    return narrow;
}

// Narrow gives a wide text in the alphabet of a byte. The name is invented.
String Narrow(const wchar_t *text)
{
    unsigned int length = GetLength(text);
    String narrow(length, 0);
    for (unsigned int i = 0; i < length; ++i)
        narrow[i] = NarrowCharacter(text[i]);
    return narrow;
}

} // namespace magma
