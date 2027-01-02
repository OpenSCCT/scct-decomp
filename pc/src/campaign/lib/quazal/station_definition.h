// station_definition.h -- the part of Station that its definition gives
#ifndef CAMPAIGN_STATION_DEFINITION_H
#define CAMPAIGN_STATION_DEFINITION_H

#include "locked_value.h"
#include "message_bundle.h"
#include "net_time.h"
#include "pseudo_global_variable.h"
#include "root_do.h"
#include "station_connections.h"

namespace Quazal {

class EndPoint;
class StationClass;
class Station;
class StationURL;

// The addresses of a station. The names are invented.
class StationConnectionInfo : public DataSet {
public:
    enum { URL_COUNT = 5 };

    StationConnectionInfo();
    ~StationConnectionInfo();

    bool Describe(NameQuery *member, String *text);
    void Write(Message *message, unsigned __int64 time, bool complete);

    // Read -- takes the members from a message. The name is invented.
    void Read(Message *message)
    {
        *message >> m_url0;
        *message >> m_url1;
        *message >> m_url2;
        *message >> m_url3;
        *message >> m_url4;
        *message >> m_inputBandwidth;
        *message >> m_inputLatency;
        *message >> m_outputBandwidth;
        *message >> m_outputLatency;
    }

    bool HasURL(int index) const { return *GetURL(index) != 0; }
    const wchar_t *GetURL(int index) const;                                             // 0x4aae00: invented name
    void SetURL(int index, const wchar_t *text);                                        // 0x4aae50: invented name
    void AddURL(const wchar_t *text);                                                   // 0x4aaec0: invented name
    void AddURL(StationURL *url);                                                       // 0x4aaf80: invented name

    String m_url0;                   // +0x00
    String m_url1;                   // +0x04
    String m_url2;                   // +0x08
    String m_url3;                   // +0x0c
    String m_url4;                   // +0x10
    unsigned int m_inputBandwidth;   // +0x14
    unsigned int m_inputLatency;     // +0x18
    unsigned int m_outputBandwidth;  // +0x1c
    unsigned int m_outputLatency;    // +0x20
};

// Who a station is. The names are invented.
class StationIdentification : public DataSet {
public:
    StationIdentification() {}

    bool Describe(NameQuery *member, String *text);
    void Write(Message *message, unsigned __int64 time, bool complete);

    // Read -- takes the members from a message. The name is invented.
    void Read(Message *message)
    {
        *message >> m_token;
        *message >> m_name;
        *message >> m_processType;
        *message >> m_productVersion;
    }

    String m_token;                  // +0x00
    String m_name;                   // +0x04
    unsigned int m_processType;      // +0x08
    unsigned int m_productVersion;   // +0x0c
};

// Who watches a station. The names are invented.
class StationInfo : public DataSet {
public:
    StationInfo();

    bool Describe(NameQuery *member, String *text);
    void Write(Message *message, unsigned __int64 time, bool complete);

    // Read -- takes the members from a message. The name is invented.
    void Read(Message *message)
    {
        *message >> m_observer;
        *message >> m_machineUID;
    }

    void DetectMachineUID();                                                            // 0x4a7430: invented name
    unsigned int GetMachineUID() const;                                                 // 0x4a7440: invented name

    DOHandle m_observer;             // +0x00
    unsigned int m_machineUID;       // +0x04
};

// How far a station has come. The names are invented.
class StationState : public DataSet {
public:
    StationState();

    bool Describe(NameQuery *member, String *text);
    void Write(Message *message, unsigned __int64 time, bool complete);
    void BeforeOperation(Operation *operation);
    void AfterOperation(Operation *operation);

    // The texts of GetStateName name the states.
    enum State {
        Unknown = 0,
        JoiningSession = 1,
        CreatingSession = 2,
        Participating = 3,
        Leaving = 4,
        LeavingOnFault = 5
    };

    // Read -- takes the members from a message. The name is invented.
    void Read(Message *message)
    {
        *message >> m_state;
    }

    static const wchar_t *GetStateName(unsigned short state);                           // 0x4ab360: invented name
    void CheckTransition(unsigned short from, unsigned short to);                       // 0x4ab310: invented name
    State Set(State state);                                                             // 0x4ab400: invented name

    unsigned short m_state;          // +0x00
    Station *m_pStation;             // +0x04
};

// The part of Station that is made from its definition. The name is invented.
class StationData : public RootDO {
public:
    StationData();
    virtual ~StationData() {}
    virtual bool IsWellKnown() const { return true; }
    virtual void OnOperation(Operation *operation, int phase);

    static DuplicatedObject *Create(unsigned int flags);
    static DuplicatedObject *Create(DOHandle handle);
    static DuplicatedObject *Create(DORequest *request);
    static DOHandle GetNewHandle();
    static void unk_nothing();

    void WriteDataSets(Message *message, void *context);
    void ReadDataSets(Message *message);
    bool Update(DataSet *dataSet, const unsigned __int64 &time);
    bool Read(Message *message, unsigned char id);
    bool Forget(DataSet *dataSet, void *context);

    StationConnectionInfo m_dsConnectionInfo; // +0x44
    StationIdentification m_dsIdentification; // +0x68
    StationInfo m_dsInfo;             // +0x78
    StationState m_dsStationState;    // +0x80
};

// How far two objects are from each other, measured now and then. The names are invented.
class CachedDistance {
public:
    CachedDistance();                                                                   // 0x4a4890
    ~CachedDistance();                                                                  // 0x4a48b0

    float Measure(DOHandle from, DOHandle to);                                          // 0x4a48c0
    void Refresh(DOHandle from, DOHandle to);                                           // 0x4a4a30
    float Get(DOHandle from, DOHandle to);                                              // 0x4a4af0

    static unsigned int s_lifetime;                                                     // 0x111ca7c0: milliseconds

private:
    float m_distance;               // +0x00
    DOHandle m_from;                // +0x04
    DOHandle m_to;                  // +0x08
    Time m_time;                    // +0x0c
};

// The strings of the library name the class. The names of its members are invented.
class Station : public StationData {
public:
    enum ConnectionKind { CONNECTION_NONE = 0, CONNECTION_DIRECT = 1, CONNECTION_INDIRECT = 2 };

    Station();                                                                          // 0x47dfd0
    virtual ~Station();                                                                 // slot 0: 0x47fa80
    virtual bool unk_slot_2() { return true; }                                          // slot 2: 0x47d7a0
    virtual bool unk_slot_3(int) { return false; }                                      // slot 3: 0x47d790
    virtual void unk_slot_7(Operation *operation);                                      // slot 7: 0x47d7b0
    virtual void unk_slot_8(Operation *operation);                                      // slot 8: 0x47d810
    virtual void unk_slot_9(Operation *operation);                                      // slot 9: 0x47f060
    virtual void Trace(unsigned int kinds);                                             // slot 11: 0x47eb90

    bool SendTo(DOHandle target, Message *message, unsigned int flags);                 // 0x47e130
    bool Send(Message *message, unsigned int flags);                                    // 0x47f2c0
    void Flush();                                                                       // 0x47f450
    static void FlushAll();                                                             // 0x47f970

    void ForgetMaster() { ReleaseMaster(); }                                            // 0x47d6a0
    void LookForMaster() { PollMaster(); }                                              // 0x47d6b0
    bool HasFoundMaster() { return HasMaster(); }                                       // 0x47d6c0

    bool MayPublish(DuplicatedObject *object);                                          // 0x47d700
    float GetObserverDistance(DOHandle object);                                         // 0x47d850
    bool SetInputLimits(unsigned int bandwidth, unsigned int latency);                  // 0x47d8e0
    bool SetOutputLimits(unsigned int bandwidth, unsigned int latency);                 // 0x47d870
    unsigned int GetOutputBandwidth() const { return m_dsConnectionInfo.m_outputBandwidth; }    // 0x47d930
    unsigned int GetOutputLatency() const { return m_dsConnectionInfo.m_outputLatency; }        // 0x47d940

    ConnectionKind GetConnectionKind();                                                 // 0x47ee40
    const wchar_t *GetConnectionKindName();                                             // 0x47ef00
    bool HasConnection() { return GetConnectionKind() != CONNECTION_NONE; }             // 0x47d750
    bool HasLostConnection();                                                           // 0x47edc0
    bool SetRelay(DOHandle station);                                                    // 0x47ef30
    void ClearRelay() { m_relay = DOHandle(0); }                                        // 0x47e050
    DOHandle GetRelay() const { return m_relay.GetHandle(); }                           // 0x47e090
    EndPoint *GetEndPoint();                                                            // 0x47db90
    void SetEndPoint(EndPoint *endPoint);                                               // 0x47efd0
    EndPoint *DetachEndPoint();                                                         // 0x47f700
    int GetRoundTripTime();                                                             // 0x47f1c0
    int GetLossRate();                                                                  // 0x47f240

    bool SetEndOfStream();                                                              // 0x47da00
    bool IsEndOfStream() { return m_endOfStream.Get() != 0; }                           // 0x47dab0
    void Disconnect();                                                                  // 0x47f7a0

    const wchar_t *GetURL(int index) const { return m_dsConnectionInfo.GetURL(index); }         // 0x47dba0
    void FindURLs();                                                                    // 0x47db60
    void GetURLs(List<StationURL> *urls);                                               // 0x47fbb0

    void SetIdentification(const StationIdentification &identification);                // 0x47e100
    static void SetIdentification(unsigned int processType, const String &name, unsigned int productVersion);   // 0x47db20
    const String &GetName() const { return m_dsIdentification.m_name; }                 // 0x47daf0
    unsigned int GetProductVersion() const { return m_dsIdentification.m_productVersion; }      // 0x47db00
    const StationIdentification &GetIdentification() const { return m_dsIdentification; }       // 0x47db10
    unsigned int GetMachineUID();                                                       // 0x47db80
    int GetProcessType();                                                               // 0x47dae0

    bool IsLocal() const { return GetLocalStation() == GetHandle(); }                   // 0x47e6a0
    bool IsRemote() const { return GetLocalStation() != GetHandle(); }                  // 0x47eac0

    static DOHandle GetObserver();                                                      // 0x47e6f0
    static bool SetObserver(DOHandle observer);                                         // 0x47e770
    static bool ClearObserver();                                                        // 0x47e830
    static unsigned int GetStationCount();                                              // 0x47fa30

    unsigned short GetState() const { return m_dsStationState.m_state; }                // 0x47d640
    bool IsLeaving() const
    {
        return m_dsStationState.m_state == StationState::Leaving || m_dsStationState.m_state == StationState::LeavingOnFault;
    }
    void SetState(StationState::State state);                                           // 0x47ed20
    void Leave(bool onFault);                                                           // 0x47ed70

    static StationIdentification s_identification;                                      // 0x1131a5f4
    static PseudoGlobalVariable<DOHandle> s_localStation;                               // 0x1131a5e0
    static PseudoGlobalVariable<Time> s_lastFlush;                                      // 0x1131a604

private:
    EndPoint *m_pEndPoint;          // +0x88
    DORefOf<Station, StationClass> m_relay;     // +0x8c: the station through which this one is reached
    StationConnections m_connections;           // +0x98
    CachedDistance m_distance;      // +0xa4
    bool unk_b8;                    // +0xb8
    LockedValue m_endOfStream;      // +0xbc
    MessageBundle m_bundle;         // +0xc4
    unsigned int unk_138;           // +0x138
};

typedef DORefOf<Station, StationClass> StationRef;

// The name is invented.
class StationClass : public DOClassOf<StationData, RootDOClass> {
public:
    StationClass(unsigned int id) : DOClassOf<StationData, RootDOClass>(id) {}
    virtual void AddDataSets(int remove);
    virtual DuplicatedObject *Create();
    virtual void Delete(DuplicatedObject *object);
    virtual bool unk_slot_5(DuplicatedObject *object);
    virtual bool unk_slot_6(DuplicatedObject *object, int value);
    virtual void Trace(DuplicatedObject *object, unsigned int flags);
    virtual bool IsA(unsigned int classId);
    virtual const wchar_t *GetName();
    virtual bool DescribeMember(DuplicatedObject *object, NameQuery *dataSet, NameQuery *member,
        String *text);
    virtual bool DispatchMessage(DuplicatedObject *object, unsigned short method, Message *message);
    virtual bool DispatchCall(CallMethodOperation *operation);
    virtual bool DispatchResult(RMCContext *context);
    virtual void unk_slot_22(int a, int b, int c);

    static void Register(unsigned int id);

    static unsigned int s_id;
};

} // namespace Quazal

#endif // CAMPAIGN_STATION_DEFINITION_H
