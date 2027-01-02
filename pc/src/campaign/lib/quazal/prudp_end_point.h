// prudp_end_point.h -- the other end of a connection of the reliable transport, from PRUDPEndPoint.cpp
#ifndef CAMPAIGN_QUAZAL_PRUDP_END_POINT_H
#define CAMPAIGN_QUAZAL_PRUDP_END_POINT_H

#include "station_url_class.h"

#include "clock.h"
#include "packet.h"
#include "packet_window.h"
#include "pending_request.h"
#include "performance_profile.h"
#include "resend_timeout.h"
#include "round_trip_times.h"
#include "stream_settings.h"
#include "timeout_queue.h"
#include "transport_counters.h"

namespace Quazal {

class PRUDPEndPoint;

// Results of a connection, beside those of result_class.h. The names are invented.
#define RESULT_WRONG_STATE ((ResultCode)0x80050002)
#define RESULT_CONNECTION_FAILED ((ResultCode)0x80050007)
#define RESULT_CONNECTION_TIMEOUT ((ResultCode)0x80050008)
#define RESULT_CONNECTION_REPLACED ((ResultCode)0x80050009)

// What one packet may hold. The names are invented.
class PacketLimits {
public:
    unsigned int GetMaximumPacketSize() const { return m_maximumPacketSize; }

private:
    unsigned int unk_00[2];         // +0x00
    unsigned int m_maximumPacketSize;       // +0x08
};

// TransportSignatureGenerator.cpp names the class. The name of its member is invented.
class TransportSignatureGenerator {
public:
    unsigned int Generate(unsigned int address, unsigned short port);                       // 0x4e9300

private:
    unsigned int unk_00;            // +0x00
};

// VIEW: part of PRUDPTransport, to be joined with root_transport.h
// A text names the class. The names of its members are invented.
class PRUDPTransport : public RootObject {
public:
    virtual ~PRUDPTransport();                                              // slot 0
    virtual void unk_slot_1();
    virtual void unk_slot_2();
    virtual void unk_slot_3();
    virtual void unk_slot_4();
    virtual void unk_slot_5();
    virtual void unk_slot_6();
    virtual void unk_slot_7();
    virtual void unk_slot_8();
    virtual void unk_slot_9();
    virtual void unk_slot_10();
    virtual void unk_slot_11();
    virtual void unk_slot_12();
    virtual void unk_slot_13();
    virtual void unk_slot_14();
    virtual void unk_slot_15();
    virtual void unk_slot_16();
    virtual void unk_slot_17();
    virtual void unk_slot_18();
    virtual void unk_slot_19();
    virtual void unk_slot_20();
    virtual void unk_slot_21();
    virtual void unk_slot_22();
    virtual void unk_slot_23();
    virtual void unk_slot_24();
    virtual void unk_slot_25();
    virtual void unk_slot_26();
    virtual void unk_slot_27();
    virtual void unk_slot_28();
    virtual PacketLimits *GetLimits();                                      // slot 29

    TimeoutQueue *GetTimeoutQueue();                                                        // 0x4ce7f0
    StreamSettings *GetSettings();                                                          // 0x4ce800
    void Send(unsigned short port, unsigned char stream, PacketOut *packet);                // 0x4cf5d0
    void RemoveEndPoint(PRUDPEndPoint *endPoint);                                           // 0x4d0a20
    TransportCounters *GetCounters();                                                       // 0x4d9f30
    TransportSignatureGenerator &GetSignatures() { return m_signatures; }                   // 0x4e7590

private:
    unsigned char unk_04[0xa8];     // +0x04
    TransportSignatureGenerator m_signatures;       // +0xac
};

// Hears what happens to the connection. The names are invented.
class EndPointHandler {
public:
    virtual void unk_slot_0();
    virtual void OnData(EndPoint *endPoint, Buffer *data);                  // slot 1
    virtual void OnFault(EndPoint *endPoint, int reason);                   // slot 2
    virtual void unk_slot_3();
    virtual void OnClosed(EndPoint *endPoint);                              // slot 4
};

#pragma pack(push, 4)

// VIEW: the whole of EndPoint, to be joined with end_point.h
// What stands for another station in the transport layer. The names are invented.
class EndPoint {
public:
    EndPoint(PRUDPTransport *transport, const StationURL &url);                             // 0x4d2700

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
    virtual Result SetHandler(EndPointHandler *handler);                    // slot 11: 0x4d2810
    virtual EndPointHandler *unk_slot_12();                                 // slot 12: 0x4d2860
    virtual void Trace(unsigned int kinds);                                 // slot 13: 0x4d2800
    virtual bool SetOption(int option, const unsigned int *value) = 0;      // slot 14
    virtual bool GetOption(int option, unsigned int *value) = 0;            // slot 15
    virtual StationURL *GetURL();                                           // slot 16: 0x4d2750
    virtual int GetRoundTripTime() = 0;                                     // slot 17
    virtual unsigned int GetAverageRoundTripTime() = 0;                     // slot 18
    // Connect, Disconnect -- the callback hears the result.
    virtual Result Connect(Buffer *data, Buffer *answer, PendingRequest::Callback callback,
        const CallbackData &callbackData, unsigned int milliseconds) = 0;   // slot 19
    virtual Result Disconnect(PendingRequest::Callback callback, const CallbackData &callbackData,
        unsigned int milliseconds) = 0;                                     // slot 20
    virtual Result DoSend(Buffer *payload, unsigned int flags) = 0;         // slot 21
    virtual ~EndPoint();                                                    // slot 22: 0x4d2760

    EndPointHandler *GetHandler() const;                                                    // 0x4d2880

protected:
    PRUDPTransport *m_pTransport;   // +0x04
    StationURL m_url;               // +0x08
    EndPointHandler *m_pHandler;    // +0x0c
    unsigned int unk_10;            // +0x10
    unsigned int unk_14;            // +0x14: guess: the station
    unsigned int unk_18;            // +0x18
    unsigned int m_useCount;        // +0x1c
};

// PRUDPEndPoint.cpp names the class. Texts name IsConnecting, IsDisconnecting and DoSend; the other names are invented.
class PRUDPEndPoint : public EndPoint {
public:
    enum State {
        STATE_DISCONNECTED = 0,
        STATE_CONNECTING = 1,
        STATE_CONNECTED = 2,
        STATE_DISCONNECTING = 3,
        STATE_FAILED = 4
    };
    enum Fault { FAULT_SILENCE = 2 };
    enum TraceKind {
        TRACE_CONNECTING = 0x1000000,
        TRACE_STATE = 0x2000000,
        TRACE_OLD_STATE = 0x4000000
    };

    PRUDPEndPoint(PRUDPTransport *transport, const StationURL &url);                        // 0x4e7a60
    virtual ~PRUDPEndPoint();                                               // slot 22: 0x4e8eb0

    virtual bool IsDisconnected();                                          // slot 1: 0x4e7c50
    virtual bool IsConnecting();                                            // slot 2: 0x4e7c60
    virtual bool IsDisconnecting();                                         // slot 3: 0x4e7c70
    virtual bool HasFailed();                                               // slot 4: 0x4e7c80
    virtual bool IsConnected();                                             // slot 5: 0x4e7c90
    virtual bool IsOpen();                                                  // slot 6: 0x4e7ca0
    virtual bool IsClosed();                                                // slot 7: 0x4e7cb0
    virtual void Open();                                                    // slot 8: 0x4e7cc0
    // Close -- the other station may not send any more.
    virtual void Close()                                                    // slot 9: 0x4e7580
    {
        m_bOpen = false;
        Trace(TRACE_STATE);
    }
    virtual int GetState();                                                 // slot 10: 0x4e79b0
    virtual bool SetOption(int option, const unsigned int *value);          // slot 14: 0x4e7630
    virtual bool GetOption(int option, unsigned int *value);                // slot 15: 0x4e7670
    virtual int GetRoundTripTime();                                         // slot 17: 0x4e76c0
    virtual unsigned int GetAverageRoundTripTime();                         // slot 18: 0x4e76d0
    virtual Result Connect(Buffer *data, Buffer *answer, PendingRequest::Callback callback,
        const CallbackData &callbackData, unsigned int milliseconds);       // slot 19: 0x4e7ed0
    virtual Result Disconnect(PendingRequest::Callback callback, const CallbackData &callbackData,
        unsigned int milliseconds);                                         // slot 20: 0x4e89b0
    virtual Result DoSend(Buffer *payload, unsigned int flags);             // slot 21: 0x4e8b70

    void SetKeepAlive(unsigned int milliseconds);                                           // 0x4e7540
    void SetMaximumSilence(unsigned int milliseconds);                                      // 0x4e7550
    unsigned int GetWaitingDataCount();                                                     // 0x4e76b0
    PacketIn *GetNextPacket();                                                              // 0x4e76e0
    bool HasSentData();                                                                     // 0x4e7910
    unsigned int GetPort();                                                                 // 0x4e7930
    RoundTripTimes *GetRoundTripTimes();                                                    // 0x4e7940
    void SetPort(unsigned short port);                                                      // 0x4e7950
    bool HasSentAll();                                                                      // 0x4e7960

    void Receive(PacketIn *packet);                                                         // 0x4e8360
    void HandleTimeout(PacketOut *packet);                                                  // 0x4e8dd0

private:
    void HandleData(PacketIn *packet, Time time);                                           // 0x4e76f0
    void SetState(int state);                                                               // 0x4e7820
    void Transmit(PacketOut *packet);                                                       // 0x4e7cd0
    void StartTimeout(PacketOut *packet) { m_pTransport->GetTimeoutQueue()->Add(packet); }
    void StopTimeout(PacketOut *packet);                                                    // 0x4e7d70
    void StartKeepAlive();                                                                  // 0x4e7d90
    void StopKeepAlive()                                                                    // 0x4e7e00
    {
        if (m_pKeepAlive != 0) {
            m_pTransport->GetTimeoutQueue()->Remove(m_pKeepAlive);
            m_pKeepAlive->ReleaseReference();
            m_pKeepAlive = 0;
        }
    }
    void SendNext();                                                                        // 0x4e80a0
    void Fail(int reason);                                                                  // 0x4e8110
    void HandleAcknowledgement(PacketIn *packet);                                           // 0x4e81b0
    bool Send(PacketOut *packet);                                                           // 0x4e82b0
    void CheckConnection();                                                                 // 0x4e88c0

    int m_state;                    // +0x20
    bool m_bOpen;                   // +0x24: the other station may send
    unsigned short m_port;          // +0x26
    unsigned char m_streamId;       // +0x28
    InetAddress m_address;          // +0x2c
    IncomingWindow *m_pIncoming;    // +0xac
    OutgoingWindow *m_pOutgoing;    // +0xb0
    PacketOut *m_pKeepAlive;        // +0xb4: the packet that asks whether the other station is there
    PacketOut *m_pSyn;              // +0xb8: the packet that starts a connection
    bool m_bConnectSent;            // +0xbc
    RoundTripTimes m_roundTrips;    // +0xc0
    Time m_lastSent;                // +0xcc
    Time m_lastReceived;            // +0xd4
    SequenceNumber m_outgoingId;    // +0xdc: for the next packet without an acknowledgement
    SequenceNumber m_incomingId;    // +0xde: of the next packet without an acknowledgement
    Buffer *m_pFragments;           // +0xe0: the part of a large packet that has come
    unsigned char m_fragmentId;     // +0xe4: of the next part
    unsigned int m_maximumSilence;  // +0xe8: milliseconds
    unsigned int m_keepAlive;       // +0xec: milliseconds
    unsigned int m_signature;       // +0xf0: what the other station wants to see in each packet
    unsigned char m_remoteSessionId;        // +0xf4
    unsigned char m_sessionId;      // +0xf5
    PerformanceProfile m_sendProfile;       // +0xf8
    PendingRequest m_request;       // +0x130
};

#pragma pack(pop)

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_PRUDP_END_POINT_H
