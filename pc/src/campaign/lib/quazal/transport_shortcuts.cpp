// transport_shortcuts.cpp -- asks the transport of an address for a connection
#include "station_address.h"

namespace Quazal {

// VIEW: part of Transport, to be joined with root_transport.h. The names are invented.
class StationTransport {
public:
    virtual void unk_slot_0();
    virtual void unk_slot_1();
    virtual void unk_slot_2();
    virtual void unk_slot_3();
    virtual void unk_slot_4();
    virtual void unk_slot_5();
    virtual EndPoint *FindIncomingEndPoint(unsigned int station);                       // slot 6
    virtual EndPoint *CreateEndPoint(StationURL *url);                                  // slot 7
};

// VIEW: part of TransportProtocol, to be joined with transport_protocol.h. The names are invented.
class TransportDirectory {
public:
    static TransportDirectory *GetCurrent();                                            // 0x4a9360
    EndPoint *FindIncomingEndPoint(unsigned int station);                               // 0x4b9f30
    EndPoint *CreateEndPoint(StationURL *url);                                          // 0x4b9f50

    StationTransport *FindTransport(StationURL *url);                                   // 0x49cf10
    StationTransport *FindTransport(const wchar_t *scheme);                             // 0x49cf20
};

// TransportDirectory::FindIncomingEndPoint -- the connection that a station has opened to this one, or 0. The name is
// invented.
EndPoint *TransportDirectory::FindIncomingEndPoint(unsigned int station)
{
    return GetCurrent()->FindTransport(L"prudp")->FindIncomingEndPoint(station);
}

// TransportDirectory::CreateEndPoint -- a connection to the address, still closed, or 0. The name is invented.
EndPoint *TransportDirectory::CreateEndPoint(StationURL *url)
{
    StationTransport *transport = GetCurrent()->FindTransport(url);
    if (transport == 0) {
        return 0;
    }
    return transport->CreateEndPoint(url);
}

} // namespace Quazal
