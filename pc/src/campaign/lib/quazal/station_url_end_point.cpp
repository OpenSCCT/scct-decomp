// station_url_end_point.cpp -- the computer and the port that an address names, from StationURL.cpp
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

// StationURL::StationURL -- an address with the text.
StationURL::StationURL(const wchar_t *text) : m_text(0)
{
    SetText(text);
}

// StationURL::StationURL -- a copy.
StationURL::StationURL(const StationURL &other) : m_text(0)
{
    SetText(other.m_text);
}

// StationURL::~StationURL -- releases the text.
StationURL::~StationURL()
{
    if (m_text != 0) {
        ReleaseArray(m_text);
    }
}

// StationURL::SetKind -- changes the kind and keeps the fields. The name is invented.
void StationURL::SetKind(int kind)
{
    StationURL old(m_text);
    switch (kind) {
    case KIND_PRUDP:
        SetText(L"prudp:/");
        break;
    case KIND_PRUDPS:
        SetText(L"prudps:/");
        break;
    }
    for (unsigned int i = 0; i < old.GetFieldCount(); i++) {
        wchar_t name[0x80];
        wchar_t value[0x80];
        old.GetFieldName(i, name, 0x80);
        old.GetValue(name, value, 0x80);
        AddValue(name, value);
    }
}

// StationURL::GetAddress -- the address of the computer. The name is invented.
String StationURL::GetAddress() const
{
    wchar_t text[0x80];
    text[0] = 0;
    GetValue(L"address", text, 0x80);
    return String(text);
}

// StationURL::IsSameEndPoint -- whether another address names the same computer and port. The name is invented.
bool StationURL::IsSameEndPoint(const StationURL &other) const
{
    return GetAddress() == other.GetAddress() && GetPort() == other.GetPort();
}

// StationURL::StationURL -- an address without fields.
StationURL::StationURL() : m_text(0)
{
    SetKind(KIND_PRUDP);
}

// StationURL::SetAddress -- changes the address of the computer. The name is invented.
void StationURL::SetAddress(const String &address)
{
    SetValue(L"address", address.GetText());
}

// StationURL::GetInetAddress -- the address as Windows takes it. The name is invented.
bool StationURL::GetInetAddress(InetAddress *address) const
{
    if (address->SetHost(GetAddress().GetText())) {
        address->SetPort(GetPort());
        return true;
    }
    return false;
}

// StationURL::SetInetAddress -- takes the address and the port from Windows. The name is invented.
bool StationURL::SetInetAddress(InetAddress *address)
{
    wchar_t text[0x80];
    if (address->GetText(text, 0x80)) {
        SetAddress(text);
        SetPort(address->GetPort());
        return true;
    }
    return false;
}

} // namespace Quazal
