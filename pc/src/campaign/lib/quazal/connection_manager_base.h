// connection_manager_base.h -- opens and closes connections to other stations, from ConnectionManager.cpp
#ifndef CAMPAIGN_QUAZAL_CONNECTION_MANAGER_BASE_H
#define CAMPAIGN_QUAZAL_CONNECTION_MANAGER_BASE_H

#include "call_context.h"
#include "net_time.h"
#include "transport_parts.h"

namespace Quazal {

// A part of the library that has a state and nothing else. Its own text gives the name.
class ComponentState : public SystemComponent {
public:
    ComponentState(const String &name) : SystemComponent(name) {}
    virtual const wchar_t *GetType() const;                                             // slot 3: 0x4c3e30
    virtual bool IsAKindOf(const wchar_t *type) const;                                  // slot 4: 0x4c3e40
    virtual void Trace() const;                                                         // slot 5: 0x4c3e20
};

// The transports that a manager may use. The names are invented.
class TransportList : public RootObject {
public:
    TransportList();                                                                    // 0x4cd730
    virtual ~TransportList();                                                           // 0x4cd690

    Transport *Find(StationURL *url);                                                   // 0x4cd510
    void Add(Transport *transport, bool own);                                           // 0x4cd890

private:
    unsigned int unk_04[3];         // +0x04
};

// Hears what happens to the connections. The names are invented.
class ConnectionObserver : public RootObject {
public:
    ConnectionObserver();                                                               // 0x4e9b70
    virtual ~ConnectionObserver();                                                      // slot 0: 0x4e9b80
    virtual void unk_slot_1(int, int, int);                                            // slot 1: 0x4e9b90
    virtual void unk_slot_2(int, int, int);                                            // slot 2: 0x4e9ba0
    virtual void unk_slot_3(int, int);                                                 // slot 3: 0x4e9bb0
    virtual bool OnConnectionRequest(int, int, Buffer *, EndPoint *);  // slot 4: 0x4e9bc0
};

// ConnectionManager.cpp names the class. The members' names are invented.
class ConnectionManager : public ConnectionObserver {
public:
    // What the program gives to the filter.
    struct FilterData {
        FilterData() : m_pointer(0) {}

        void *m_pointer;
    };
    typedef bool (*RequestFilter)(FilterData &data, Buffer *request, Buffer *answer, EndPoint *endPoint);

    ConnectionManager(Protocol *protocol);                                              // 0x4dac10
    virtual ~ConnectionManager();                                                       // slot 0: 0x4dac90
    virtual bool OnConnectionRequest(int, int, Buffer *request, EndPoint *endPoint);    // slot 4: 0x4dae10
    virtual bool AcceptRequest(int, int, Buffer *request, EndPoint *endPoint);          // slot 5: 0x4dada0

    void Terminate();                                                                   // 0x4dacc0
    bool IsTerminated();                                                                // 0x4dacd0
    bool IsTerminating();                                                               // 0x4dace0
    void AddTransport(Transport *transport, bool own);                                  // 0x4dad00
    void SetRequestFilter(RequestFilter filter, FilterData data);                       // 0x4dad30
    EndPoint *Open(StationURL *url);                                                    // 0x4dad50
    bool Connect(CallContext *context, Buffer *data, Buffer *answer, const List<StationURL> &urls,
        EndPoint **result, int milliseconds);                                           // 0x4daec0
    bool Disconnect(CallContext *context, EndPoint *endPoint);                          // 0x4db0c0
    bool Disconnect(EndPoint *endPoint);                                                // 0x4db190

    SystemComponent *GetComponent() { return &m_component; }                            // 0x4e9c10
    // Start -- lets other stations connect. The name is invented.
    void Start();                                                                       // 0x4db9c0

protected:
    unsigned int m_context;         // +0x04
    ComponentState m_component;     // +0x08

private:
    static void OnDisconnected(EndPoint *endPoint, Result result, EndPoint::CallbackData &data);    // 0x4dafe0

    RequestFilter m_filter;         // +0x20
    FilterData m_filterData;        // +0x24
    bool m_bStarted;                // +0x28
    Protocol *m_pProtocol;          // +0x2c
    TransportList m_transports;     // +0x30
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_CONNECTION_MANAGER_BASE_H
