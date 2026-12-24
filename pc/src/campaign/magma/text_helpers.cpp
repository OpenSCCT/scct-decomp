// text_helpers.cpp -- small functions on names, texts and paths
#include "text_helpers.h"
#include "text.h"
#include <stdio.h>
#include <string.h>

namespace magma {

// NarrowCharacter
char NarrowCharacter(wchar_t character)
{
    return character > 0xff ? 0x7f : character;
}

// WidenCharacter
wchar_t WidenCharacter(char character)
{
    return character;
}

// GetLineLength
int GetLineLength(const wchar_t *text, int line)
{
    const wchar_t *character = text;
    int length = 0;
    for (int current = 0; current <= line; ++current) {
        while (*character >= ' ') {
            if (current == line)
                ++length;
            ++character;
        }
    }
    return length;
}

// GetLength
int GetLength(const wchar_t *text)
{
    const wchar_t *end = text;
    while (*end)
        ++end;
    return end - text;
}

// CompareStart
int CompareStart(const char *first, const char *second, size_t count)
{
    return _strnicmp(first, second, count);
}

// PrintArguments
int PrintArguments(char *out, size_t size, const char *format, va_list arguments)
{
    return _vsnprintf(out, size, format, arguments);
}

// Format
const char *Format(const char *format, ...)
{
    va_list arguments;
    va_start(arguments, format);
    PrintArguments(formatted, FormattedSize, format, arguments);
    va_end(arguments);
    formatted[FormattedSize - 1] = 0;
    return formatted;
}

// CopyAfterPrefix
void CopyAfterPrefix(const char *prefix, const char *text, char *out)
{
    if (CompareStart(prefix, text, strlen(prefix)) == 0) {
        char *end = out;
        const char *in = text + strlen(prefix);
        while (*in)
            *end++ = *in++;
        *end = 0;
    }
}

// Narrow
String Narrow(const WideString &text)
{
    unsigned int length = text.size();
    String narrow(length, 0);
    for (unsigned int i = 0; i < length; ++i)
        narrow[i] = NarrowCharacter(text[i]);
    return narrow;
}

// Narrow
String Narrow(const wchar_t *text)
{
    unsigned int length = GetLength(text);
    String narrow(length, 0);
    for (unsigned int i = 0; i < length; ++i)
        narrow[i] = NarrowCharacter(text[i]);
    return narrow;
}

// Widen
WideString Widen(const String &text)
{
    unsigned int length = text.size();
    WideString wide(length, 0);
    for (unsigned int i = 0; i < length; ++i)
        wide[i] = WidenCharacter(text[i]);
    return wide;
}

// Widen
WideString Widen(const char *text)
{
    unsigned int length = strlen(text);
    WideString wide(length, 0);
    for (unsigned int i = 0; i < length; ++i)
        wide[i] = WidenCharacter(text[i]);
    return wide;
}

// GetFileName
void GetFileName(const char *path, char *fileName)
{
    String whole(path);
    size_t last = whole.rfind('/');
    size_t backslash = whole.rfind('\\');
    if (last == String::npos)
        last = 0;
    if (backslash != String::npos && backslash > last)
        last = backslash;
    if (last > 0)
        strcpy(fileName, path + last + 1);
    else
        strcpy(fileName, path);
}

// GetDirectory
void GetDirectory(const char *path, char *directory)
{
    String whole(path);
    size_t last = whole.rfind('/');
    size_t backslash = whole.rfind('\\');
    if (last == String::npos)
        last = 0;
    if (backslash != String::npos && backslash > last)
        last = backslash;
    if (last > 0) {
        unsigned int length = whole.copy(directory, last);
        directory[length] = 0;
    } else {
        directory[0] = 0;
    }
}

} // namespace magma
