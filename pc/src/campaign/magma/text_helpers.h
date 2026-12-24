// text_helpers.h -- small functions on names, texts and paths
//
// The names are invented.
#ifndef CAMPAIGN_MAGMA_TEXT_HELPERS_H
#define CAMPAIGN_MAGMA_TEXT_HELPERS_H

#include "allocator.h"
#include <stdarg.h>

namespace magma {

// One character for another alphabet. What a byte cannot hold becomes 0x7f.
char NarrowCharacter(wchar_t character);
wchar_t WidenCharacter(char character);

int GetLength(const wchar_t *text);
// Compares the first characters in any case.
int CompareStart(const char *first, const char *second, size_t count);
int PrintArguments(char *out, size_t size, const char *format, va_list arguments);

// What Format last wrote. The next call writes over it.
enum { FormattedSize = 0x2000 };
extern char formatted[FormattedSize];
const char *Format(const char *format, ...);

// What follows a prefix in a text. Without the prefix nothing is written.
void CopyAfterPrefix(const char *prefix, const char *text, char *out);

String Narrow(const WideString &text);
String Narrow(const wchar_t *text);
WideString Widen(const String &text);
WideString Widen(const char *text);

// The two parts of a path.
void GetFileName(const char *path, char *fileName);
void GetDirectory(const char *path, char *directory);

} // namespace magma

#endif // CAMPAIGN_MAGMA_TEXT_HELPERS_H
