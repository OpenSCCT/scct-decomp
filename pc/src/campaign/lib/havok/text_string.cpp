// text_string.cpp -- hkString, the shared string of the Havok library, and its functions for character arrays
//
// hkString is a name in the library's type table. The names of the functions are invented unless a comment says more.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "text_string.h"

// Prints into a buffer of limited size. The name is invented.
int hkString::vsnprintf(char* buffer, int numBytes, const char* format, va_list arguments)
{
    return _vsnprintf(buffer, numBytes, format, arguments);
}

// Prints into a buffer of limited size. The name is invented.
int hkString::snprintf(char* buffer, int numBytes, const char* format, ...)
{
    va_list arguments;
    va_start(arguments, format);
    return _vsnprintf(buffer, numBytes, format, arguments);
}

// Prints into a buffer. The name is invented.
int hkString::sprintf(char* buffer, const char* format, ...)
{
    va_list arguments;
    va_start(arguments, format);
    return vsprintf(buffer, format, arguments);
}

// Compares two texts. The name is invented.
int hkString::compare(const char* a, const char* b)
{
    return strcmp(a, b);
}

// Compares the first characters of two texts. The name is invented.
int hkString::compare(const char* a, const char* b, int numChars)
{
    return strncmp(a, b, numChars);
}

// Compares two texts; upper and lower case are the same. The name is invented.
int hkString::compareIgnoringCase(const char* a, const char* b)
{
    for (int i = 0; a[i] || b[i]; ++i) {
        if (toLower(a[i]) < toLower(b[i])) {
            return -1;
        }
        if (toLower(a[i]) > toLower(b[i])) {
            return 1;
        }
    }
    return 0;
}

// Compares the first characters of two texts; upper and lower case are the same. The name is invented.
int hkString::compareIgnoringCase(const char* a, const char* b, int numChars)
{
    for (int i = 0; (a[i] || b[i]) && i < numChars; ++i) {
        if (toLower(a[i]) < toLower(b[i])) {
            return -1;
        }
        if (toLower(a[i]) > toLower(b[i])) {
            return 1;
        }
    }
    return 0;
}

// Copies a text. The name is invented.
void hkString::copy(char* to, const char* from)
{
    strcpy(to, from);
}

// Copies at most a number of characters. The name is invented.
void hkString::copy(char* to, const char* from, int numChars)
{
    if (numChars) {
        strncpy(to, from, numChars);
    }
}

// The length of a text. The name is invented.
int hkString::getLength(const char* text)
{
    return (int)strlen(text);
}

// The number that a text starts with. The name is invented.
double hkString::toReal(const char* text)
{
    return atof(text);
}

// Finds a text in another one. The name is invented.
const char* hkString::find(const char* text, const char* part)
{
    return strstr(text, part);
}

// Finds the first place of a character. The name is invented.
const char* hkString::find(const char* text, int c)
{
    return strchr(text, c);
}

// Finds the last place of a character. The name is invented.
const char* hkString::findLast(const char* text, int c)
{
    return strrchr(text, c);
}

// Changes a text to lower case in place. The name is invented.
char* hkString::lowerInPlace(char* text)
{
    for (int i = 0; text[i]; ++i) {
        text[i] = toLower(text[i]);
    }
    return text;
}

// Changes a text to upper case in place. The name is invented.
char* hkString::upperInPlace(char* text)
{
    for (int i = 0; text[i]; ++i) {
        text[i] = toUpper(text[i]);
    }
    return text;
}

// Copies memory. The name is invented.
void hkString::copyMemory(void* to, const void* from, int numBytes)
{
    memcpy(to, from, numBytes);
}

// Copies memory that may overlap. The name is invented.
void hkString::moveMemory(void* to, const void* from, int numBytes)
{
    memmove(to, from, numBytes);
}

// Fills memory with one byte. The name is invented.
void hkString::setMemory(void* to, int value, int numBytes)
{
    memset(to, value, numBytes);
}

// Compares memory. The name is invented.
int hkString::compareMemory(const void* a, const void* b, int numBytes)
{
    return memcmp(a, b, numBytes);
}

// Does the string start with a text? The name is invented.
hkBool hkString::startsWith(const char* text) const
{
    for (int i = 0; text[i]; ++i) {
        if (i >= getLength() || m_text[i] != text[i]) {
            return false;
        }
    }
    return true;
}

// Does the string end with another one? The name is invented.
hkBool hkString::endsWith(const hkString& text) const
{
    if (getLength() < text.getLength()) {
        return false;
    }
    int start = getLength() - text.getLength();
    for (int i = 0; i < text.getLength(); ++i) {
        if (m_text[start + i] != text.m_text[i]) {
            return false;
        }
    }
    return true;
}

// Does the string end with a text? The name is invented.
hkBool hkString::endsWith(const char* text) const
{
    int start = getLength() - (int)strlen(text);
    if (start < 0) {
        return false;
    }
    for (int i = 0; text[i]; ++i) {
        if (m_text[start + i] != text[i]) {
            return false;
        }
    }
    return true;
}

// Copies a text into memory of its own. The name is invented.
char* hkString::duplicate(const char* text)
{
    char* copy = (char*)hkMemoryInstance->allocate((int)strlen(text) + 1, HK_USE_STRING);
    strcpy(copy, text);
    return copy;
}

// Copies at most a number of characters into memory of its own. The name is invented.
char* hkString::duplicate(const char* text, int maxLength)
{
    int length = (int)strlen(text);
    if (length > maxLength) {
        length = maxLength;
    }
    char* result = (char*)hkMemoryInstance->allocate(length + 1, HK_USE_STRING);
    copy(result, text, length);
    result[length] = 0;
    return result;
}

// Frees the buffer. The name is invented.
void hkString::Buffer::release()
{
    hkMemoryInstance->deallocateChunk(this, getMemorySize(), HK_USE_STRING);
}

// Makes a second buffer with the same text. The name is invented.
hkString::Buffer* hkString::Buffer::copy() const
{
    int numBytes = getMemorySize();
    Buffer* result = (Buffer*)hkMemoryInstance->allocateChunk(numBytes, HK_USE_STRING);
    result->m_length = m_length;
    result->m_capacity = m_capacity;
    result->m_furtherOwners = 0;
    memcpy(result + 1, this + 1, m_length + 1);
    return result;
}

// Makes a buffer for a text of a length; at least 51 characters fit. The name is invented.
hkString::Buffer* hkString::Buffer::create(int length)
{
    int capacity = length;
    if (capacity < 51) {
        capacity = 51;
    }
    Buffer* result = (Buffer*)hkMemoryInstance->allocateChunk(capacity + 1 + sizeof(Buffer), HK_USE_STRING);
    result->m_length = length;
    result->m_capacity = capacity;
    result->m_furtherOwners = 0;
    return result;
}

// Finds a character from a place on. The name is invented.
int hkString::indexOf(char c, int start, int end) const
{
    int length = getLength();
    for (int i = start; i < length && i < end; ++i) {
        if (m_text[i] == c) {
            return i;
        }
    }
    return -1;
}

// Finds the last place of a character in a part of the string. The name is invented.
int hkString::lastIndexOf(char c, int start, int end) const
{
    int length = getLength();
    if (end > length) {
        end = length;
    }
    for (int i = end - 1; i >= start; --i) {
        if (m_text[i] == c) {
            return i;
        }
    }
    return -1;
}

// Does the string start with another one? The name is invented.
hkBool hkString::startsWith(const hkString& text) const
{
    return startsWith(text.m_text);
}

// Puts a text behind the string. The name is invented.
hkString& hkString::operator+=(const char* text)
{
    int length = getLength();
    int added = getLength(text);
    int newLength = added + length;
    if (newLength > getBuffer()->m_capacity || getBuffer()->m_furtherOwners > 0) {
        char* copy = Buffer::create((newLength > length ? newLength : length) * 2)->getText();
        copyMemory(copy, m_text, length);
        getBuffer()->removeOwner();
        m_text = copy;
    }
    copyMemory(m_text + length, text, added + 1);
    getBuffer()->m_length = newLength;
    return *this;
}

// Puts another string behind the string. The name is invented.
hkString& hkString::operator+=(const hkString& text)
{
    int length = getLength();
    int added = text.getLength();
    int newLength = added + length;
    if (newLength > getBuffer()->m_capacity || getBuffer()->m_furtherOwners > 0) {
        char* copy = Buffer::create((newLength > length ? newLength : length) * 2)->getText();
        copyMemory(copy, m_text, length);
        getBuffer()->removeOwner();
        m_text = copy;
    }
    copyMemory(m_text + length, text.m_text, added + 1);
    getBuffer()->m_length = newLength;
    return *this;
}

// Prints into a string and gives it a larger buffer until the text fits. The name is invented.
void hkString::format(hkString& result, const char* format, ...)
{
    if (result.getBuffer()->m_furtherOwners > 0 || result.getBuffer()->getMemorySize() < 51) {
        result.getBuffer()->removeOwner();
        result.m_text = Buffer::create(255)->getText();
    }
    int length;
    for (;;) {
        int size = result.getBuffer()->getMemorySize();
        va_list arguments;
        va_start(arguments, format);
        length = vsnprintf(result.m_text, size / 2, format, arguments);
        if (length >= 0) {
            if (length < size) {
                break;
            }
            result.getBuffer()->removeOwner();
        } else {
            result.getBuffer()->removeOwner();
            length = size * 2;
            if (length < 255) {
                length = 255;
            }
        }
        result.m_text = Buffer::create(length)->getText();
    }
    result.getBuffer()->m_length = length;
}

// Both strings, one after the other. The name is invented.
hkString hkString::operator+(const hkString& text) const
{
    int length = getLength();
    int added = text.getLength();
    char* result = Buffer::create(added + length)->getText();
    memcpy(result, m_text, length);
    memcpy(result + length, text.m_text, added + 1);
    return hkString(result);
}

// The string with a text behind it. The name is invented.
hkString hkString::operator+(const char* text) const
{
    int length = getLength();
    int added = (int)strlen(text);
    char* result = Buffer::create(added + length)->getText();
    memcpy(result, m_text, length);
    memcpy(result + length, text, added + 1);
    return hkString(result);
}

// A part of the string. The name is invented.
hkString hkString::substring(int start, int length) const
{
    if (length - start > getLength()) {
        length = getLength() - start;
    }
    char* result = Buffer::create(length)->getText();
    memcpy(result, m_text + start, length);
    result[length] = 0;
    return hkString(result);
}

// The string in upper case. The name is invented.
hkString hkString::toUpper() const
{
    char* result = getBuffer()->copy()->getText();
    for (int i = 0; i < getLength(); ++i) {
        result[i] = toUpper(result[i]);
    }
    return hkString(result);
}

// The string in lower case. The name is invented.
hkString hkString::toLower() const
{
    char* result = getBuffer()->copy()->getText();
    for (int i = 0; i < getLength(); ++i) {
        result[i] = toLower(result[i]);
    }
    return hkString(result);
}

// The string with another character in one place or in all. The name is invented.
hkString hkString::replace(char from, char to, ReplaceMode mode) const
{
    char* result = getBuffer()->copy()->getText();
    for (int i = 0; i < getLength(); ++i) {
        if (result[i] == from) {
            result[i] = to;
            if (mode == REPLACE_ONE) {
                break;
            }
        }
    }
    return hkString(result);
}

// The string with another text in one place or in all. The name is invented.
hkString hkString::replace(const hkString& from, const hkString& to, ReplaceMode mode) const
{
    hkString result;
    const char* text = m_text;
    int start = 0;
    const char* found = find(text, from.m_text);
    while (found) {
        int length = (int)(found - text) - start;
        result += substring(start, length);
        result += to;
        start += from.getLength() + length;
        if (mode == REPLACE_ONE) {
            break;
        }
        found = find(text + start, from.m_text);
    }
    result += text + start;
    return result;
}
