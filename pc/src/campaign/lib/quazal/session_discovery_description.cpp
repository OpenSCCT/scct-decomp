// session_discovery_description.cpp -- what stations outside the session can read of it
#include <wchar.h>

#include "object_operation.h"
#include "session_definition.h"

namespace Quazal {

// VIEW: the texts of SessionDescription, to be joined with session_description.h
class CurrentSessionDescription {
public:
    static CurrentSessionDescription *Get();                                            // 0x481890: invented name

    const wchar_t *GetDiscoveryName() const { return m_discoveryName; }
    const wchar_t *GetSessionUrl() const { return m_sessionUrl; }
    bool GetAttributes(wchar_t *text, unsigned int capacity) const;                     // 0x489920
    bool SetAttributes(wchar_t *text);                                                  // 0x48b050
    void SetDiscoveryName(const wchar_t *discoveryName);                                // 0x488c30
    void SetSessionUrl(const wchar_t *sessionUrl);                                      // 0x488c50

private:
    const wchar_t *m_discoveryName;             // +0x00
    const wchar_t *m_sessionUrl;                // +0x04
};

// VIEW: the other functions of SessionDiscoveryDescription, to be joined with session_definition.h
class SessionDiscoveryDescriptionCalls : public SessionDiscoveryDescription {
public:
    void Clear();                                                                       // 0x4b4c40
    void Take();                                                                        // 0x4b4ca0
    void Publish();                                                                     // 0x4b4cf0
};

// SessionDiscoveryDescription::Clear -- empties the texts. The name is invented.
void SessionDiscoveryDescriptionCalls::Clear()
{
    m_attributes[0] = 0;
    m_unk800[0] = 0;
    m_unk900[0] = 0;
}

// SessionDiscoveryDescription::Take -- copies the texts of this station. The name is invented.
void SessionDiscoveryDescriptionCalls::Take()
{
    wcscpy(m_unk900, CurrentSessionDescription::Get()->GetDiscoveryName());
    wcscpy(m_unk800, CurrentSessionDescription::Get()->GetSessionUrl());
    CurrentSessionDescription::Get()->GetAttributes(m_attributes, 0x400);
}

// SessionDiscoveryDescription::Publish -- gives the texts to this station. The name is invented.
void SessionDiscoveryDescriptionCalls::Publish()
{
    CurrentSessionDescription::Get()->SetAttributes(m_attributes);
    CurrentSessionDescription::Get()->SetDiscoveryName(m_unk900);
    CurrentSessionDescription::Get()->SetSessionUrl(m_unk800);
}

// SessionDiscoveryDescription::AfterOperation -- takes texts over that have come from another station. The name is
// invented.
void SessionDiscoveryDescription::AfterOperation(Operation *operation)
{
    if (operation->GetKind() == Operation::KIND_UPDATE_DATA_SET
        || operation->GetKind() == Operation::KIND_ADD_TO_STORE) {
        CurrentSessionDescription::Get()->SetAttributes(m_attributes);
        CurrentSessionDescription::Get()->SetDiscoveryName(m_unk900);
        CurrentSessionDescription::Get()->SetSessionUrl(m_unk800);
    }
}

} // namespace Quazal
