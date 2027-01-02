// quazal_string.h -- the wide text class of the Quazal Net-Z library, from String.cpp
#ifndef CAMPAIGN_QUAZAL_STRING_H
#define CAMPAIGN_QUAZAL_STRING_H

#include <wchar.h>
#include "memory_manager.h"

namespace Quazal {

// A text that owns a copy of its characters. The file name String.cpp names the class; its members' names are invented.
class String {
public:
    String();                                       // 0x47ce90
    String(const char *text);                       // 0x47cee0
    String(const wchar_t *text);                    // 0x47cf00
    String(const String &other);                    // 0x47cf20
    ~String();                                      // 0x47cf40

    String &operator=(const char *text);            // 0x47cf60
    String &operator=(const wchar_t *text);         // 0x47cfa0
    String &operator=(const String &other);         // 0x47cfe0
    // operator== -- compares with a text of the program. The name comes from the operator the callers need.
    bool operator==(const wchar_t *text) const { return *this == String(text); }        // 0x19c7b0
    bool operator==(const String &other) const;     // 0x47d020
    bool operator!=(const wchar_t *text) const { return (*this == String(text)) == false; } // 0x4dc8b0
    bool operator!=(const String &other) const { return !(*this == other); }
    bool operator<(const String &other) const;      // 0x47d0c0
    String operator+(const wchar_t *text) const;    // 0x47d2b0
    String operator+(const String &other) const { return *this + other.m_szContent; }

    const wchar_t *GetText() const { return m_szContent; }
    int GetLength() const;                          // 0x47ccc0
    void Reserve(int length);                       // 0x47d160
    String Left(int length) const;                  // 0x47d380
    void CopyTo(char **copy) const;                 // 0x47d1c0
    void ReleaseCopy(char *copy) const;             // 0x47d1e0
    void CopyTo(wchar_t **copy) const;              // 0x47d270
    void ReleaseCopy(wchar_t *copy) const;          // 0x47d290

    static void Format(String *result, const wchar_t *format, ...);     // 0x47d200
    static void CreateCopy(wchar_t **copy, const char *text);           // 0x47cd80
    static void CreateCopy(char **copy, const wchar_t *text);           // 0x47cde0
    static void CreateCopy(wchar_t **copy, const wchar_t *text);        // 0x47ce40

    wchar_t *m_szContent;
};

class Message;

Message &operator>>(Message &message, String &text);                                    // 0x4a4570

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_STRING_H
