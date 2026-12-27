// session_definition.h -- the part of Session that its definition gives
#ifndef CAMPAIGN_SESSION_DEFINITION_H
#define CAMPAIGN_SESSION_DEFINITION_H

#include "list.h"
#include "remote_call.h"
#include "root_do.h"
#include "station_url.h"

namespace Quazal {

// What a session answers to those who look for one. The names are invented.
class SessionDiscoveryDescription : public DataSet {
public:
    SessionDiscoveryDescription();

    bool Describe(NameQuery *member, String *text);
    void Write(Message *message, unsigned __int64 time, bool complete);
    void AfterOperation(Operation *operation);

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

// The strings of the library name the class.
class Session : public SessionData {
public:
    Session();
    virtual ~Session();

    enum Role { ROLE_NONE = 0, ROLE_MASTER = 1, ROLE_DUPLICA = 2 };

    unsigned char GetState();                                                           // 0x4800b0: invented name
    static bool IsOpen();                                                               // 0x4818b0: invented name
    static DOHandle GetCurrent();                                                       // 0x47ff70: invented name
    void OnStationJoined(DOHandle station);                                             // 0x4808f0: guess
    static unsigned char GetRole();                                                     // 0x4810c0: invented name

    static DOHandle s_handle;       // 0x1131b1a0

private:
    unsigned int unk_b54[9];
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

#endif // CAMPAIGN_SESSION_DEFINITION_H
