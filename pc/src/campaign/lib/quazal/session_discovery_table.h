// session_discovery_table.h -- the sessions that were found on the network, from SessionDiscoveryTable.cpp
#ifndef CAMPAIGN_QUAZAL_SESSION_DISCOVERY_TABLE_H
#define CAMPAIGN_QUAZAL_SESSION_DISCOVERY_TABLE_H

namespace Quazal {

// SessionDiscoveryTable.cpp names the class; its members' names are invented.
class SessionDiscoveryTable {
public:
    bool IsJoinAllowed() const { return m_bJoinAllowed; }
    void Close();                   // 0x4b6fe0

private:
    unsigned char unk_00[0x60];     // +0x00
    bool m_bJoinAllowed;            // +0x60
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_SESSION_DISCOVERY_TABLE_H
