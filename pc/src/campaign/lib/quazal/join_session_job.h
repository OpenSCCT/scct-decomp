// join_session_job.h -- the whole job that makes this station a part of a session, from JobJoinSession.cpp
#ifndef CAMPAIGN_QUAZAL_JOIN_SESSION_JOB_H
#define CAMPAIGN_QUAZAL_JOIN_SESSION_JOB_H

#include "station_address.h"

#include "critical_section.h"
#include "instance_table.h"
#include "pseudo_global_variable.h"
#include "station_jobs.h"
#include "step_sequence_job.h"

namespace Quazal {

class JobJoinSession;

#pragma pack(push, 4)

// VIEW: InstanceTable::Get with its body, to be joined with instance_table.h. The compiler places it in a loop.
inline InstanceControl *InstanceTable::Get(unsigned int index, unsigned int context)
{
    if (context == 0) {
        return (InstanceControl *)InstanceContext::Get(index);
    }
    if (context >= m_pContexts->size()) {
        SignalError(0, 0, 0xe0000003, 0);
        return (InstanceControl *)0xffffffff;
    }
    return (InstanceControl *)(*m_pContexts)[context]->Get(index);
}

// IsResult -- whether a result is a success or a failure. The name is invented.
inline bool IsResult(const Result &result, const bool &success) { return result == success; }

// The addresses under which this station can be reached. The names are invented.
class LocalAddresses : public RootObject {
public:
    CriticalSection &GetLock() { return m_lock; }
    List<StationURL> &GetURLs() { return m_urls; }

private:
    CriticalSection m_lock;         // +0x00
    List<StationURL> m_urls;        // +0x04
};

// VIEW: the addresses that RootTransport keeps, to be joined with root_transport.h
class AddressedTransport : public RootObject {
public:
    static AddressedTransport *GetInstance()
    {
        return (AddressedTransport *)InstanceTable::GetInstance(InstanceControl::INDEX_ROOT_TRANSPORT);
    }

    LocalAddresses *GetAddresses();                                                     // 0x49b250: invented name
    static unsigned short GetWellKnownPort();                                           // 0x49ac30
};

// VIEW: all of ParticipantAddresses, to be joined with participant_addresses.cpp. The names are invented.
class ParticipantAddresses : public RootObject {
public:
    virtual ~ParticipantAddresses();                                                    // slot 0: 0x4db910
    virtual bool Connect();                                                             // slot 1

    List<List<StationURL> > *GetList();                                                 // 0x4db4c0
    void SetJob(JobJoinSession *job);                                                   // 0x4db4d0
    void Clear();                                                                       // 0x4db880

    static PseudoGlobalVariable<ParticipantAddresses *> s_pInstance;                    // 0x1131a630

private:
    List<List<StationURL> > m_addresses;    // +0x04
    JobJoinSession *m_pJob;                 // +0x14
};

// ReadParticipants -- reads one list of addresses for each station. The name is invented.
bool ReadParticipants(Message *message, List<List<StationURL> > *participants);         // 0x4d6aa0

// VIEW: the member that keeps the job, to be joined with obj_dup_protocol.h
class JoinJobHolder {
public:
    JobJoinSession *GetJoinJob() const { return m_pJoinJob; }
    void SetJoinJob(JobJoinSession *job) { m_pJoinJob = job; }

private:
    unsigned int unk_00[9];
    JobJoinSession *m_pJoinJob;     // +0x24
};

// VIEW: one more function of StationManager, to be joined with station_jobs.h. The name is invented.
class StationManagerMaster : public StationManager {
public:
    void SetMaster(DOHandle master, EndPoint *endPoint);                                // 0x4ae460
};

// VIEW: one more function of StationConnectionManager, to be joined with station_connection_manager.h
class StationDisconnector {
public:
    static StationDisconnector *GetInstance()
    {
        return (StationDisconnector *)StationConnector::GetInstance();
    }

    bool Disconnect(CallContext *context, EndPoint *endPoint);                          // 0x4db0c0
};

// JobJoinSession.cpp names the class; the texts beside the steps name them. The other names are invented.
class JobJoinSession : public StepSequenceJob {
public:
    JobJoinSession(const List<StationURL> &urls, unsigned int callId);                  // 0x4b60c0
    virtual ~JobJoinSession();                                                          // slot 0: 0x4b56e0
    virtual void Trace(unsigned int kinds) const;                                       // slot 5: 0x4b5180

    void OnAccepted(unsigned char answer, DOHandle station, DOHandle master);           // 0x4b5100
    void OnRefused(unsigned char answer);                                               // 0x4b5170
    void OnParticipants(Message *message, bool known);                                  // 0x4b52d0
    void OnAnswer(bool accepted);                                                       // 0x4b5dd0

private:
    // The results that the job notes.
    enum {
        RESULT_PENDING = 0,
        RESULT_JOINED = 1,
        RESULT_FAILED = 2,
        RESULT_DENIED = 3
    };

    // What the station that looks after the session has said.
    enum Answer {
        ANSWER_NONE = 0,
        ANSWER_WELCOME = 1,
        ANSWER_DENIED_2 = 2,
        ANSWER_DENIED_3 = 3,
        ANSWER_PARTICIPANTS = 4,
        ANSWER_UNKNOWN_SESSION = 5
    };
    enum { POLL_DELAY = 50, POLL_LIMIT = 200 };

    void OnResult(Result result);                                                       // 0x4b5200
    void SetCallState(CallContext::State state, Result result);                         // 0x4b5270
    static void OnEndPointResult(EndPoint *endPoint, Result result, EndPoint::CallbackData &data);      // 0x4b5470

    void CompleteJob();                                                                 // 0x4b5380
    void CompleteDisconnect();                                                          // 0x4b5510
    void JoinSuccess();                                                                 // 0x4b5530
    void InitiateDisconnect();                                                          // 0x4b55d0
    void JoinFailed();                                                                  // 0x4b5680
    void WaitForJoinTermination();                                                      // 0x4b5700
    void JoinDenied();                                                                  // 0x4b58f0
    void ProcessWelcome();                                                              // 0x4b5930
    void WaitForResponse();                                                             // 0x4b5950
    void SendJoinRequest();                                                             // 0x4b5a50
    void TestConnection();                                                              // 0x4b5b00
    void SendGetParticipantsRequest();                                                  // 0x4b5b90
    void ProcessConnectionResult();                                                     // 0x4b5e80
    void InitiateConnection();                                                          // 0x4b5ec0

    List<StationURL> m_urls;        // +0x78: of the session
    EndPoint *m_pEndPoint;          // +0x88
    unsigned char m_answer;         // +0x8c
    DOHandle m_station;             // +0x90: the number that this station gets
    DOHandle m_master;              // +0x94
    unsigned int unk_98;            // +0x98
    unsigned int m_callId;          // +0x9c: of the call that waits for the job
    CallContext m_connectCall;      // +0xa0
    CallContext m_disconnectCall;   // +0xfc
    Result m_result;                // +0x158
};

#pragma pack(pop)

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_JOIN_SESSION_JOB_H
