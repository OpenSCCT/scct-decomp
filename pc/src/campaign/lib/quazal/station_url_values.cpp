// station_url_values.cpp -- the values of the fields of an address, from StationURL.cpp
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

// StationURL::GetValue -- copies the value of a field. The name is invented.
Result StationURL::GetValue(const wchar_t *name, wchar_t *value, unsigned int capacity, bool isPrivate) const
{
    if (!IsValid()) {
        return Result((ResultCode)RESULT_URL_MALFORMED);
    }
    if (name == 0 || value == 0) {
        return Result(RESULT_INVALID_PARAMETERS);
    }
    Field field(m_text);
    while (Is(GetNextField(&field), true) && Is(field.Parse(), true)) {
        if (isPrivate == field.m_bPrivate && field.IsNamed(name)) {
            return CopyText(value, capacity, field.m_value, field.m_valueLength);
        }
    }
    return Result((ResultCode)RESULT_URL_NO_FIELD);
}

// StationURL::GetData -- the value of a field as bytes. The name is invented.
bool StationURL::GetData(const wchar_t *name, unsigned char *data, unsigned int size) const
{
    wchar_t text[0x100];
    if (Is(GetValue(name, text, 0x100), true)) {
        DecodeHex(text, data, size);
        return true;
    }
    return false;
}

// FAKEMATCH: the same literals again; the library was built without string pooling
extern const wchar_t g_equals2[];       // 0x1113d57c: L"="
extern const wchar_t g_separator2[];    // 0x1113d578: L";"
extern const wchar_t g_mark2[];         // 0x1113d580: L"#"
extern const wchar_t g_separator3[];    // 0x1113d584: L";"
extern const wchar_t g_equals3[];       // 0x1113d588: L"="

// StationURL::AddValue -- adds a field behind the others of its part. The name is invented.
Result StationURL::AddValue(const wchar_t *name, const wchar_t *value, bool isPrivate)
{
    if (!IsValid()) {
        return Result((ResultCode)RESULT_URL_MALFORMED);
    }
    if (name == 0 || value == 0) {
        return Result(RESULT_INVALID_PARAMETERS);
    }
    wchar_t kind[0x40];
    if (Is(GetKindName(kind, 0x40), false)) {
        return Result((ResultCode)RESULT_URL_KIND_UNKNOWN);
    }
    wchar_t *text = AllocateArray<wchar_t>(0x400, L"StationURL.cpp", 0x24b);
    memset(text, 0, 0x400 * sizeof(wchar_t));
    wcscat(text, kind);
    wcscat(text, L":/");
    Field field(m_text);
    bool hasMark = false;
    bool isAdded = false;
    bool isFirst = true;
    while (Is(GetNextField(&field), true) && Is(field.Parse(), true)) {
        if (field.m_bPrivate && !hasMark) {
            hasMark = true;
            if (!isPrivate) {
                if (!isFirst) {
                    wcscat(text, L";");
                }
                wcscat(text, name);
                wcscat(text, L"=");
                wcscat(text, value);
                isAdded = true;
            }
            wcscat(text, L"#");
        } else if (!isFirst) {
            wcscat(text, g_separator2);
        }
        isFirst = false;
        wcsncat(text, field.m_name, field.m_nameLength);
        wcscat(text, g_equals2);
        wcsncat(text, field.m_value, field.m_valueLength);
    }
    if (!isAdded) {
        if (!hasMark && isPrivate) {
            wcscat(text, g_mark2);
        } else if (!isFirst) {
            wcscat(text, g_separator3);
        }
        wcscat(text, name);
        wcscat(text, g_equals3);
        wcscat(text, value);
    }
    SetText(text);
    ReleaseArray(text);
    return Result(RESULT_SUCCESS);
}

// StationURL::SetValue -- changes the value of a field or adds the field. The name is invented.
Result StationURL::SetValue(const wchar_t *name, const wchar_t *value, bool isPrivate)
{
    if (!IsValid()) {
        return Result((ResultCode)RESULT_URL_MALFORMED);
    }
    if (name == 0 || value == 0) {
        return Result(RESULT_INVALID_PARAMETERS);
    }
    wchar_t old[0x80];
    if (Is(GetValue(name, old, 0x80), false)) {
        return AddValue(name, value, isPrivate);
    }
    wchar_t kind[0x40];
    if (Is(GetKindName(kind, 0x40), false)) {
        return Result((ResultCode)RESULT_URL_KIND_UNKNOWN);
    }
    wchar_t *text = AllocateArray<wchar_t>(0x400, L"StationURL.cpp", 0x20f);
    memset(text, 0, 0x400 * sizeof(wchar_t));
    wcscat(text, kind);
    wcscat(text, L":/");
    Field field(m_text);
    bool hasMark = false;
    bool isFirst = true;
    bool isChanged = false;
    while (Is(GetNextField(&field), true) && Is(field.Parse(), true)) {
        if (field.m_bPrivate && !hasMark) {
            hasMark = true;
            wcscat(text, L"#");
        } else if (!isFirst) {
            wcscat(text, L";");
        }
        isFirst = false;
        wcsncat(text, field.m_name, field.m_nameLength);
        wcscat(text, L"=");
        if (field.m_bPrivate == isPrivate && field.IsNamed(name)) {
            wcscat(text, value);
            isChanged = true;
        } else {
            wcsncat(text, field.m_value, field.m_valueLength);
        }
    }
    if (isChanged) {
        SetText(text);
    }
    ReleaseArray(text);
    return isChanged ? Result(RESULT_SUCCESS) : Result((ResultCode)RESULT_URL_NO_FIELD);
}

// StationURL::SetData -- changes the value of a field to bytes. The name is invented.
Result StationURL::SetData(const wchar_t *name, unsigned char *data, unsigned int size)
{
    wchar_t text[0x100];
    EncodeHex(data, size, text, 0x100);
    return SetValue(name, text);
}

} // namespace Quazal
