// station_url_fields.cpp -- the fields that the text of an address is made of, from StationURL.cpp
#include "station_url_class.h"

#include <stdlib.h>
#include <string.h>
#include <wchar.h>

namespace Quazal {

// An address of the Internet protocol.
// VIEW: part of InetAddress, to be joined with inet_address.h
class InetAddress {
public:
    bool SetHost(const wchar_t *text);                                                  // 0x4acfc0
    void SetPort(unsigned short port);                                                  // 0x4ad0d0
    unsigned short GetPort() const;                                                     // 0x4ad0f0
    bool GetText(wchar_t *text, int length) const;                                      // 0x4ad090
};

Result CopyText(wchar_t *target, unsigned int capacity, const wchar_t *text, unsigned int length);              // 0x490e70
bool EncodeHex(const unsigned char *data, unsigned int size, wchar_t *text, unsigned int capacity);             // 0x4bd890
bool DecodeHex(const wchar_t *text, unsigned char *data, unsigned int size);                                    // 0x4bd900

// The results that only this class gives. The names are invented.
enum {
    RESULT_NO_TEXT = 0x8001000c,
    RESULT_NO_SUCH_INDEX = 0x80010008,
    RESULT_URL_MALFORMED = 0x80050003,
    RESULT_URL_NO_FIELD = 0x80050004,
    RESULT_URL_KIND_UNKNOWN = 0x80050005
};

// FindFieldEnd -- where the next field starts, and whether a '#' stands there. The name is invented.
const wchar_t *FindFieldEnd(const wchar_t *text, bool *isMark)
{
    const wchar_t *separator = wcsstr(text, L";");
    const wchar_t *mark = wcsstr(text, L"#");
    if (separator == 0) {
        *isMark = true;
        return mark;
    }
    if (mark == 0) {
        *isMark = false;
        return separator;
    }
    if (separator < mark) {
        *isMark = false;
        return separator;
    }
    *isMark = true;
    return mark;
}

// StationURL::GetKindName -- copies what stands in front of ":/". The name is invented.
Result StationURL::GetKindName(wchar_t *name, unsigned int capacity) const
{
    if (m_text == 0) {
        return Result((ResultCode)RESULT_NO_TEXT);
    }
    if (name == 0) {
        return Result(RESULT_INVALID_PARAMETERS);
    }
    const wchar_t *end = wcsstr(m_text, L":/");
    if (end == 0) {
        return Result((ResultCode)RESULT_URL_MALFORMED);
    }
    if (end == m_text) {
        return Result((ResultCode)RESULT_URL_MALFORMED);
    }
    unsigned int length = end - m_text;
    for (unsigned int i = 0; i < length; i++) {
        wchar_t c = m_text[i];
        if (!((c >= L'A' && c <= L'Z') || (c >= L'a' && c <= L'z') || (c >= L'0' && c <= L'9') || c == L'-' || c == L'_')) {
            return Result((ResultCode)RESULT_URL_MALFORMED);
        }
    }
    return CopyText(name, capacity, m_text, length);
}

// StationURL::IsValid -- whether the text has a kind and well-formed fields. The name is invented.
bool StationURL::IsValid() const
{
    if (m_text == 0) {
        return false;
    }
    wchar_t kind[0x40];
    if (Is(GetKindName(kind, 0x40), false)) {
        return false;
    }
    bool wasPrivate = false;
    Field field(m_text);
    while (Is(GetNextField(&field), true)) {
        if (!field.m_bPrivate && wasPrivate) {
            return false;
        }
        wasPrivate = field.m_bPrivate;
        if (Is(field.Parse(), false)) {
            return false;
        }
    }
    return true;
}

// StationURL::GetKind -- the kind as a number. The name is invented.
int StationURL::GetKind() const
{
    wchar_t kind[0x80];
    if (Is(GetKindName(kind, 0x80), true)) {
        if (wcscmp(kind, L"prudp") == 0) {
            return KIND_PRUDP;
        }
        if (wcscmp(kind, L"prudps") == 0) {
            return KIND_PRUDPS;
        }
    }
    return KIND_NONE;
}

// StationURL::GetFieldCount -- how many public or private fields the text has. The name is invented.
unsigned int StationURL::GetFieldCount(bool isPrivate) const
{
    if (!IsValid()) {
        return 0;
    }
    unsigned int count = 0;
    Field field(m_text);
    while (Is(GetNextField(&field), true) && Is(field.Parse(), true)) {
        if (isPrivate == field.m_bPrivate) {
            count++;
        }
    }
    return count;
}

// StationURL::GetFieldName -- copies the name of a field. The name is invented.
Result StationURL::GetFieldName(unsigned int index, wchar_t *name, unsigned int capacity, bool isPrivate) const
{
    if (!IsValid()) {
        return Result((ResultCode)RESULT_URL_MALFORMED);
    }
    if (name == 0) {
        return Result(RESULT_INVALID_PARAMETERS);
    }
    unsigned int count = 0;
    Field field(m_text);
    while (Is(GetNextField(&field), true) && Is(field.Parse(), true)) {
        if (isPrivate == field.m_bPrivate && index == count++) {
            return CopyText(name, capacity, field.m_name, field.m_nameLength);
        }
    }
    return Result((ResultCode)RESULT_NO_SUCH_INDEX);
}

} // namespace Quazal
