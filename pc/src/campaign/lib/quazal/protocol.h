// protocol.h -- the protocols of remote calls and who passes their messages on, from Protocol.cpp and
// ProtocolRequestBroker.cpp
#ifndef CAMPAIGN_QUAZAL_PROTOCOL_H
#define CAMPAIGN_QUAZAL_PROTOCOL_H

#include <map>

#include "call_context.h"
#include "caller_stack.h"
#include "end_point.h"
#include "message.h"
#include "packet_handler.h"
#include "perf_counter.h"
#include "protocol_callbacks.h"
#include "result.h"
#include "system_component.h"

namespace Quazal {

class ProtocolRequestBroker;

// The numbers of the calls. The names are invented.
enum { PROTOCOL_ID_MASK = 0x7f, PROTOCOL_SERVER_BIT = 0x80 };

// A set of remote calls. Its own text gives the name of the class. The other names are invented.
class Protocol : public SystemComponent {
public:
    enum Side {
        SIDE_CLIENT = 0,
        SIDE_SERVER = 1
    };
    enum {
        FLAG_REGISTER = 1,          // enters itself in the broker's list
        FLAG_NO_LOCK = 2            // its calls run beside the jobs
    };

    Protocol(unsigned int flags);                                                       // 0x4dc0d0
    virtual ~Protocol();                                                                // slot 0: 0x4dc1a0
    virtual const wchar_t *GetType() const;                                             // slot 3: 0x4dc140
    virtual bool IsAKindOf(const wchar_t *type) const                                   // slot 4: 0x4dc150
    {
        return type == L"Protocol" || SystemComponent::IsAKindOf(type);
    }
    virtual void Trace() const;                                                         // slot 5: 0x4dc130
    virtual void TraceStatus(int kind);                                                 // slot 6: 0x4dc1e0
    virtual bool BeginInitialization();                                                 // slot 10: 0x4dc240
    virtual bool BeginTermination();                                                    // slot 12: 0x4dc260
    virtual Side GetSide() const = 0;                                                   // slot 18
    virtual void OnDisconnected(EndPoint *endPoint);                                    // slot 19: 0x4dc170
    virtual void OnFault(EndPoint *endPoint, int reason);                               // slot 20: 0x4dc180
    virtual Protocol *CreateCopy();                                                     // slot 21: 0x4dc190

    unsigned char GetId() const { return m_id; }                                        // 0x4bc750
    ProtocolRequestBroker *GetBroker() const { return m_pBroker; }                      // 0x4bc760
    bool IsServer() const { return GetSide() == SIDE_SERVER; }                          // 0x4d7000
    bool IsLocal() const { return m_bLocal; }                                           // 0x4d7010
    void SetId(unsigned char id);                                                       // 0x4dc1b0
    void CopyFlags(const Protocol &other);                                              // 0x4dc1c0
    void SetBroker(ProtocolRequestBroker *broker);                                      // 0x4dc1d0
    bool HasFlags(unsigned int flags) const;                                            // 0x4dc1f0
    void ClearFlags(unsigned int flags);                                                // 0x4dc210
    void SetFlags(unsigned int flags);                                                  // 0x4dc230

    // What stands in the messages.
    static void AppendResult(Message *message, Result result);                          // 0x4dc280
    static void ExtractResult(Message *message, Result *result);                        // 0x4dc2c0
    static unsigned int ExtractCallId(Message *message);                                // 0x4dc330
    static void AppendCallId(Message *message, unsigned int callId);                    // 0x4dc350
    static void AppendProtocolId(Message *message, unsigned char id);                   // 0x4dc360
    static unsigned char ExtractProtocolId(Message *message);                           // 0x4dc370
    static void AppendMethodId(Message *message, unsigned int method);                  // 0x4dc390
    static unsigned int ExtractMethodId(Message *message);                              // 0x4dc3a0

    OperationCallbacks *GetCallbacks() const;                                           // 0x4dc3c0
    EndPoint *GetIncomingEndPoint() const;                                              // 0x4dc3d0
    EndPoint *GetOutgoingEndPoint() const;                                              // 0x4dc3e0
    void SetIncomingEndPoint(EndPoint *endPoint);                                       // 0x4dc3f0
    void SetLocalCaller(unsigned int user, unsigned int station);                       // 0x4dc430
    void SetOutgoingEndPoint(EndPoint *endPoint);                                       // 0x4dc450
    unsigned int GetCallingUser() const;                                                // 0x4dc460
    unsigned int GetCallingStation() const;                                             // 0x4dc470
    unsigned int GetTargetUser() const;                                                 // 0x4dc480
    ProtocolOperation *GetCurrentOperation() const;                                     // 0x4dc490

    static bool BeginRequest(Message *message, CallContext *context);                   // 0x4dc4d0
    static void AppendResponse(Message *message, ProtocolOperation *operation, unsigned int callId,
        const Message *content);                                                        // 0x4dc500
    static CallContext *FindCall(Message *message);                                     // 0x4dc590
    static void BreakOnError(Result result);                                            // 0x4dc5f0

protected:
    unsigned char m_id;                 // +0x18
    EndPoint *m_pOutgoingEndPoint;      // +0x1c
    ProtocolRequestBroker *m_pBroker;   // +0x20
    unsigned int m_flags;               // +0x24
    EndPoint *m_pIncomingEndPoint;      // +0x28
    bool m_bLocal;                      // +0x2c: the caller is in the same program
    unsigned int m_callingUser;         // +0x30: guess
    unsigned int m_callingStation;      // +0x34
};

// The side of a protocol that makes the calls. The names are invented.
class ClientProtocol : public Protocol {
public:
    ClientProtocol(unsigned int flags) : Protocol(flags) {}
    virtual Side GetSide() const { return SIDE_CLIENT; }                                // slot 18
    virtual void ExtractResults(Message *message, CallContext *context) = 0;            // slot 22

    bool CallLocally(CallContext *context, Message *message);                           // 0x4dc600
    void ReceiveResponse(Message *message, EndPoint *endPoint);                         // 0x4dc6f0
    bool SendRequest(CallContext *context, Message *message);                           // 0x4dc7c0
};

// The side of a protocol that answers the calls. Its own text gives the name of the class. The other names are
// invented.
class ServerProtocol : public Protocol {
public:
    ServerProtocol(unsigned int flags);                                                 // 0x4dc930
    virtual ~ServerProtocol();                                                          // slot 0: 0x4dca50
    virtual const wchar_t *GetType() const;                                             // slot 3: 0x4dc9b0
    virtual bool IsAKindOf(const wchar_t *type) const                                   // slot 4: 0x4dc9c0
    {
        return type == L"ServerProtocol" || Protocol::IsAKindOf(type);
    }
    virtual void Trace() const;                                                         // slot 5: 0x4dc9a0
    virtual Side GetSide() const;                                                       // slot 18: 0x4dc9f0
    virtual void Dispatch(Message *request, Message *response, bool *handled, EndPoint *endPoint);
                                                                                        // slot 22: 0x4dca00

    void SetResult(Result result);                                                      // 0x4dc8f0
    void Receive(Message *request, Message *response, bool *handled, EndPoint *endPoint);       // 0x4dca80

private:
    PerfCounter m_calls;                   // +0x38
};

// Hears about the messages before the protocols get them. The names are invented.
class ProtocolListener : public RootObject {
public:
    virtual void unk_slot_0();
    virtual void unk_slot_1();
    virtual bool BeginReceive(EndPoint *endPoint) = 0;                                  // slot 2
    virtual void EndReceive(EndPoint *endPoint) = 0;                                    // slot 3
};

// Passes messages on to the protocols of the program. The file ProtocolRequestBroker.cpp names the class. The
// other names are invented.
class ProtocolRequestBroker : public PacketHandler {
public:
    typedef unsigned int (*CallerQuery)();

    ProtocolRequestBroker(ProtocolRequestBroker *parent);                               // 0x4d8cb0
    virtual ~ProtocolRequestBroker();                                                   // slot 0: 0x4d88f0
    virtual void Receive(EndPoint *endPoint, Buffer *packet);                           // slot 1: 0x4d7a40
    virtual void OnFault(EndPoint *endPoint, int reason);                               // slot 2: 0x4d7d00
    virtual void OnDisconnected(EndPoint *endPoint);                                    // slot 4: 0x4d7c20

    static void SetStationQuery(CallerQuery query) { s_stationQuery = query; }          // 0x4d6fa0
    static void SetUserQuery(CallerQuery query) { s_userQuery = query; }                // 0x4d6fb0
    static unsigned int GetCurrentUser();                                               // 0x4d7060
    static unsigned int GetCurrentStation();                                            // 0x4d7070
    static unsigned char MakeId(unsigned char id, Protocol::Side side);                 // 0x4d7160
    static unsigned int GetNumber(unsigned char id);                                    // 0x4d7170
    static bool IsServerId(unsigned char id);                                           // 0x4d7180
    static unsigned char GetPartnerId(unsigned char id);                                // 0x4d7190
    void AppendId(Message *message, unsigned char id, Protocol::Side side);             // 0x4d75d0

    bool IsRoot() const { return m_pParent == 0; }                                      // 0x4d7050
    ProtocolOperation *GetCurrentOperation()                                            // 0x4d7090
    {
        return (ProtocolOperation *)m_callbacks.GetCurrent();
    }
    OperationCallbacks *GetCallbacks() { return &m_callbacks; }                         // 0x4a7580

    // 0x4d70a0
    void Dispatch(ServerProtocol *protocol, Message *request, Message *response, bool *handled, EndPoint *endPoint);
    // 0x4d7ac0
    Result CallUnlocked(Message *request, ClientProtocol *client, ServerProtocol *server, EndPoint *endPoint);
    // 0x4d7e30
    Result Call(Message *request, ClientProtocol *client, ServerProtocol *server, EndPoint *endPoint);
    void Unregister(Protocol *protocol);                                                // 0x4d84b0
    bool Register(Protocol *protocol);                                                  // 0x4d87d0
    Protocol *Find(unsigned char id);                                                   // 0x4d8940
    bool CopyServers();                                                                 // 0x4d8a30
    // 0x4d8b20
    void Dispatch(unsigned char id, Message *request, Message *response, bool *handled, EndPoint *endPoint);
    void DispatchResponse(unsigned char id, Message *message, EndPoint *endPoint);      // 0x4d8c40
    void Register(Protocol *protocol, unsigned char id);                                // 0x4d8c80
    Protocol *Find(unsigned char id, Protocol::Side side);                              // 0x4d8d50
    void Receive(ProtocolOperation *operation, EndPoint *endPoint, Buffer *packet);     // 0x4d8d90

private:
    typedef std::map<unsigned char, Protocol *, std::less<unsigned char>,
        MemAllocator<std::pair<const unsigned char, Protocol *> > > ProtocolMap;

    ProtocolMap m_protocols;            // +0x04
    EndPoint *m_pEndPoint;              // +0x10: who has sent the current message
    ProtocolListener *m_pListener;      // +0x14
    ProtocolRequestBroker *m_pParent;   // +0x18
    OperationCallbacks m_callbacks;     // +0x1c

    static CallerQuery s_stationQuery;  // 0x1131b270
    static CallerQuery s_userQuery;     // 0x1131b274
    static bool s_bQueriesSet;          // 0x1131b2c4
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_PROTOCOL_H
