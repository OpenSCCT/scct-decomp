// station_jobs.h -- the jobs that connect and disconnect a station, and their list in the StationManager
#ifndef CAMPAIGN_QUAZAL_STATION_JOBS_H
#define CAMPAIGN_QUAZAL_STATION_JOBS_H

#include <map>

#include "station_address.h"

#include "fetch_context.h"
#include "remote_call.h"
#include "selection.h"
#include "session_definition.h"
#include "station_definition.h"
#include "step_sequence_job.h"
#include "system_component.h"

namespace Quazal {

#pragma pack(push, 4)

// VIEW: the functions of Station that Station.cpp keeps out of line, to be joined with station_definition.h
class StationCalls : public Station {
public:
    bool HasConnection();                                                               // 0x47d750
    EndPoint *GetEndPointOfStation();                                                   // 0x47d780: invented name
    void ForgetFault();                                                                 // 0x47d6e0: invented name
    bool HasFault();                                                                    // 0x47d6f0: invented name
    unsigned int GetReferenceCount() const { return m_referenceCount; }                 // 0x4d9f90
};

typedef DORefOf<StationCalls, StationClass> StationCallsRef;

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

    StationTransport *FindTransport(StationURL *url);                                   // 0x49cf10
    StationTransport *FindTransport(const wchar_t *scheme);                             // 0x49cf20

    // FindIncomingEndPoint -- the connection that a station has opened to this one, or 0.
    static EndPoint *FindIncomingEndPoint(unsigned int station)                         // 0x4b9f30
    {
        return GetCurrent()->FindTransport(L"prudp")->FindIncomingEndPoint(station);
    }

    // CreateEndPoint -- a connection to the address, still closed, or 0.
    static EndPoint *CreateEndPoint(StationURL *url)                                    // 0x4b9f50
    {
        StationTransport *transport = GetCurrent()->FindTransport(url);
        if (transport == 0) {
            return 0;
        }
        return transport->CreateEndPoint(url);
    }
};

// VIEW: part of StationConnectionManager and its base, to be joined with connection_manager_base.h
class StationConnector {
public:
    static StationConnector *GetInstance();                                             // 0x4dbbb0

    bool Connect(CallContext *context, Buffer *data, Buffer *answer, const List<StationURL> &urls,
        EndPoint **result, int milliseconds);                                           // 0x4daec0
};

// ConnectToStation -- opens a connection to one of the addresses. The name is invented.
inline bool ConnectToStation(CallContext *context, Buffer *data, Buffer *answer, const List<StationURL> &urls,
    EndPoint **endPoint, unsigned int milliseconds)
{
    StationConnector *manager = StationConnector::GetInstance();
    return manager->Connect(context, data, answer, urls, endPoint, milliseconds);
}

// VIEW: the function of EndPoint that opens a connection, to be joined with end_point.h. The name is invented.
class EndPointCalls : public EndPoint {
public:
    Result BeginConnect(Buffer *data, Buffer *answer, Callback callback, const CallbackData &callbackData,
        unsigned int milliseconds)                                                      // 0x4b9eb0
    {
        return Connect(data, answer, callback, callbackData, milliseconds);
    }

    Result BeginDisconnect(Callback callback, const CallbackData &callbackData, unsigned int milliseconds)  // 0x4d9f70
    {
        return Disconnect(callback, callbackData, milliseconds);
    }

    bool IsUsed();                                                                      // 0x4d2790
};

// StartFetch -- asks for a copy of an object. The name is invented.
bool StartFetch(FetchContext *context, DOHandle object);                                // 0x483bb0

// A job that works on one station. The names are invented.
class StationJob : public StepSequenceJob {
public:
    StationJob(const String &name, DOHandle station);                                   // 0x4dbf10
    virtual ~StationJob();                                                              // slot 0
    virtual void Trace(unsigned int kinds) const;                                       // slot 5: 0x4dbf00
    virtual int GetKind() const = 0;                                                    // slot 9
    virtual int GetStationState() const = 0;                                            // slot 10

    void Report();                                                                      // 0x4dbee0

    // Cancel -- asks the job to give up. The name is invented.
    void Cancel() { m_bCancelled = true; }
    bool IsCancelled() const { return m_bCancelled; }                                   // 0x4b9f00

    // GetStation -- the number of the station. The name is invented.
    DOHandle GetStation() const { return m_station.GetHandle(); }

protected:
    bool m_bCancelled;              // +0x78
    StationCallsRef m_station;      // +0x7c
    bool m_bReported;               // +0x88: the manager knows that the job is over
};

// Runs an operation as soon as the station is connected. Its own text gives the name.
class JobExecuteDelayedOperation : public Job {
public:
    JobExecuteDelayedOperation(Operation *operation);                                   // 0x4dbfd0
    virtual ~JobExecuteDelayedOperation();                                              // slot 0: 0x4dc090
    virtual void Prepare();                                                             // slot 3: 0x4dc040
    virtual void Trace(unsigned int kinds) const;                                       // slot 5: 0x4dc070

private:
    Operation *m_pOperation;        // +0x64
};

// JobConnectStation.cpp names the class; the texts of its steps name them. The other names are invented.
class JobConnectStation : public StationJob {
public:
    // GetConnectTimeout -- how long a connection may take, in milliseconds. The name is invented.
    static unsigned int GetConnectTimeout() { return s_connectTimeout; }

    JobConnectStation(DOHandle station);                                                // 0x4bb860
    virtual ~JobConnectStation();                                                       // slot 0
    virtual void CheckResume();                                                         // slot 4: 0x4bac10
    virtual void Trace(unsigned int kinds) const;                                       // slot 5: 0x4ba300
    virtual void Execute();                                                             // slot 6: 0x4b9f20
    virtual void CheckStep();                                                           // slot 8: 0x4baba0
    virtual int GetKind() const;                                                        // slot 9: 0x4ba880
    virtual int GetStationState() const;                                                // slot 10: 0x4ba890

    void AddJob(Job *job);                                                              // 0x4bb520
    void AddOperation(Operation *operation);                                            // 0x4bb5f0

private:
    void ConnectionSucceeded();                                                         // 0x4b9fa0
    // SetConnectionResult -- lets the job go on. The name is invented.
    void SetConnectionResult(Result result)                                             // 0x4b9f80
    {
        m_result = result;
        SetState(Ready);
    }
    static void OnConnected(EndPoint *endPoint, Result result, EndPoint::CallbackData &data);   // 0x4ba470
    void RunWaitingJobs();                                                              // 0x4ba5a0
    void CancelWaitingJobs();                                                           // 0x4ba650
    void ConnectionFailed();                                                            // 0x4ba6c0
    void SelectConnectionTechnique();                                                   // 0x4ba8a0
    void ConnectOrphanStation();                                                        // 0x4ba920
    void ProcessConnectOrphanResult();                                                  // 0x4baaa0
    void ConnectionCancelled();                                                         // 0x4baae0
    void CompleteConnection();                                                          // 0x4bacc0
    void TryConnectViaUndelete();                                                       // 0x4baed0
    void TryConnectViaInitialEndPoint();                                                // 0x4bb050
    void ProcessIncomingConnectionResult();                                             // 0x4bb0f0
    void ProcessConnectionResult();                                                     // 0x4bb190
    void TryConnectViaIncomingEndPointImpl();                                           // 0x4bb210
    void DirectConnectViaURLs();                                                        // 0x4bb3c0
    void TryWaitingForIncomingEndPoint();                                               // 0x4bb4f0
    void TryConnectViaIncomingEndPoint();                                               // 0x4bb570
    void PrepareURLs();                                                                 // 0x4bb5a0
    void WaitForURLs();                                                                 // 0x4bb6b0
    void RetrieveURLs();                                                                // 0x4bb730
    void TryConnectViaURLs();                                                           // 0x4bb800

    // AddTechnique -- one more way to try. The name is invented.
    void AddTechnique(const Step &step) { m_techniques.push_back(step); }

    static unsigned int s_connectTimeout;       // 0x111ca7b0: invented name

    ComponentUse m_componentUse;    // +0x8c
    EndPoint *m_pEndPoint;          // +0x98
    Result m_result;                // +0x9c
    List<Job *> m_waitingJobs;      // +0xa8: run when the station is connected
    bool m_bCompleting;             // +0xb8
    List<Step> m_techniques;        // +0xbc
    RMCContext m_urlCall;           // +0xcc
    List<StationURL> m_urls;        // +0x18c
    unsigned int m_tries;           // +0x19c
    CallContext m_connectCall;      // +0x1a0
    FetchContext m_fetch;           // +0x1fc
};

// The texts of the job name the class and its steps. The other names are invented.
class JobDisconnectStation : public StationJob {
public:
    JobDisconnectStation(Station *station);                                             // 0x4da420
    virtual ~JobDisconnectStation();                                                    // slot 0
    virtual void Trace(unsigned int kinds) const;                                       // slot 5: 0x4da080
    virtual void Execute();                                                             // slot 6: 0x4da000
    virtual void CheckStep();                                                           // slot 8: 0x4da0c0
    virtual int GetKind() const;                                                        // slot 9: 0x4da4b0
    virtual int GetStationState() const;                                                // slot 10: 0x4da4c0

private:
    void CompleteDisconnection();                                                       // 0x4d9fb0
    void CompleteCancellation();                                                        // 0x4d9ff0
    void WaitForCancellationComplete();                                                 // 0x4da010
    static void OnDisconnected(EndPoint *endPoint, Result result, EndPoint::CallbackData &data);    // 0x4da0f0
    void InitiateDisconnection();                                                       // 0x4da160
    void WaitForEOS();                                                                  // 0x4da210
    void QueueEOS();                                                                    // 0x4da290
    void WaitForLastReference();                                                        // 0x4da310
    void ReleaseSystemReferences();                                                     // 0x4da360
    void DeleteMainReference();                                                         // 0x4da3a0
    void Init();                                                                        // 0x4da400

    EndPoint *m_pEndPoint;          // +0x8c
};

// VIEW: StationIterator with a constructor that its users do not see, to be joined with selection.h
class StationSelection : public SelectionIterator {
public:
    StationSelection(unsigned char kind);                                               // 0x47f4c0

    Station *GetObject() const { return (Station *)SelectionIterator::GetObject(); }
};

// The job that works on a station and the one that comes after it. The name is invented.
struct StationJobSlot : public RootObject {
    StationJobSlot() : m_pCurrent(0), m_pNext(0) {}

    // GetLast -- the job that decides how the station ends up. The name is invented.
    StationJob *GetLast() const
    {
        StationJob *job = m_pNext;
        if (job == 0) {
            job = m_pCurrent;
        }
        return job;
    }

    StationJob *m_pCurrent;         // +0x00
    StationJob *m_pNext;            // +0x04
};

// VIEW: the whole of StationManager, to be joined with station_manager.h
// StationManager.cpp names the class. The members' names are invented.
class StationManager : public SystemComponent {
public:
    enum Relation { STATE_JOINED = 0, STATE_LEFT = 1, STATE_JOINING = 2 };

    StationManager();                                                                   // 0x4b1330
    virtual ~StationManager();                                                          // slot 0
    virtual const wchar_t *GetType() const;                                             // slot 3: 0x4b1240
    virtual bool IsAKindOf(const wchar_t *type) const;                                  // slot 4: 0x4b1250
    virtual void Trace() const;                                                         // slot 5: 0x4b1230

    static StationManager *GetInstance();                                               // 0x4af690

    void ForgetMaster();                                                                // 0x4ae480
    bool Accepts(Station *station);                                                     // 0x4ae4a0: invented name
    DuplicatedObject *CreateStation(DOHandle station);                                  // 0x4aec70: invented name
    bool MayReach(DOHandle station);                                                    // 0x4af0e0: invented name
    bool IsFaulty(DOHandle station);                                                    // 0x4af6b0: invented name
    StationJob *GetJob(DOHandle station) const;                                         // 0x4af6e0: invented name
    int GetConnectionState(DOHandle station) const;                                     // 0x4af720: invented name
    void TraceJobs(DOHandle station, unsigned int kinds);                               // 0x4af7e0: invented name
    void WriteStations(Message *message);                                               // 0x4af890: invented name
    StationJob *Find(DOHandle station) const;                                           // 0x4af9d0
    void OnJobDone(StationJob *job);                                                    // 0x4b00e0: invented name
    void NoteFault(DOHandle station);                                                   // 0x4b0740: invented name
    void AddJob(StationJob *job);                                                       // 0x4b08b0: invented name
    StationJob *OnStationRemoved(Station *station);                                     // 0x4b0990: invented name
    Relation GetState(DOHandle station);                                                // 0x4b0a50
    bool GetURLs(DOHandle station, List<StationURL> *urls);                             // 0x4b0d20: invented name
    void SetURLs(DOHandle station, const List<StationURL> &urls);                       // 0x4b1630: invented name
    bool ReadStations(Message *message);                                                // 0x4b1670: invented name

    // GetMaster, GetInitialEndPoint -- the station that looks after the session and the connection to it. The names
    // are invented.
    DOHandle GetMaster() const { return m_master; }
    bool IsMaster(DOHandle station) const { return m_master == station; }
    EndPoint *GetInitialEndPoint() const { return m_pInitialEndPoint; }

private:
    typedef std::map<DOHandle, List<StationURL>, std::less<DOHandle>,
        MemAllocator<std::pair<const DOHandle, List<StationURL> > > > URLMap;
    typedef std::map<DOHandle, StationJobSlot *, std::less<DOHandle>,
        MemAllocator<std::pair<const DOHandle, StationJobSlot *> > > JobMap;

    // FindLast -- what GetJob does, written once more. The name is invented.
    StationJob *FindLast(DOHandle station) const
    {
        JobMap::const_iterator i = m_jobs.find(station);
        if (i == m_jobs.end()) {
            return 0;
        }
        return (*i).second->m_pNext != 0 ? (*i).second->m_pNext : (*i).second->m_pCurrent;
    }

    URLMap m_urls;                  // +0x18
    JobMap m_jobs;                  // +0x24
    DOHandle m_master;              // +0x30
    EndPoint *m_pInitialEndPoint;   // +0x34
    List<DOHandle> m_faulty;        // +0x38
};

#pragma pack(pop)

// WriteURLs -- appends the addresses after their number. The name is invented.
void WriteURLs(Message &message, List<StationURL> &urls);                               // 0x4af1b0

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_STATION_JOBS_H
