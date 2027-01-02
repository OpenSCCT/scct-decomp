// transport_parts.h -- the parts of the transport layer that connect two stations
#ifndef CAMPAIGN_QUAZAL_TRANSPORT_PARTS_H
#define CAMPAIGN_QUAZAL_TRANSPORT_PARTS_H

#include <map>

#include "buffer.h"
#include "instance_table.h"
#include "list.h"
#include "result.h"
#include "system_component.h"

namespace Quazal {

class ConnectionManager;
class EndPoint;
class Protocol;
class StationURL;

// VIEW: part of Transport, to be joined with root_transport.h
// What sends and receives packets. The names are invented.
class Transport : public RootObject {
public:
    virtual ~Transport();                                                   // slot 0
    virtual void unk_slot_1();
    virtual void unk_slot_2();
    virtual bool Supports(StationURL *url);                                 // slot 3
    virtual void unk_slot_4();
    virtual void OnEndPointUnused(EndPoint *endPoint);                      // slot 5
    virtual bool Close(unsigned short port);                                // slot 6
    virtual EndPoint *CreateEndPoint(StationURL *url);                      // slot 7
    virtual void unk_slot_8();
    virtual void unk_slot_9();
    virtual void unk_slot_10();
    virtual void unk_slot_11();
    virtual void unk_slot_12();
    virtual void unk_slot_13();
    virtual void unk_slot_14();
    virtual Result SetConnectionManager(ConnectionManager *manager);        // slot 15
};

// VIEW: all of StationURL, to be joined with station_url.h
// StationURL.cpp names the class. The members' names are invented.
class StationURL : public RootObject {
public:
    StationURL();                                                                       // 0x492680
    StationURL(const wchar_t *text);                                                    // 0x4914e0
    StationURL(const StationURL &other);                                                // 0x4915f0
    ~StationURL();                                                                      // 0x491520

    const wchar_t *GetText();                                                           // 0x490e60
    void Trace(unsigned int kinds);                                                     // 0x491080
    // The values of the parameters of these names.
    unsigned short GetPort();                                                           // 0x492210
    int GetSID();                                                                       // 0x492230
    int GetCID();                                                                       // 0x492250
    int GetType();                                                                      // 0x492270
    void SetPort(unsigned short port);                                                  // 0x4928c0

    // IsPublic, IsTranslated -- the two bits of the type. The names are guesses.
    bool IsPublic() { return (GetType() & 1) == 1; }                                    // 0x4e9c00
    bool IsTranslated() { return (GetType() & 2) == 2; }

private:
    unsigned int unk_00;            // +0x00
};

// VIEW: the whole of EndPoint, to be joined with end_point.h and message.h
// What stands for another station in the transport layer. The names are invented.
class EndPoint {
public:
    // What the owner of a callback gets back.
    struct CallbackData {
        CallbackData(void *pointer) : m_pointer(pointer) {}

        void *m_pointer;
    };
    typedef void (*Callback)(EndPoint *endPoint, Result result, CallbackData &data);

    EndPoint(Transport *transport, StationURL url);                                     // 0x4d2700

    virtual void OnUnused();                                                // slot 0: 0x4d28e0
    virtual bool IsDisconnected() = 0;                                      // slot 1
    virtual bool IsConnecting() = 0;                                        // slot 2
    virtual bool IsDisconnecting() = 0;                                     // slot 3
    virtual bool HasFailed() = 0;                                           // slot 4
    virtual bool IsConnected() = 0;                                         // slot 5
    virtual bool IsOpen() = 0;                                              // slot 6
    virtual bool IsClosed() = 0;                                            // slot 7
    virtual void Open() = 0;                                                // slot 8
    virtual void Close() = 0;                                               // slot 9
    virtual int GetState() = 0;                                             // slot 10
    virtual Result SetProtocol(Protocol *protocol);                         // slot 11: 0x4d2810
    virtual Protocol *GetProtocol();                                        // slot 12: 0x4d2860
    virtual void Trace(unsigned int kinds);                                 // slot 13: 0x4d2800
    virtual bool SetOption(int option, unsigned int value) = 0;             // slot 14
    virtual unsigned int GetOption(int option) = 0;                         // slot 15
    virtual StationURL *GetURL();                                           // slot 16: 0x4d2750
    virtual int GetRoundTripTime() = 0;                                     // slot 17
    virtual int GetLossRate() = 0;                                          // slot 18
    // Connect, Disconnect -- the callback hears the result.
    virtual Result Connect(Buffer *data, Buffer *answer, Callback callback, const CallbackData &callbackData,
        unsigned int milliseconds) = 0;                                     // slot 19
    virtual Result Disconnect(Callback callback, const CallbackData &callbackData, unsigned int milliseconds) = 0;  // slot 20
    virtual Result DoSend(Buffer *packet, unsigned int flags) = 0;          // slot 21

    void AddReference();                                                                // 0x4d2770
    void ReleaseReference();                                                            // 0x4d28f0

    void SetContext(unsigned int context) { m_context = context; }

protected:
    Transport *m_pTransport;        // +0x04
    StationURL m_url;               // +0x08
    Protocol *m_pProtocol;          // +0x0c
    unsigned int unk_10;            // +0x10
    unsigned int m_context;         // +0x14: guess
    unsigned int unk_18;            // +0x18
    unsigned int m_useCount;        // +0x1c
};

// VIEW: part of RootTransport, to be joined with root_transport.h
// Finds out how a station behind an address translation can be reached. The name is a guess.
class AddressTranslation {
public:
    virtual ~AddressTranslation();
    virtual void Prepare(StationURL *url);                                  // slot 1
    virtual bool GetCurrentURL(StationURL *url, StationURL *current);       // slot 2
};

// RootTransport.cpp names the class. The members' names are invented.
class RootTransport : public RootObject {
public:
    static RootTransport *GetInstance()
    {
        return (RootTransport *)InstanceTable::GetInstance(InstanceControl::INDEX_ROOT_TRANSPORT);
    }

    AddressTranslation *GetTranslation();                                               // 0x49b230
    void SortURLs(List<StationURL> *urls);                                              // 0x49baf0
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_TRANSPORT_PARTS_H
