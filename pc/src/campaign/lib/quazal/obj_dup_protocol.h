// obj_dup_protocol.h -- the messages that keep the copies of the duplicated objects alike
#ifndef CAMPAIGN_QUAZAL_OBJ_DUP_PROTOCOL_H
#define CAMPAIGN_QUAZAL_OBJ_DUP_PROTOCOL_H

#include "packet_handler.h"
#include "call_register.h"
#include "duplicated_object.h"
#include "end_point.h"
#include "participation_manager.h"
#include "root_object.h"

namespace Quazal {

typedef DORefOf<DuplicatedObject, RootClassNumber> RootRef;

class AuthenticationInfo;
class FetchContext;
class JobJoinSession;
class JobProcessMessage;
class Station;
class TransportProtocol;
class StationIdentification;

// ObjDupProtocol.cpp names the class. The members' names are invented; the names of the messages come from the
// texts of the trace.
class ObjDupProtocol : public PacketHandler {
public:
    enum MessageType {
        JOIN_REQUEST = 0,
        JOIN_RESPONSE = 1,
        UPDATE = 2,
        DELETE_OBJECT = 4,
        ACTION = 5,
        CALL_OUTCOME = 8,
        RMC_CALL = 0xa,
        RMC_RESPONSE = 0xb,
        ROUTE = 0xc,
        FETCH = 0xd,
        BUNDLE = 0xf,
        DO_PROTOCOL = 0x10,
        GET_PARTICIPANTS_REQUEST = 0x14,
        GET_PARTICIPANTS_RESPONSE = 0x15,
        IGNORE_MESSAGE = 0xfe,
        END_OF_STREAM = 0xff
    };

    ObjDupProtocol();                                                                   // 0x4a75d0
    virtual ~ObjDupProtocol();                                                          // slot 0: 0x4a7620
    virtual void Receive(EndPoint *endPoint, Buffer *packet);                           // slot 1: 0x4a93e0
    virtual void OnFault(EndPoint *endPoint, int reason);                               // slot 2: 0x4a7670
    virtual void OnConnected(EndPoint *endPoint);                                       // slot 3: 0x4a76b0
    virtual void OnDisconnected(EndPoint *endPoint);                                    // slot 4: 0x4a76c0

    static ObjDupProtocol *GetInstance();                                               // 0x4a9120

    static void BeginMessage(Message *message, unsigned char type);                     // 0x4a7650: invented name
    unsigned char GetBundleType() const;                                                // 0x4a7a90: invented name
    static void ProcessFault(DOHandle station);                                                 // 0x4b20d0
    static void ListenOnWellKnownPort();                                                // 0x4b26f0: invented name
    bool AddURLs(Station *station);                                                     // 0x4aac20: invented name

    unsigned int GetFlags() const;                                                      // 0x4b78f0: invented name
    bool HasRequiredFlags(unsigned int flags) const;                                    // 0x4b7900: invented name

    // GetCallRegister -- the calls that wait for an answer. The name is invented.
    CallRegister *GetCallRegister() { return &m_callRegister; }

    bool HasWellKnownPort() const;                                                      // 0x4a78e0
    bool HasPort() const;                                                               // 0x4a7900
    bool OpenWellKnownPort();                                                           // 0x4a9140
    bool OpenBackupPort();                                                              // 0x4a9200
    void ClosePorts();                                                                  // 0x4a92a0
    bool MayUseWellKnownPort();                                                         // 0x4a9c10
    bool OpenPort();                                                                    // 0x4a9e10
    TransportProtocol *GetTransportProtocol();                                          // 0x4a9360

    void DeleteMessage(Message *message);                                               // 0x4a8520
    Message *MakeMessage(unsigned char type);                                           // 0x4a84f0
    Message *MakeJoinRequest();                                                         // 0x4a87d0
    Message *MakeJoinResponse(unsigned char answer);                                    // 0x4a88c0
    Message *MakeGetParticipantsRequest();                                              // 0x4a8770
    Message *MakeGetParticipantsResponse();                                             // 0x4a87a0
    Message *MakeUpdate(const DOHandle &handle, const unsigned char &dataSet);          // 0x4a8900
    Message *MakeCall(const DOHandle &handle, const unsigned short &method);            // 0x4a8b80
    Message *MakeReply(CallMethodOperation *operation);                                 // 0x4a8d80
    Message *MakeCreation();                                                            // 0x4a86a0: invented name
    Message *MakeDelete(DOHandle object);                                               // 0x4a8950: invented name
    Message *MakeMethodCall(RMCContext *context);                                       // 0x4a8bd0
    Message *MakeRoute(DOHandle target, const Message &content);                             // 0x4a8dd0
    Message *MakeFetch(FetchContext *context);                                          // 0x4a8f90: invented name
    Message *MakeOutcome(unsigned short callId, ResultCode code);                       // 0x4a9000
    Message *MakeEndOfStream(DOHandle station);                                         // 0x4a9080
    Message *MakeMigration(MigrationContext *context);                                  // 0x4a9af0

    void QueueMessage(Message *message, unsigned int source, EndPoint *endPoint, bool first);       // 0x4a8540
    void QueueEndOfStream(DOHandle station);                                            // 0x4a90c0
    Result Send(EndPoint *endPoint, Message *message, unsigned int flags);              // 0x4a8620
    Result Send(Station *station, Message *message, unsigned int flags);                // 0x4a9460
    void SendParticipants(EndPoint *endPoint, Message *request);                        // 0x4a9510

    String GetTypeName(unsigned int type);                                              // 0x4a7930
    String Describe(Message *message);                                                  // 0x4a7e50
    bool Process(Message *message, bool dispatch, String *text);                        // 0x4a7a50
    bool Process(Message *message, unsigned int type, bool dispatch, String *text);     // 0x4aa4d0
    void Process(JobProcessMessage *job, Message *message);                             // 0x4aa8d0

private:
    bool ReceiveJoinRequest(Message *message, bool dispatch, bool trace, String *text);         // 0x4a95b0
    bool ReceiveJoinResponse(Message *message, bool dispatch, bool trace, String *text);        // 0x4a80c0
    bool ReceiveUpdate(Message *message, bool dispatch, bool trace, String *text);              // 0x4a7730
    bool ReceiveDelete(Message *message, bool dispatch, bool trace, String *text);              // 0x4a9710
    bool ReceiveAction(Message *message, bool dispatch, bool trace, String *text);              // 0x4a8270
    bool ReceiveOutcome(Message *message, bool dispatch, bool trace, String *text);             // 0x4aa1b0
    bool ReceiveMethodCall(Message *message, bool dispatch, bool trace, String *text);          // 0x4a97b0
    bool ReceiveReply(Message *message, bool dispatch, bool trace, String *text);               // 0x4aa110
    bool ReceiveRoute(Message *message, bool dispatch, bool trace, String *text);               // 0x4a98b0
    bool ReceiveFetch(Message *message, bool dispatch, bool trace, String *text);               // 0x4a9f80
    bool ReceiveBundle(Message *message, bool dispatch, bool trace, String *text);              // 0x4aa2e0
    bool ReceiveDOProtocol(Message *message);                                                   // 0x4a86d0
    bool ReceiveGetParticipants(Message *message, bool dispatch, bool trace, String *text);     // 0x4a9ed0
    bool ReceiveParticipants(Message *message, bool dispatch, bool trace, String *text);        // 0x4a7ce0
    bool ReceiveEndOfStream(Message *message, bool dispatch, bool trace, String *text);         // 0x4a8390

    void ProcessJoinRequest(EndPoint *endPoint, AuthenticationInfo *info,
        StationIdentification *identification);                                                 // 0x4a8840
    void ProcessJoinResponse(Message *message, const unsigned char &answer);                    // 0x4a7d90
    void ProcessParticipants(Message *message);                                                 // 0x4a76e0
    void ProcessDelete(DOHandle source, DOHandle object);                                       // 0x4a8990
    void ProcessAction(Message *message, const RootRef &object, const unsigned short &method);    // 0x4a8140
    bool ProcessMethodCall(Message *message, const unsigned short &callId, const DOHandle &caller,
        const unsigned int &flags, const DOHandle &target, const unsigned short &method);       // 0x4a8c60
    void ProcessReply(Message *message, const unsigned short &callId);                          // 0x4a9f40
    void ProcessOutcome(DOHandle source, unsigned short callId, ResultCode code);               // 0x4aa040
    void ProcessRoute(const DOHandle &target, const DOHandle &source, Message *message);        // 0x4a8e30
    void ProcessFetch(const DOHandle &object, const DOHandle &station, const unsigned short &callId);   // 0x4a99c0
    void ProcessEndOfStream(const DOHandle &station);                                           // 0x4a81a0


    bool m_bHasBackupPort;          // +0x04
    bool m_bHasWellKnownPort;       // +0x05
    CallRegister m_callRegister;    // +0x08
    JobJoinSession *m_pJoinJob;     // +0x24
    unsigned int unk_28;            // +0x28
    ParticipationManager m_participants;    // +0x2c
    unsigned int m_context;         // +0x40
    unsigned int m_flags;           // +0x44: 4 for a session whose callbacks hear of a join
    unsigned int m_requiredFlags;   // +0x48: guess, what a station that joins may ask for
    unsigned short m_wellKnownPort; // +0x4c
    unsigned short m_backupPort;    // +0x4e
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_OBJ_DUP_PROTOCOL_H
