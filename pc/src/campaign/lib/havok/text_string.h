// text_string.h -- hkString, the library's shared string, and its functions for plain character arrays
//
// hkString is a name in the library's type table. The member names are invented.
#ifndef CAMPAIGN_LIB_HAVOK_TEXT_STRING_H
#define CAMPAIGN_LIB_HAVOK_TEXT_STRING_H

#include <stdarg.h>
#include "havok_base.h"

class hkString {
public:
    void* operator new(unsigned int, void* place) { return place; }

    // The text and what stands in front of it. Assignment shares it, so a count of further owners is kept.
    class Buffer {
    public:
        char* getText() { return (char*)(this + 1); }
        char* addOwner()
        {
            ++m_furtherOwners;
            return getText();
        }
        int getMemorySize() const { return m_capacity + 1 + (int)sizeof(Buffer); }
        static Buffer* create(int length);
        Buffer* copy() const;
        void release();
        void removeOwner()
        {
            if (--m_furtherOwners < 0) {
                release();
            }
        }

        int m_length;
        int m_capacity;
        int m_furtherOwners;
    };

    // Which occurrences a replacement changes.
    enum ReplaceMode { REPLACE_ONE, REPLACE_ALL };

    hkString() : m_text(s_empty.m_buffer.addOwner()) {}
    hkString(const hkString& other) : m_text(other.getBuffer()->addOwner()) {}
    hkString(Buffer* buffer) : m_text(buffer->getText()) {}
    __forceinline hkString(const char* text)
    {
        if (text) {
            int length = getLength(text);
            m_text = Buffer::create(length)->getText();
            copyMemory(m_text, text, length + 1);
        } else {
            m_text = s_empty.m_buffer.addOwner();
        }
    }
    // The first characters of a text.
    hkString(const char* text, int length) : m_text(Buffer::create(length)->getText())
    {
        copyMemory(m_text, text, length);
        m_text[length] = 0;
    }
    __forceinline ~hkString() { getBuffer()->removeOwner(); }

    hkString& operator=(const char* text);
    __forceinline hkString& operator=(const hkString& other)
    {
        char* text = other.getBuffer()->addOwner();
        getBuffer()->removeOwner();
        m_text = text;
        return *this;
    }
    // The assignment without a call.
    __forceinline void assign(const char* text)
    {
        if (text && *text) {
            int length = getLength(text);
            if (getBuffer()->m_capacity < length || getBuffer()->m_furtherOwners > 0) {
                getBuffer()->removeOwner();
                m_text = Buffer::create(length)->getText();
            }
            copyMemory(m_text, text, length + 1);
            getBuffer()->m_length = length;
        } else {
            getBuffer()->removeOwner();
            m_text = s_empty.m_buffer.addOwner();
        }
    }

    int getLength() const { return getBuffer()->m_length; }
    char operator[](int index) const { return m_text[index]; }
    const char* getText() const { return m_text; }
    int compareTo(const char* text) const { return compare(m_text, text); }
    hkBool operator==(const char* text) const { return compare(m_text, text) == 0; }
    hkBool startsWith(const char* text) const;
    hkBool startsWith(const hkString& text) const;
    hkBool endsWith(const hkString& text) const;
    hkBool endsWith(const char* text) const;
    int indexOf(char c, int start, int end) const;
    int lastIndexOf(char c, int start, int end) const;
    hkString& operator+=(const char* text);
    hkString& operator+=(const hkString& text);
    hkString operator+(const hkString& text) const;
    hkString operator+(const char* text) const;
    hkString substring(int start, int length) const;
    hkString replace(char from, char to, ReplaceMode mode) const;
    hkString replace(const hkString& from, const hkString& to, ReplaceMode mode) const;
    hkString toUpper() const;
    hkString toLower() const;
    static void format(hkString& result, const char* format, ...);

    static char toUpper(char c) { return c >= 'a' && c <= 'z' ? (char)(c - ('a' - 'A')) : c; }
    static char toLower(char c) { return c >= 'A' && c <= 'Z' ? (char)(c + ('a' - 'A')) : c; }
    static int vsnprintf(char* buffer, int numBytes, const char* format, va_list arguments);
    static int snprintf(char* buffer, int numBytes, const char* format, ...);
    static int sprintf(char* buffer, const char* format, ...);
    static int compare(const char* a, const char* b);
    static int compare(const char* a, const char* b, int numChars);
    static int compareIgnoringCase(const char* a, const char* b);
    static int compareIgnoringCase(const char* a, const char* b, int numChars);
    static void copy(char* to, const char* from);
    static void copy(char* to, const char* from, int numChars);
    static int getLength(const char* text);
    static int toInteger(const char* text, char** end, int base);
    static int toInteger(const char* text); // 0x4ffdd0
    static double toReal(const char* text);
    static const char* find(const char* text, const char* part);
    static const char* find(const char* text, int c);
    static const char* findLast(const char* text, int c);
    static char* lowerInPlace(char* text);
    static char* upperInPlace(char* text);
    static void copyMemory(void* to, const void* from, int numBytes);
    static void moveMemory(void* to, const void* from, int numBytes);
    static void setMemory(void* to, int value, int numBytes);
    static int compareMemory(const void* a, const void* b, int numBytes);
    static char* duplicate(const char* text);
    static char* duplicate(const char* text, int maxLength);

private:
    // The buffer of the empty string with its terminator.
    struct EmptyBuffer {
        Buffer m_buffer;
        char m_text[4];
    };

    explicit hkString(char* text) : m_text(text) {}

    Buffer* getBuffer() const { return (Buffer*)m_text - 1; }

    static EmptyBuffer s_empty; // 0x1131b440

    char* m_text;
};

#endif // CAMPAIGN_LIB_HAVOK_TEXT_STRING_H
