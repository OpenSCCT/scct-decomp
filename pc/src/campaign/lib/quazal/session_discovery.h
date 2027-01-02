// session_discovery.h -- ways to find sessions and the table that keeps them, from SessionDiscoveryTable.cpp
// The class of session_discovery_table.h stays out: its guard is set here.
#ifndef CAMPAIGN_QUAZAL_SESSION_DISCOVERY_H
#define CAMPAIGN_QUAZAL_SESSION_DISCOVERY_H

#define CAMPAIGN_QUAZAL_SESSION_DISCOVERY_TABLE_H
namespace Quazal {
class SessionDiscoveryTable;
class EndPoint;
class StationURL;
}

#include "call_context.h"
#include "critical_section.h"
#include "list.h"
#include "session_description.h"

namespace Quazal {

#pragma pack(push, 4)

// One way to find sessions, for example in the local network. The names are invented.
class SessionDiscovery : public RootObject {
public:
    SessionDiscovery();                                                                 // 0x4dbe40
    virtual ~SessionDiscovery();                                                        // slot 0
    virtual const wchar_t *GetName() = 0;                                               // slot 1
    virtual void BeginSearch() = 0;                                                     // slot 2
    virtual void EndSearch() = 0;                                                       // slot 3
    virtual void Leave(SessionDescription *description) = 0;                            // slot 4
    virtual void Publish(SessionDescription *description) = 0;                          // slot 5
    virtual void Update(SessionDescription *description) = 0;                           // slot 6
    virtual void Shutdown() = 0;                                                        // slot 7
    virtual bool Answer(EndPoint *endPoint, Buffer *packet, StationURL *sender) = 0;    // slot 8
    virtual bool IsBehindNAT(unsigned int sessionType) = 0;                             // slot 9

    void unk_4dbe80(unsigned int value);                                                // 0x4dbe80
    void SetTable(SessionDiscoveryTable *table);                                        // 0x4dbe90
    SessionDescription *GetDescription();                                               // 0x4dbea0
    void Report(const SessionDescription &description);                                 // 0x4dbeb0

protected:
    unsigned int unk_04;                    // +0x04
    unsigned int unk_08;                    // +0x08
    SessionDiscoveryTable *m_pTable;        // +0x0c
};

// VIEW: members of SessionDescription, to be joined with session_description.h. The names are invented.
class SessionDescriptionParts : public RootObject {
public:
    const wchar_t *GetDiscoveryName() const { return m_discoveryName; }
    unsigned int GetSessionType() const { return m_sessionType; }
    void SetTable(SessionDiscoveryTable *table) { m_pTable = table; }

    static SessionDescriptionParts *Of(SessionDescription *description)
    {
        return (SessionDescriptionParts *)description;
    }

private:
    const wchar_t *m_discoveryName;         // +0x00
    unsigned int unk_04[7];
    unsigned int m_sessionType;             // +0x20
    unsigned int unk_24[4];
    SessionDiscoveryTable *m_pTable;        // +0x34
};

// VIEW: all of SessionDiscoveryTable, to be joined with session_discovery_table.h
// SessionDiscoveryTable.cpp names the class. The members' names are invented.
class SessionDiscoveryTable : public RootObject {
public:
    typedef bool (*Filter)(const SessionDescription &description);

    SessionDiscoveryTable();                                                            // 0x4b7250
    ~SessionDiscoveryTable();                                                           // 0x4b6e10

    bool IsJoinAllowed() const { return m_bJoinAllowed; }

    bool SetCurrent(SessionDiscovery *discovery);                                       // 0x4b6400
    void SetResults(List<SessionDescription> *results, Filter filter);                  // 0x4b6430
    void ClearResults();                                                                // 0x4b6470
    void CancelSearch(unsigned int callId);                                             // 0x4b64b0
    void Publish();                                                                     // 0x4b64f0
    void Update();                                                                      // 0x4b6540
    SessionDiscovery *Find(const wchar_t *name);                                        // 0x4b6bd0
    bool IsBehindNAT(SessionDescription *description);                                  // 0x4b6c40
    void Answer(EndPoint *endPoint, Buffer *packet, StationURL *sender);                // 0x4b6cd0
    bool Select(const wchar_t *name);                                                   // 0x4b6e70
    bool Remove(SessionDiscovery *discovery);                                           // 0x4b6ee0
    void CompleteSearch(unsigned int callId);                                           // 0x4b6f20
    void Close();                                                                       // 0x4b6fe0
    bool Search(CallContext *call, List<SessionDescription> *results, Filter filter,
        unsigned int milliseconds);                                                     // 0x4b7070
    bool Add(SessionDiscovery *discovery, bool select);                                 // 0x4b74c0
    void OnSessionFound(const SessionDescription &description);                         // 0x4b7560

private:
    CriticalSection m_lock;                     // +0x00
    List<SessionDiscovery *> m_discoveries;     // +0x04
    SessionDiscovery *m_pCurrent;               // +0x14
    unsigned int unk_18;                        // +0x18
    CriticalSection m_resultLock;               // +0x1c
    List<SessionDescription> *m_pResults;       // +0x20
    Filter m_filter;                            // +0x24
    SessionDescription m_description;           // +0x28: of the session that this program offers
    bool m_bJoinAllowed;                        // +0x60
};

#pragma pack(pop)

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_SESSION_DISCOVERY_H
