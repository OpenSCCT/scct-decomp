// session_description.h -- what a session tells about itself to those who look for one, from SessionDescription.cpp
#ifndef CAMPAIGN_QUAZAL_SESSION_DESCRIPTION_H
#define CAMPAIGN_QUAZAL_SESSION_DESCRIPTION_H

#include <map>

#include "mem_allocator.h"
#include "message.h"
#include "quazal_string.h"
#include "session_discovery_table.h"

namespace Quazal {

// SessionDescription.cpp names the class; its members' names are invented.
class SessionDescription {
public:
    typedef std::map<String, String, std::less<String>, MemAllocator<std::pair<const String, String> > > AttributeMap;

    enum {
        FORMAT_VERSION = 1,
        MAXIMUM_ATTRIBUTE_TEXT = 0x400,     // all attributes joined
        MAXIMUM_TEXT = 0x7f                 // the name or the value of one attribute
    };

    SessionDescription();                                                       // 0x48af00
    SessionDescription(const SessionDescription &other);                        // 0x48af70
    ~SessionDescription();                                                      // 0x48acd0

    void SetProduct(const wchar_t *product);                                    // 0x488bd0
    void SetName(const wchar_t *name);                                          // 0x488bf0
    void SetHostUrl(const wchar_t *hostUrl);                                    // 0x488c10
    void SetDiscoveryName(const wchar_t *discoveryName);                        // 0x488c30
    void SetSessionUrl(const wchar_t *sessionUrl);                              // 0x488c50
    void SetVersion(unsigned int productVersion, unsigned int libraryVersion);  // 0x488c70
    const wchar_t *GetProduct() const;                                          // 0x488c90
    const wchar_t *GetName() const;                                             // 0x488ca0
    const wchar_t *GetHostUrl() const;                                          // 0x488cb0
    unsigned int GetProductVersion() const;                                     // 0x488cc0
    unsigned int GetLibraryVersion() const;                                     // 0x488cd0
    bool Join();                                                                // 0x488ce0

    void WriteText(Message &message, const String &text) const;                 // 0x4891d0
    void ReadText(Message &message, String &text);                              // 0x489260
    bool GetAttributes(wchar_t *text, unsigned int capacity) const;             // 0x489920
    void Write(Message &message) const;                                         // 0x489a70
    bool GetFirstAttribute(wchar_t *name, unsigned int capacity);               // 0x489b20
    void Trace(unsigned int unread) const;                                      // 0x489b60
    bool HasAttribute(const wchar_t *name) const;                               // 0x489ea0
    bool GetAttribute(const wchar_t *name, wchar_t *value, unsigned int capacity) const;    // 0x489ef0
    String GetAttribute(const String &name) const;                              // 0x489f60
    bool GetNextAttribute(wchar_t *name, unsigned int capacity);                // 0x489fc0
    bool operator==(const SessionDescription &other) const;                     // 0x48a190
    bool RemoveAttribute(const wchar_t *name);                                  // 0x48ab50
    SessionDescription &operator=(const SessionDescription &other);             // 0x48ad90
    bool SetAttribute(const wchar_t *name, const wchar_t *value);               // 0x48ae30
    bool SetAttributes(wchar_t *text);                                          // 0x48b050
    bool Read(Message &message);                                                // 0x48b130

private:
    String m_discoveryName;             // +0x00
    String m_sessionUrl;                // +0x04
    String m_product;                   // +0x08
    unsigned int m_sessionID;           // +0x0c
    String m_hostUrl;                   // +0x10
    unsigned int m_productVersion;      // +0x14
    unsigned int m_libraryVersion;      // +0x18
    String m_name;                      // +0x1c
    unsigned int m_sessionType;         // +0x20
    AttributeMap m_attributes;          // +0x24
    void (*m_pJoined)();                // +0x30
    SessionDiscoveryTable *m_pTable;    // +0x34
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_SESSION_DESCRIPTION_H
