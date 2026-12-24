// session_description.cpp -- what a session tells about itself to those who look for one, from SessionDescription.cpp
#include <wchar.h>

#include "session_description.h"
#include "text_conversion.h"

namespace Quazal {

// SessionDescription::SetProduct -- names the program that runs the session. The name is invented.
void SessionDescription::SetProduct(const wchar_t *product)
{
    if (product != 0) {
        m_product = product;
    } else {
        m_product = L"";
    }
}

// SessionDescription::SetName -- names the session. The name is invented.
void SessionDescription::SetName(const wchar_t *name)
{
    if (name != 0) {
        m_name = name;
    } else {
        m_name = L"";
    }
}

// SessionDescription::SetHostUrl -- notes the address of the host. The name is invented.
void SessionDescription::SetHostUrl(const wchar_t *hostUrl)
{
    if (hostUrl != 0) {
        m_hostUrl = hostUrl;
    } else {
        m_hostUrl = L"";
    }
}

// SessionDescription::SetDiscoveryName -- notes which way of discovery found the session. The name is invented.
void SessionDescription::SetDiscoveryName(const wchar_t *discoveryName)
{
    if (discoveryName != 0) {
        m_discoveryName = discoveryName;
    } else {
        m_discoveryName = L"";
    }
}

// SessionDescription::SetSessionUrl -- notes the address of the session. The name is invented.
void SessionDescription::SetSessionUrl(const wchar_t *sessionUrl)
{
    if (sessionUrl != 0) {
        m_sessionUrl = sessionUrl;
    } else {
        m_sessionUrl = L"";
    }
}

// SessionDescription::SetVersion -- notes the versions of the program and of the library. The name is invented.
void SessionDescription::SetVersion(unsigned int productVersion, unsigned int libraryVersion)
{
    m_productVersion = productVersion;
    m_libraryVersion = libraryVersion;
}

// SessionDescription::GetProduct -- the program that runs the session. The name is invented.
const wchar_t *SessionDescription::GetProduct() const
{
    return m_product.GetText();
}

// SessionDescription::GetName -- the name of the session. The name is invented.
const wchar_t *SessionDescription::GetName() const
{
    return m_name.GetText();
}

// SessionDescription::GetHostUrl -- the address of the host. The name is invented.
const wchar_t *SessionDescription::GetHostUrl() const
{
    return m_hostUrl.GetText();
}

// SessionDescription::GetProductVersion -- the version of the program. The name is invented.
unsigned int SessionDescription::GetProductVersion() const
{
    return m_productVersion;
}

// SessionDescription::GetLibraryVersion -- the version of the library. The name is invented.
unsigned int SessionDescription::GetLibraryVersion() const
{
    return m_libraryVersion;
}

// SessionDescription::Join -- closes the table and calls back when the table allows it. The name is a guess.
bool SessionDescription::Join()
{
    if (m_pTable->IsJoinAllowed()) {
        m_pTable->Close();
        if (m_pJoined != 0) {
            m_pJoined();
        }
        return true;
    }
    return false;
}

// SessionDescription::WriteText -- appends a text with its length. The name is invented.
void SessionDescription::WriteText(Message &message, const String &text) const
{
    const wchar_t *content = text.GetText();
    if (content != 0) {
        unsigned short length = (unsigned short)text.GetLength();
        message << (unsigned short)(length + 1);
        char *narrow = AllocateArray<char>(length + 1, L"SessionDescription.cpp", 0xf8);
        WideToNarrow(content, narrow, length + 1);
        message.Append(narrow, length + 1);
        ReleaseArray(narrow);
    } else {
        message << (unsigned short)0;
    }
}

// SessionDescription::ReadText -- extracts a text that WriteText has written. The name is invented.
void SessionDescription::ReadText(Message &message, String &text)
{
    unsigned short length;
    if (message.Extract(&length, 1) && length > 0) {
        char *narrow = AllocateArray<char>(length + 1, L"SessionDescription.cpp", 0x10f);
        message.Extract(narrow, length);
        text.Reserve(length + 1);
        NarrowToWide(narrow, text.m_szContent, length);
        ReleaseArray(narrow);
    }
}

// SessionDescription::GetAttributes -- joins all attributes as "name=value|". The name is invented.
bool SessionDescription::GetAttributes(wchar_t *text, unsigned int capacity) const
{
    String joined;
    AttributeMap::const_iterator i = m_attributes.begin();
    while (i != m_attributes.end()) {
        {
            String bar("|");
            String equals("=");
            joined = joined + i->first + equals + i->second + bar;
        }
        ++i;
    }
    wcsncpy(text, joined.GetText(), capacity);
    text[capacity - 1] = 0;
    return true;
}

// SessionDescription::Write -- appends the whole description. The name is invented.
void SessionDescription::Write(Message &message) const
{
    wchar_t attributes[MAXIMUM_ATTRIBUTE_TEXT];
    message << (unsigned char)FORMAT_VERSION;
    WriteText(message, m_product);
    WriteText(message, m_name);
    message << m_productVersion;
    message << m_libraryVersion;
    message << m_sessionID;
    message << m_sessionType;
    WriteText(message, m_discoveryName);
    WriteText(message, m_sessionUrl);
    WriteText(message, m_hostUrl);
    GetAttributes(attributes, MAXIMUM_ATTRIBUTE_TEXT);
    message.AppendString(attributes, MAXIMUM_ATTRIBUTE_TEXT);
}

// SessionDescription::GetFirstAttribute -- starts a walk through the names of the attributes. The name is invented.
bool SessionDescription::GetFirstAttribute(wchar_t *name, unsigned int capacity)
{
    if (name != 0) {
        AttributeMap::iterator i = m_attributes.begin();
        if (i != m_attributes.end()) {
            wcsncpy(name, i->first.GetText(), capacity);
            name[capacity - 1] = 0;
            return true;
        }
    }
    return false;
}

// SessionDescription::Trace -- walks through the attributes without using them in this build. The name is invented.
void SessionDescription::Trace(unsigned int) const
{
    AttributeMap::const_iterator i = m_attributes.begin();
    while (i != m_attributes.end()) {
        const wchar_t *name = i->first.GetText();
        const wchar_t *value = i->second.GetText();
        ++i;
    }
}

// SessionDescription::HasAttribute -- true when an attribute has the name. The name is invented.
bool SessionDescription::HasAttribute(const wchar_t *name) const
{
    if (name == 0) {
        return false;
    }
    String key(name);
    AttributeMap::const_iterator i = m_attributes.find(key);
    return i != m_attributes.end();
}

// SessionDescription::GetAttribute -- copies the value of an attribute. The name is invented.
bool SessionDescription::GetAttribute(const wchar_t *name, wchar_t *value, unsigned int capacity) const
{
    if (name == 0) {
        return false;
    }
    if (value != 0) {
        AttributeMap::const_iterator i = m_attributes.find(name);
        if (i != m_attributes.end()) {
            wcsncpy(value, i->second.GetText(), capacity);
            value[capacity - 1] = 0;
            return true;
        }
    }
    return false;
}

// SessionDescription::GetAttribute -- the value of an attribute, or an empty text. The name is invented.
String SessionDescription::GetAttribute(const String &name) const
{
    wchar_t value[MAXIMUM_ATTRIBUTE_TEXT];
    if (GetAttribute(name.GetText(), value, MAXIMUM_ATTRIBUTE_TEXT)) {
        return String(value);
    }
    return String(L"");
}

// SessionDescription::GetNextAttribute -- replaces a name by the name of the attribute behind it. Invented name.
bool SessionDescription::GetNextAttribute(wchar_t *name, unsigned int capacity)
{
    if (name != 0) {
        AttributeMap::iterator i = m_attributes.find(name);
        if (i != m_attributes.end()) {
            ++i;
        }
        if (i != m_attributes.end()) {
            wcsncpy(name, i->first.GetText(), capacity);
            name[capacity - 1] = 0;
            return true;
        }
    }
    return false;
}

// SessionDescription::operator== -- compares everything but the table. SessionDescription.cpp names the class.
bool SessionDescription::operator==(const SessionDescription &other) const
{
    if (m_product != other.m_product) {
        return false;
    }
    if (m_name != other.m_name) {
        return false;
    }
    if (m_hostUrl != other.m_hostUrl) {
        return false;
    }
    if (m_productVersion != other.m_productVersion) {
        return false;
    }
    if (m_libraryVersion != other.m_libraryVersion) {
        return false;
    }
    if (m_sessionID != other.m_sessionID) {
        return false;
    }
    if (m_sessionType != other.m_sessionType) {
        return false;
    }
    if (m_discoveryName != other.m_discoveryName) {
        return false;
    }
    if (m_sessionUrl != other.m_sessionUrl) {
        return false;
    }
    if (m_attributes != other.m_attributes) {
        return false;
    }
    return true;
}

// SessionDescription::RemoveAttribute -- removes an attribute when there is one. The name is invented.
bool SessionDescription::RemoveAttribute(const wchar_t *name)
{
    if (name != 0 && HasAttribute(name)) {
        String key(name);
        m_attributes.erase(key);
        return true;
    }
    return false;
}

// SessionDescription::~SessionDescription -- removes the attributes one by one. SessionDescription.cpp names the class.
SessionDescription::~SessionDescription()
{
    while (!m_attributes.empty()) {
        m_attributes.erase(m_attributes.begin());
    }
}

// SessionDescription::operator= -- copies everything. SessionDescription.cpp names the class.
SessionDescription &SessionDescription::operator=(const SessionDescription &other)
{
    m_product = other.m_product;
    m_name = other.m_name;
    m_hostUrl = other.m_hostUrl;
    m_productVersion = other.m_productVersion;
    m_libraryVersion = other.m_libraryVersion;
    m_sessionID = other.m_sessionID;
    m_sessionType = other.m_sessionType;
    m_discoveryName = other.m_discoveryName;
    m_sessionUrl = other.m_sessionUrl;
    m_attributes = other.m_attributes;
    m_pJoined = other.m_pJoined;
    m_pTable = other.m_pTable;
    return *this;
}

// SessionDescription::SetAttribute -- sets an attribute unless its text would break the joined form. Invented name.
bool SessionDescription::SetAttribute(const wchar_t *name, const wchar_t *value)
{
    if (name == 0) {
        return false;
    }
    if (value == 0) {
        return false;
    }
    bool valid = true;
    const wchar_t *character;
    for (character = name; valid && *character != 0; character++) {
        if (*character == L'=') {
            valid = false;
        }
    }
    for (character = value; valid && *character != 0; character++) {
        if (*character == L'|') {
            valid = false;
        }
    }
    if (wcslen(name) > MAXIMUM_TEXT) {
        valid = false;
    }
    if (wcslen(value) > MAXIMUM_TEXT) {
        valid = false;
    }
    if (valid) {
        String key(name);
        m_attributes[key] = value;
        return true;
    }
    return false;
}

// SessionDescription::SessionDescription -- describes nothing yet. SessionDescription.cpp names the class.
SessionDescription::SessionDescription()
{
    m_productVersion = 0;
    m_libraryVersion = 0;
    m_sessionID = 0;
    m_sessionType = 0;
    m_pJoined = 0;
    m_pTable = 0;
}

// SessionDescription::SessionDescription -- copies a description. SessionDescription.cpp names the class.
SessionDescription::SessionDescription(const SessionDescription &other)
{
    m_product = other.m_product;
    m_name = other.m_name;
    m_hostUrl = other.m_hostUrl;
    m_productVersion = other.m_productVersion;
    m_libraryVersion = other.m_libraryVersion;
    m_sessionID = other.m_sessionID;
    m_sessionType = other.m_sessionType;
    m_discoveryName = other.m_discoveryName;
    m_sessionUrl = other.m_sessionUrl;
    m_attributes = other.m_attributes;
    m_pJoined = other.m_pJoined;
    m_pTable = other.m_pTable;
}

// SessionDescription::SetAttributes -- takes attributes that GetAttributes has joined. The name is invented.
bool SessionDescription::SetAttributes(wchar_t *text)
{
    wchar_t name[0x100];
    wchar_t value[0x100];
    m_attributes.clear();
    wchar_t *end = text + wcslen(text);
    wchar_t *start = text;
    while (start < end) {
        wchar_t *position = start;
        while (*position != L'=') {
            position++;
        }
        *position = 0;
        wcscpy(name, start);
        *position = L'=';
        position++;
        wchar_t *valueEnd = position;
        while (*valueEnd != L'|') {
            valueEnd++;
        }
        *valueEnd = 0;
        wcscpy(value, position);
        *valueEnd = L'|';
        SetAttribute(name, value);
        start = valueEnd + 1;
    }
    return true;
}

// SessionDescription::Read -- extracts what Write has written. The name is invented.
bool SessionDescription::Read(Message &message)
{
    wchar_t attributes[MAXIMUM_ATTRIBUTE_TEXT];
    unsigned char formatVersion;
    message >> formatVersion;
    if (formatVersion != FORMAT_VERSION) {
        return false;
    }
    ReadText(message, m_product);
    ReadText(message, m_name);
    message >> m_productVersion;
    message >> m_libraryVersion;
    message >> m_sessionID;
    message >> m_sessionType;
    ReadText(message, m_discoveryName);
    ReadText(message, m_sessionUrl);
    ReadText(message, m_hostUrl);
    message.ExtractString(attributes, MAXIMUM_ATTRIBUTE_TEXT);
    SetAttributes(attributes);
    return true;
}

} // namespace Quazal
