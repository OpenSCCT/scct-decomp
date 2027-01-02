// transport_statistics.h -- the counters of the transport of the current context
#ifndef CAMPAIGN_QUAZAL_TRANSPORT_STATISTICS_H
#define CAMPAIGN_QUAZAL_TRANSPORT_STATISTICS_H

#include "instance_table.h"
#include "root_object.h"

namespace Quazal {

class TransportCounters;

// What an IP header and an UDP header take, in bits. The name is invented.
enum { HEADER_BITS = 28 * 8 };

// VIEW: part of Transport, to be joined with root_transport.h
// The names of the class and of its members are invented.
class CountingTransport : public RootObject {
public:
    unsigned char unk_00[0x14];     // +0x00
    TransportCounters *m_pCounters; // +0x14
};

// VIEW: part of RootTransport, to be joined with root_transport.h
// The names of the class and of its members are invented.
class TransportStatistics : public RootObject {
public:
    static TransportStatistics *GetInstance()
    {
        InstanceControl *control = InstanceTable::GetControl(InstanceControl::INDEX_ROOT_TRANSPORT);
        if (control == 0) {
            return 0;
        }
        return (TransportStatistics *)control->GetInstance();
    }
    static CountingTransport *GetTransport()
    {
        TransportStatistics *root = GetInstance();
        if (root == 0) {
            return 0;
        }
        return root->m_pTransport;
    }
    static TransportCounters *GetCounters() { return GetTransport()->m_pCounters; }

private:
    unsigned char unk_00[0x34];     // +0x00
    CountingTransport *m_pTransport;        // +0x34
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_TRANSPORT_STATISTICS_H
