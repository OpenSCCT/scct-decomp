// quazal_string.cpp -- the wide text class of the Quazal Net-Z library (String.cpp)
#include <string.h>
#include <stdarg.h>
#include <stdio.h>
#include "platform_api.h"
#include "quazal_string.h"

namespace Quazal {

// GetLength: the number of characters, 0 without a text. The name is invented.
int String::GetLength() const
{
    if (m_szContent == 0) {
        return 0;
    }
    return wcslen(m_szContent);
}

// CreateCopy: a new wide copy of an ANSI text, or none of none. The name is invented.
inline void String::CreateCopy(wchar_t **copy, const char *text)
{
    if (text == 0) {
        *copy = 0;
        return;
    }
    int length = strlen(text) + 1;
    *copy = AllocateArray<wchar_t>(length, L"String.cpp", 47);
    MultiByteToWideChar(CP_ACP, 0, text, -1, *copy, length);
}

// CreateCopy: a new ANSI copy of a wide text, or none of none. The name is invented.
inline void String::CreateCopy(char **copy, const wchar_t *text)
{
    if (text == 0) {
        *copy = 0;
        return;
    }
    int length = wcslen(text) + 1;
    *copy = AllocateArray<char>(length, L"String.cpp", 57);
    WideCharToMultiByte(CP_ACP, 0, text, -1, *copy, length, 0, 0);
}

// CreateCopy: a new copy of a wide text, or none of none. The name is invented.
inline void String::CreateCopy(wchar_t **copy, const wchar_t *text)
{
    if (text == 0) {
        *copy = 0;
        return;
    }
    int length = wcslen(text) + 1;
    *copy = AllocateArray<wchar_t>(length, L"String.cpp", 66);
    wcscpy(*copy, text);
}

// Constructor of an empty text. The file name String.cpp names the class.
String::String()
{
    CreateCopy(&m_szContent, L"");
}

// Constructor from an ANSI text. The file name String.cpp names the class.
String::String(const char *text)
{
    CreateCopy(&m_szContent, text);
}

// Constructor from a wide text. The file name String.cpp names the class.
String::String(const wchar_t *text)
{
    CreateCopy(&m_szContent, text);
}

// Copy constructor. The file name String.cpp names the class.
String::String(const String &other)
{
    CreateCopy(&m_szContent, other.m_szContent);
}

// Destructor: gives the text back. The file name String.cpp names the class.
String::~String()
{
    if (m_szContent != 0) {
        ReleaseArray(m_szContent);
    }
}

// Assignment of an ANSI text.
String &String::operator=(const char *text)
{
    if (m_szContent != 0) {
        ReleaseArray(m_szContent);
    }
    CreateCopy(&m_szContent, text);
    return *this;
}

// Assignment of a wide text.
String &String::operator=(const wchar_t *text)
{
    if (m_szContent != text) {
        if (m_szContent != 0) {
            ReleaseArray(m_szContent);
        }
        CreateCopy(&m_szContent, text);
    }
    return *this;
}

// Assignment of another text.
String &String::operator=(const String &other)
{
    if (m_szContent != other.m_szContent) {
        if (m_szContent != 0) {
            ReleaseArray(m_szContent);
        }
        CreateCopy(&m_szContent, other.m_szContent);
    }
    return *this;
}

// Comparison for equality: no text equals the empty text.
bool String::operator==(const String &other) const
{
    const wchar_t *otherContent = other.m_szContent;
    if (m_szContent == otherContent) {
        return true;
    }
    if (m_szContent == 0) {
        return String("") == other;
    }
    if (other.m_szContent == 0) {
        return *this == String("");
    }
    return wcscmp(m_szContent, other.m_szContent) == 0;
}

// Comparison of the order: no text counts as the empty text.
bool String::operator<(const String &other) const
{
    const wchar_t *otherContent = other.m_szContent;
    if (m_szContent == otherContent) {
        return false;
    }
    if (m_szContent == 0) {
        return String("") < other;
    }
    if (other.m_szContent == 0) {
        return *this < String("");
    }
    return wcscmp(m_szContent, other.m_szContent) < 0;
}

// Reserve: replaces the text by an empty one with room for a number of characters. The name is invented.
void String::Reserve(int length)
{
    if (m_szContent != 0) {
        ReleaseArray(m_szContent);
    }
    m_szContent = AllocateArray<wchar_t>(length, L"String.cpp", 191);
    m_szContent[0] = 0;
}

// CopyTo: an ANSI copy that the caller gives back with ReleaseCopy. The name is invented.
void String::CopyTo(char **copy) const
{
    CreateCopy(copy, m_szContent);
}

// ReleaseCopy: gives an ANSI copy of CopyTo back. The name is invented.
void String::ReleaseCopy(char *copy) const
{
    if (copy != 0) {
        ReleaseArray(copy);
    }
}

// Format: writes a formatted text of at most 4,096 characters into a string. The name is invented.
void String::Format(String *result, const wchar_t *format, ...)
{
    wchar_t text[4096];
    va_list arguments;
    va_start(arguments, format);
    _vsnwprintf(text, 4096, format, arguments);
    *result = text;
}

// CopyTo: a wide copy that the caller gives back with ReleaseCopy. The name is invented.
void String::CopyTo(wchar_t **copy) const
{
    CreateCopy(copy, m_szContent);
}

// ReleaseCopy: gives a wide copy of CopyTo back. The name is invented.
void String::ReleaseCopy(wchar_t *copy) const
{
    if (copy != 0) {
        ReleaseArray(copy);
    }
}

// The text with another one behind it.
String String::operator+(const wchar_t *text) const
{
    if (m_szContent == 0) {
        return String(text);
    }
    if (text == 0 || text[0] == 0) {
        return String(m_szContent);
    }
    String sum;
    int length = GetLength();
    sum.Reserve(length + wcslen(text) + 1);
    wcscpy(sum.m_szContent, m_szContent);
    wcscpy(sum.m_szContent + length, text);
    return sum;
}

// Left: the first characters of the text. The name is invented.
String String::Left(int length) const
{
    String start;
    int available = GetLength();
    if (available < length) {
        length = available;
    }
    start.Reserve(length + 1);
    memcpy(start.m_szContent, m_szContent, length * sizeof(wchar_t));
    start.m_szContent[length] = 0;
    return start;
}

} // namespace Quazal
