// session_class.h -- the session with all its parts
// VIEW: the same classes as session_definition.h, to be joined with it
#ifndef CAMPAIGN_QUAZAL_SESSION_CLASS_H
#define CAMPAIGN_QUAZAL_SESSION_CLASS_H

#define CAMPAIGN_SESSION_DEFINITION_H       // this header takes the place of the other one

#include "station_class.h"
#include "station_url_class.h"

#include "call_context.h"
#include "context_variable_class.h"
#include "list.h"
#include "net_time.h"
#include "remote_call.h"
#include "root_do.h"
#include "session_discovery.h"

namespace Quazal {

// What a session answers to those who look for one. The names are invented.
class SessionDiscoveryDescription : public DataSet {
public:
    SessionDiscoveryDescription();

    bool Describe(NameQuery *member, String *text);
    void Write(Message *message, unsigned __int64 time, bool complete);
    void AfterOperation(Operation *operation);

    void Clear();                                                                       // 0x4b4c40: invented name
    void Take();                                                                        // 0x4b4ca0: invented name
    void Publish();                                                                     // 0x4b4cf0: invented name

    // Read -- takes the members from a message. The name is invented.
    void Read(Message *message)
    {
        message->ExtractString(m_attributes, 0x400);
        message->ExtractString(m_unk800, 0x80);
        message->ExtractString(m_unk900, 0x80);
    }

    wchar_t m_attributes[0x400];     // +0x000
    wchar_t m_unk800[0x80];          // +0x800
    wchar_t m_unk900[0x80];          // +0x900
};

// What the stations of a session know of it. The names are invented.
class SessionInfo : public DataSet {
public:
    SessionInfo();

    bool Describe(NameQuery *member, String *text);
    void Write(Message *message, unsigned __int64 time, bool complete);

    void SetName(const wchar_t *name);                                                  // 0x4b4840: invented name
    const wchar_t *GetName() const;                                                     // 0x4b4870: invented name
    void MakeId();                                                                      // 0x4b4890: invented name
    void SetId(unsigned int id);                                                        // 0x4b48b0: invented name
    unsigned int GetId() const;                                                         // 0x4b48c0: invented name

    // Read -- takes the members from a message. The name is invented.
    void Read(Message *message)
    {
        *message >> m_master;
        message->ExtractString(m_name, 0x80);
        *message >> m_id;
    }

    DOHandle m_master;               // +0x000
    wchar_t m_name[0x80];            // +0x004
    unsigned int m_id;               // +0x104
};

// How far a session has come. The names are invented.
class SessionState : public DataSet {
public:
    SessionState();

    bool Describe(NameQuery *member, String *text);
    void Write(Message *message, unsigned __int64 time, bool complete);
    void AfterOperation(Operation *operation);

    void Set(unsigned char state);                                                      // 0x4b4b70: invented name
    unsigned char Get() const;                                                          // 0x4bbd90: invented name

    // Read -- takes the members from a message. The name is invented.
    void Read(Message *message)
    {
        *message >> m_state;
    }

    unsigned char m_state;           // +0x00
};

// A state that only the program gives a meaning. The names are invented.
class UserDefinedState : public DataSet {
public:
    UserDefinedState();

    bool Describe(NameQuery *member, String *text);
    void Write(Message *message, unsigned __int64 time, bool complete);

    void Set(unsigned int state);                                                       // 0x1e6500: invented name
    unsigned int Get() const;                                                           // 0x1e6510: invented name

    // Read -- takes the members from a message. The name is invented.
    void Read(Message *message)
    {
        *message >> m_state;
    }

    unsigned int m_state;            // +0x00
};

// The part of Session that is made from its definition. The name is invented.
class SessionData : public RootDO {
public:
    SessionData();
    virtual ~SessionData() {}
    virtual bool IsWellKnown() const { return true; }
    virtual void OnOperation(Operation *operation, int phase);
    virtual bool IsReliable() { return true; }
    virtual bool unk_slot_14() { return true; }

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

    bool CallRetrieveURLs(RMCContext *context, const DOHandle &station, List<StationURL> *urls);
    void DispatchRetrieveURLs(CallMethodOperation *operation);
    static void ReadRetrieveURLs(RMCContext *context);
    void RetrieveURLs(DOHandle station, List<StationURL> *urls);

    bool CallSynchronizeTermination(RMCContext *context, bool *allowed, const DOHandle &station);
    void DispatchSynchronizeTermination(CallMethodOperation *operation);
    static void ReadSynchronizeTermination(RMCContext *context);
    bool SynchronizeTermination(DOHandle station);

    SessionDiscoveryDescription m_dsSessionDiscoveryDescription; // +0x44
    SessionInfo m_dsSessionInfo;      // +0xa44
    SessionState m_dsSessionState;    // +0xb4c
    UserDefinedState m_dsUserDefinedState; // +0xb50
};

// Is told when a station comes. The names are invented.
class SessionListener : public RootObject {
public:
    virtual ~SessionListener();                                                         // slot 0
    virtual void unk_slot_1();                                                          // slot 1
    virtual void Start();                                                               // slot 2
    virtual void OnStationJoined(DOHandle station);                                     // slot 3
};

// Makes an object that every session has. The name is invented.
typedef void (*SessionObjectMaker)();

// The strings of the library name the class. The names of its members are invented.
class Session : public SessionData {
public:
    enum Role { ROLE_NONE = 0, ROLE_MASTER = 1, ROLE_DUPLICA = 2 };

    typedef bool (*DescriptionFilter)(const SessionDescription &description);
    typedef SessionDescription *(*DescriptionChoice)(List<SessionDescription> *descriptions);

    Session();                                                                          // 0x4823b0
    virtual ~Session();                                                                 // slot 0: 0x481cb0
    virtual void unk_slot_8(Operation *operation);                                      // slot 8: 0x481130
    virtual void unk_slot_9(Operation *operation);                                      // slot 9: 0x482490
    virtual void Trace(unsigned int kinds);                                             // slot 11: 0x481980

    static DOHandle GetCurrent();                                                       // 0x47ff70
    static unsigned char GetRole();                                                     // 0x4810c0
    static bool IsOpen();                                                               // 0x4818b0

    const wchar_t *GetName() const;                                                     // 0x47ff80
    void HoldStation(DOHandle station);                                                 // 0x47ffc0
    void ReleaseStation();                                                              // 0x47ffe0
    void SetState(unsigned char state);                                                 // 0x480080
    unsigned char GetState() const;                                                     // 0x4800b0
    void SetUserDefinedState(unsigned int state);                                       // 0x4800c0
    unsigned int GetUserDefinedState() const;                                           // 0x4800f0

    void OnStationJoined(DOHandle station);                                             // 0x4808f0
    static void WaitForObjects();                                                       // 0x480950
    static SessionListener *GetListener() { return s_listener.Get(); }                  // 0x4808d0

    static bool AddDiscovery(SessionDiscovery *discovery, bool select);                 // 0x481700
    static bool RemoveDiscovery(SessionDiscovery *discovery);                           // 0x481730
    static SessionDiscovery *FindDiscovery(const wchar_t *name);                        // 0x481760
    static void SetWellKnownPort(unsigned short port);                                  // 0x4817c0
    static void AddObjectMaker(SessionObjectMaker maker);                               // 0x4830b0
    static void RemoveObjectMaker(SessionObjectMaker maker);                            // 0x4817e0

    static SessionDiscoveryTable *GetDiscoveryTable();
    static SessionDescription *GetDescription();                                        // 0x481890
    static bool IsSameProduct(const SessionDescription &description);                   // 0x481ef0
    static void DescribeProgram();                                                      // 0x4820c0
    void Describe();                                                                    // 0x482150
    void TakeDescription();                                                             // 0x482230
    static void OnDescriptionChange();                                                  // 0x482420

    bool CreateLocalStation();                                                          // 0x481d40
    static bool Create(const wchar_t *name, bool isWellKnown);                          // 0x4825e0
    static bool Create(const wchar_t *name, unsigned short port);                       // 0x482840

    static bool Search(CallContext *context, List<SessionDescription> *results, bool onlySameProduct,
        unsigned int milliseconds);                                                     // 0x481f70
    static unsigned int Search(List<SessionDescription> *results, bool onlySameProduct,
        unsigned int milliseconds);                                                     // 0x482060
    static bool Find(const wchar_t *name, SessionDescription *description, unsigned int milliseconds);  // 0x4829b0
    static SessionDescription *GetFirst(List<SessionDescription> *descriptions);        // 0x481350

    static bool Join(CallContext *context, const List<StationURL> &urls);               // 0x4814f0
    static bool Join(const List<StationURL> &urls);                                     // 0x4816f0
    static bool Join(const StationURL &url);                                            // 0x482c60
    static bool Join(CallContext *context, const StationURL &url);                      // 0x482ce0
    static bool Join(SessionDescription *description);                                  // 0x482d60
    static bool Join(const wchar_t *address);                                           // 0x482e90
    static bool JoinOrCreate(void (*beforeCreation)(), DescriptionChoice choose);       // 0x482fb0

    bool SynchronizeTermination(DOHandle station);                                      // 0x483100
    void RetrieveURLs(DOHandle station, List<StationURL> *urls);                        // 0x483330

    static DOHandle s_handle;                                                           // 0x1131b1a0
    static PseudoGlobalVariable<SessionListener *> s_listener;                          // 0x1131b1e0
    static PseudoGlobalVariable<List<SessionObjectMaker> > s_objectMakers;              // 0x1131a644
    static Time s_start;            // 0x1131a670: when this station became the master
    static int s_settlingTime;      // 0x1131a62c: milliseconds

private:
    DORef m_station;                // +0xb54
    List<DOHandle> m_leavingStations;       // +0xb60
    DOHandle m_leavingMaster;       // +0xb70
    DOHandle m_lastStation;         // +0xb74
};

// The name is invented.
class SessionClass : public DOClassOf<SessionData, RootDOClass> {
public:
    SessionClass(unsigned int id);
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

private:
    unsigned short m_retrieveURLs;                  // number of the method
    unsigned short m_synchronizeTermination;        // number of the method
};

typedef DORefOf<Session, SessionClass> SessionRef;

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_SESSION_CLASS_H
