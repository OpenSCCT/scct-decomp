// station_url_numbers.cpp -- the fields of an address that hold a number, from StationURL.cpp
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

// StationURL::GetNumber -- the value of a field as a number, or 0. The name is invented.
int StationURL::GetNumber(const wchar_t *name) const
{
    wchar_t text[0x80];
    if (Is(GetValue(name, text, 0x80), true)) {
        return _wtoi(text);
    }
    return 0;
}

// StationURL::GetStream -- the kind of the stream. The name is invented.
int StationURL::GetStream() const
{
    return GetNumber(L"stream");
}

// StationURL::GetStreamID -- the number of the stream. The name is invented.
int StationURL::GetStreamID() const
{
    return GetNumber(L"sid");
}

// StationURL::GetPID -- the number of the player. The name is invented.
int StationURL::GetPID() const
{
    return GetNumber(L"PID");
}

// StationURL::GetCID -- the number of the connection. The name is invented.
int StationURL::GetCID() const
{
    return GetNumber(L"CID");
}

// StationURL::GetRVCID -- the number of the connection at the rendezvous server. The name is invented.
int StationURL::GetRVCID() const
{
    return GetNumber(L"RVCID");
}

// StationURL::GetType -- the type of the address. The name is invented.
int StationURL::GetType() const
{
    return GetNumber(L"type");
}

// StationURL::SetNumber -- changes the value of a field to a number. The name is invented.
Result StationURL::SetNumber(const wchar_t *name, int value)
{
    String text;
    String::Format(&text, L"%d", value);
    return SetValue(name, text.GetText());
}

// StationURL::SetPort -- changes the number of the port. The name is invented.
void StationURL::SetPort(unsigned short port)
{
    SetNumber(L"port", port);
}

// StationURL::SetStream -- changes the kind of the stream. The name is invented.
void StationURL::SetStream(int stream)
{
    SetNumber(L"stream", stream);
}

// StationURL::SetStreamID -- changes the number of the stream. The name is invented.
void StationURL::SetStreamID(unsigned char id)
{
    SetNumber(L"sid", id);
}

// StationURL::SetPID -- changes the number of the player. The name is invented.
void StationURL::SetPID(int id)
{
    SetNumber(L"PID", id);
}

// StationURL::SetCID -- changes the number of the connection. The name is invented.
void StationURL::SetCID(int id)
{
    SetNumber(L"CID", id);
}

// StationURL::SetRVCID -- changes the number of the connection at the rendezvous server. The name is invented.
void StationURL::SetRVCID(int id)
{
    SetNumber(L"RVCID", id);
}

// StationURL::SetType -- changes the type of the address. The name is invented.
void StationURL::SetType(int type)
{
    SetNumber(L"type", type);
}

} // namespace Quazal
