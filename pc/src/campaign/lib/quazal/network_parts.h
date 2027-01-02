// network_parts.h -- the parts of the network layer that the jobs for stations and sessions ask for
#ifndef CAMPAIGN_QUAZAL_NETWORK_PARTS_H
#define CAMPAIGN_QUAZAL_NETWORK_PARTS_H

#include "instance_table.h"

namespace Quazal {

class ObjDupProtocol;
class OperationCallbacks;
class ProtocolRequestBroker;
class ServerProtocol;
class StationManager;
class SystemComponent;
class TransportProtocol;

// VIEW: all of NetworkControl, to be joined with network_control.h
// The sixth entry of the table. The names are invented.
class NetworkControl : public InstanceControl {
public:
    static NetworkControl *GetCurrent()
    {
        return (NetworkControl *)InstanceTable::GetControl(InstanceControl::INDEX_SESSION_DISCOVERY);
    }
    TransportProtocol *GetTransportProtocol() const { return m_pTransportProtocol; }
    StationManager *GetStationManager() const { return m_pStationManager; }
    ObjDupProtocol *GetObjDupProtocol() const { return m_pObjDupProtocol; }
    ProtocolRequestBroker *GetProtocolBroker() const { return m_pProtocolBroker; }
    OperationCallbacks *GetOperationCallbacks() const { return m_pOperationCallbacks; }
    SystemComponent *GetJoinComponent() const { return m_pJoinComponent; }
    SystemComponent *GetFaultComponent() const { return m_pFaultComponent; }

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
    SystemComponent *m_pFaultComponent;         // +0x3c
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_NETWORK_PARTS_H
