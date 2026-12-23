// empty_text.h -- the text of a string, in objects that keep the empty text apart
#ifndef VERSUS_CORE_EMPTY_TEXT_H
#define VERSUS_CORE_EMPTY_TEXT_H

#include "containers.h"

// 0x10c10928: L"" in read-only data, while every other text of these objects can be written to.
// The name is invented.
extern const TCHAR GEmptyString[];

// FAKEMATCH: the original is *Text. Its FString::operator* gives out this constant and not a text of
// its own; how the class was declared for these objects is not known.
__forceinline const TCHAR *TextOf(const FString &Text)
{
    return Text.ArrayNum ? (const TCHAR *)Text.Data : GEmptyString;
}

#endif
