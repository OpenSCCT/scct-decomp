// station_url_class.h -- an address of a station as a text of fields, such as "prudp:/address=10.0.0.1;port=9103"
// VIEW: StationURL with all its members, to be joined with station_url.h. The object is 4 bytes long.
#ifndef CAMPAIGN_QUAZAL_STATION_URL_CLASS_H
#define CAMPAIGN_QUAZAL_STATION_URL_CLASS_H

#define CAMPAIGN_QUAZAL_STATION_URL_H       // this header takes the place of the other one

#include "result_class.h"

#include "list.h"
#include "memory_manager.h"
#include "message.h"
#include "quazal_string.h"
#include "root_object.h"

namespace Quazal {

class InetAddress;

// StationURL.cpp names the class. The names of its members are invented.
// A text starts with its kind and ":/". Fields follow with ';' between them. The fields behind a '#' are private.
class StationURL : public RootObject {
public:
    enum Kind { KIND_NONE = 0, KIND_PRUDP = 1, KIND_PRUDPS = 2 };

    // One field of the text, which is not copied.
    class Field {
    public:
        // Field -- stands in front of the first field.
        Field(const wchar_t *text)                                                      // 0x490d80
            : m_bPrivate(false), m_text(text), m_length(0), m_value(0), m_valueLength(0), m_name(0), m_nameLength(0)
        {
        }

        // Set -- goes to another place of the text.
        void Set(const wchar_t *text, bool isPrivate)                                   // 0x490db0
        {
            m_text = text;
            m_bPrivate = isPrivate;
        }

        Result Parse(const wchar_t *text, bool isPrivate);                              // 0x4910a0
        Result Parse() { return Parse(m_text, m_bPrivate); }                            // 0x4911f0

        // IsNamed -- whether the field has the name.
        bool IsNamed(const wchar_t *name) const                                         // 0x490dc0
        {
            unsigned int length = wcslen(name);
            return wcsncmp(m_name, name, length > m_nameLength ? length : m_nameLength) == 0;
        }

        bool m_bPrivate;            // +0x00
        const wchar_t *m_text;      // +0x04
        unsigned int m_length;      // +0x08
        const wchar_t *m_value;     // +0x0c
        unsigned int m_valueLength; // +0x10
        const wchar_t *m_name;      // +0x14
        unsigned int m_nameLength;  // +0x18
    };

    StationURL();                                                                       // 0x492680
    StationURL(const wchar_t *text);                                                    // 0x4914e0
    StationURL(const StationURL &other);                                                // 0x491500
    ~StationURL();                                                                      // 0x491520

    bool operator==(const StationURL &other) const { return wcscmp(m_text, other.m_text) == 0; }    // 0x491630
    bool operator!=(const StationURL &other) const { return wcscmp(m_text, other.m_text) != 0; }    // 0x491650

    void SetText(const wchar_t *text);                                                  // 0x491210
    const wchar_t *GetText() const { return m_text; }                                   // 0x490e60
    bool IsValid() const;                                                               // 0x4913b0

    int GetKind() const;                                                                // 0x491550
    void SetKind(int kind);                                                             // 0x4920e0
    Result GetKindName(wchar_t *name, unsigned int capacity) const;                     // 0x491280

    Result GetNextField(Field *field) const;                                            // 0x490f50
    unsigned int GetFieldCount(bool isPrivate = false) const;                           // 0x491ea0
    Result GetFieldName(unsigned int index, wchar_t *name, unsigned int capacity, bool isPrivate = false) const; // 0x491f70

    Result GetValue(const wchar_t *name, wchar_t *value, unsigned int capacity, bool isPrivate = false) const;  // 0x491670
    int GetNumber(const wchar_t *name) const;                                           // 0x491800
    bool GetData(const wchar_t *name, unsigned char *data, unsigned int size) const;    // 0x491860
    Result AddValue(const wchar_t *name, const wchar_t *value, bool isPrivate = false); // 0x4918d0
    Result SetValue(const wchar_t *name, const wchar_t *value, bool isPrivate = false); // 0x492280
    Result SetNumber(const wchar_t *name, int value);                                   // 0x492810
    Result SetData(const wchar_t *name, unsigned char *data, unsigned int size);        // 0x492860
    Result RemoveValue(const wchar_t *name, bool isPrivate = false);                    // 0x491bb0

    String GetAddress() const;                                                          // 0x4921c0
    unsigned short GetPort() const { return (unsigned short)GetNumber(L"port"); }       // 0x492210
    int GetStream() const;                                                              // 0x492220
    int GetStreamID() const;                                                            // 0x492230
    int GetPID() const;                                                                 // 0x492240
    int GetCID() const;                                                                 // 0x492250
    int GetRVCID() const;                                                               // 0x492260
    int GetType() const;                                                                // 0x492270
    void SetAddress(const String &address);                                             // 0x492750
    void SetPort(unsigned short port);                                                  // 0x4928c0
    void SetStream(int stream);                                                         // 0x492910
    void SetStreamID(unsigned char id);                                                 // 0x492960
    void SetPID(int id);                                                                // 0x4929b0
    void SetCID(int id);                                                                // 0x492a00
    void SetRVCID(int id);                                                              // 0x492a50
    void SetType(int type);                                                             // 0x492aa0

    bool IsSameEndPoint(const StationURL &other) const;                                 // 0x4925a0
    bool GetInetAddress(InetAddress *address) const;                                    // 0x492780
    bool SetInetAddress(InetAddress *address);                                          // 0x492af0

private:
    wchar_t *m_text;                // +0x00
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_STATION_URL_CLASS_H
