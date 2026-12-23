// wide_text.cpp -- wide-character helpers of the Magma library

#include "heap.h"

#include <string.h>
#include "contents.h"

// GetLineLength: the number of characters in one line of a text. Every control character ends a
// line. The name is invented.
int GetLineLength(const wchar_t *Text, int Line)
{
    const wchar_t *Character = Text;
    int Length = 0;
    for (int i = 0; i <= Line; ++i) {
        while (*Character >= ' ') {
            if (i == Line)
                ++Length;
            ++Character;
        }
    }
    return Length;
}

// MgmWiden: a wide copy of a text.
MagmaWideString MgmWiden(const char *Text)
{
    unsigned int Length = strlen(Text);
    MagmaWideString Result(Length, 0);
    for (unsigned int i = 0; i < Length; ++i)
        Result[i] = Text[i];
    return Result;
}
