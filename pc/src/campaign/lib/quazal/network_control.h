// network_control.h -- the entry of the instance table that has the parts of the network layer
#ifndef CAMPAIGN_QUAZAL_NETWORK_CONTROL_H
#define CAMPAIGN_QUAZAL_NETWORK_CONTROL_H

#include "instance_table.h"

namespace Quazal {

class ObjDupProtocol;
class OperationCallbacks;
class ProtocolRequestBroker;
class ServerProtocol;
class StationManager;
class SystemComponent;
class TransportProtocol;

// The sixth entry of the table. The names are invented.
class NetworkControl : public InstanceControl {
public:
    static NetworkControl *GetCurrent()
    {
        return (NetworkControl *)InstanceTable::GetControl(InstanceControl::INDEX_SESSION_DISCOVERY);
    }

    TransportProtocol *GetTransportProtocol() const { return m_pTransportProtocol; }    // 0x4a7490
    ObjDupProtocol *GetObjDupProtocol() const { return m_pObjDupProtocol; }             // 0x4a75a0
    ServerProtocol *GetServerProtocol() const { return m_pServerProtocol; }             // 0x4a75b0
    ProtocolRequestBroker *GetProtocolBroker() const { return m_pProtocolBroker; }      // 0x4a75c0
    OperationCallbacks *GetOperationCallbacks() const { return m_pOperationCallbacks; }

    // GetJoinComponent -- what the jobs use that let stations in. The name is invented.
    SystemComponent *GetJoinComponent() const { return m_pJoinComponent; }

private:
    TransportProtocol *m_pTransportProtocol;    // +0x14
    unsigned int unk_18;            // +0x18
    StationManager *m_pStationManager;          // +0x1c
    unsigned int unk_20;            // +0x20
    ObjDupProtocol *m_pObjDupProtocol;          // +0x24
    unsigned int unk_28;            // +0x28
    ServerProtocol *m_pServerProtocol;          // +0x2c
    ProtocolRequestBroker *m_pProtocolBroker;   // +0x30
    OperationCallbacks *m_pOperationCallbacks;  // +0x34
    SystemComponent *m_pJoinComponent;          // +0x38
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_NETWORK_CONTROL_H
