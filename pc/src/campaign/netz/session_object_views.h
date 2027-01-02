// session_object_views.h -- the objects of the network library that the functions of the co-op
// session use
//
// VIEW: small parts of classes that lib/quazal declares in full. A file that includes those headers
// takes session_views.h alone. All names are invented unless a comment says where they come from.
#ifndef CAMPAIGN_NETZ_SESSION_OBJECT_VIEWS_H
#define CAMPAIGN_NETZ_SESSION_OBJECT_VIEWS_H

#include <list>

#include "../core/app_time.h"
#include "../lib/quazal/do_handle.h"
#include "../lib/quazal/quazal_string.h"
#include "../lib/quazal/root_transport.h"
#include "session_views.h"

namespace Quazal {

// VIEW: an object that the stations share, to be joined with lib/quazal/duplicated_object.h
class DuplicatedObject {
public:
    bool IsADuplicationMaster();                    // 0x4844e0
    bool Update();                                  // 0x485b70
    bool Refresh();                                 // 0x485c20
    bool RemoveAsMaster();                          // 0x486510
};

// VIEW: what the stations know of a player, to be joined with player_information_definition.h
class PlayerInformation : public DuplicatedObject {
public:
    void SetNumbers(INT First, INT Second);         // 0x5b610
    void GetKey(::FPlayerKey *Key);                 // 0x1a0c60
    void Unk_10aa0c30(INT Value);                   // 0x1a0c30
    void Unk_10aa0c90(INT Value);                   // 0x1a0c90

    BYTE unk_0[0x44];
    INT Statistics[0x11];                           // 0x44
    BYTE unk_88;
    BYTE unk_89;
    BYTE unk_8a;
    BYTE bHasVoice;                                 // 0x8b
    BYTE unk_8c;
    BYTE bWaiting;                                  // 0x8d
    BYTE unk_8e;
    BYTE bReady;                                    // 0x8f
    BYTE unk_90[0x24];
    BYTE unk_b4;
    BYTE Number;                                    // 0xb5
    INT unk_b8;
    INT unk_bc;
    INT unk_c0;
    INT unk_c4;
    String unk_c8;
    String unk_cc;
    String Name;                                    // 0xd0
    BYTE unk_d4;
};

// VIEW: the bindings of the keys, to be joined with binding_array_definition.h
class BindingArrayData : public DuplicatedObject {
public:
    BYTE unk_0[0x44];
    String Names[0xff];                             // 0x44
};

// VIEW: a call to another station, to be joined with lib/quazal/call_context.h
class CallContext {
public:
    enum State { CallInProgress = 1 };
    enum { FOREVER = 0xffffffff };

    CallContext();                                  // 0x495e80
    virtual ~CallContext();                         // 0x4956a0
    bool Wait(unsigned int Milliseconds);           // 0x494df0
    State GetState() const { return CurrentState; }

    INT unk_4;
    INT unk_8;
    State CurrentState;                             // 0xc
    struct Unknown {
        INT unk_0, unk_4, unk_8, unk_c, unk_10, unk_14;
    } unk_10, unk_28, unk_40;
    INT unk_58;
};

// VIEW: the description of a session, to be joined with lib/quazal/session_description.h
class SessionDescription {
public:
    SessionDescription();                           // 0x48af00
    ~SessionDescription();                          // 0x48acd0
    bool Join();                                    // 0x488ce0
    bool GetAttribute(const wchar_t *Name, wchar_t *Value,
                      unsigned int Capacity) const;         // 0x489ef0
    bool SetAttribute(const wchar_t *Name, const wchar_t *Value);       // 0x48ae30
    const wchar_t *GetName() const;                 // 0x488ca0
    const wchar_t *GetHostUrl() const;              // 0x488cb0
    void SetHostUrl(const wchar_t *Url);            // 0x488c10
    SessionDescription(const SessionDescription &Other);        // 0x48af70

    INT unk_0[3];
    INT ProductVersion;                             // 0xc
    INT unk_10[4];
    INT unk_20;
    INT unk_24[5];
};

// VIEW: the description of the session at which this station takes part
class CurrentSessionDescription : public SessionDescription {
public:
    static CurrentSessionDescription *Get();        // 0x481890
};

// VIEW: the address of a station, to be joined with lib/quazal/station_url.h
class StationURL {
public:
    StationURL();                                   // 0x492680
    StationURL(const wchar_t *Text);                // 0x4914e0
    ~StationURL();                                  // 0x491520
    void SetAddress(const String &Address);         // 0x492750
    void SetPort(unsigned short Port);              // 0x4928c0
    String GetAddress() const;                      // 0x4921c0
    unsigned short GetPort() const;                 // 0x492210
    const wchar_t *GetText() const;                 // 0x491090

    INT unk_0;
};

// VIEW: some bytes that encrypt others, to be joined with lib/quazal/encryption_key.h
class EncryptionKey {
public:
    EncryptionKey(const unsigned char *Data, unsigned int Size);        // 0x493c50
    EncryptionKey(const String &Text);              // 0x493cd0
    virtual ~EncryptionKey();                       // 0x493420
    const unsigned char *GetData() const;           // 0x493160
    String GetText() const;                         // 0x4934a0

    INT unk_4[6];
};

// VIEW: the main object of the library, to be joined with lib/quazal/job_scheduler.h
class CoreView {
public:
    INT unk_0[2];
    class Scheduler *m_pScheduler;                  // 0x8
};

// VIEW: a transport with the rest of its table
class TransportView : public Transport {
public:
    virtual INT unk_slot_7();
    virtual void unk_slot_8();
    virtual void unk_slot_9();
    virtual void unk_slot_10();
    virtual INT unk_slot_11();
};

// VIEW: what does the work of the library, to be joined with lib/quazal/job_scheduler.h
class Scheduler {
public:
    static Scheduler *GetInstance()
    {
        CoreView *core = (CoreView *)InstanceTable::GetInstance(InstanceControl::INDEX_CORE);
        if (core == 0) {
            return 0;
        }
        return core->m_pScheduler;
    }
    void Dispatch(unsigned int Milliseconds, bool bOnce);       // 0x48e640
};

// VIEW: the objects that the stations share, to be joined with lib/quazal/duplicated_object.h
class ObjectStoreView {
public:
    virtual ~ObjectStoreView();
    void Stop(CallContext *Call);                   // 0x4907b0
};

// VIEW: what lets other stations through to this one
namespace NetworkUse {
    void Start();                                   // 0x49b290
    void Stop();                                    // 0x49b4a0
}

// VIEW: what logs the messages, to be joined with lib/quazal/bundling_policy.h
class MessageSink {
public:
    static MessageSink *GetInstance();              // 0x498680
    void Unk_10d98740();                            // 0x498740
};

void SleepFor(unsigned int Milliseconds);           // 0x498230

} // namespace Quazal

// The bindings of the keys that the other station shows.
extern Quazal::BindingArrayData *GBindings;

// The call to the session that is under way.
extern Quazal::CallContext *GSessionCall;           // 0x111f55c4

// What sends the events of the game to the other station. The names are invented.
class CoopPlayerStream : public Quazal::DuplicatedObject {
public:
    bool Send(const class CoopGameEventBase &Event);        // 0x1a1630
};
extern TArray<CoopPlayerStream *> GCoopStreams;     // 0x111f5608

// What sends the keys and the sounds of a player. The names are invented.
class CoopPlayerInput : public Quazal::DuplicatedObject {
public:
    BYTE unk_0[0xc];
    Quazal::DOHandle Master;                        // 0xc: the station that owns the object
    BYTE unk_10[0x1c74];
    INT  Number;                                    // 0x1c84: of the player whose keys it holds
    bool Send(const class CoopSoundEventBase &Event);       // 0x1a3bd0
};
extern TArray<CoopPlayerInput *> GCoopInputs;       // 0x111f5614

// The chat messages that the stations share.
extern Quazal::DuplicatedObject *GChatMessages;     // 0x111f55d4

// The sessions that answered a search.
typedef std::list<Quazal::SessionDescription,
                  Quazal::MemAllocator<Quazal::SessionDescription> > SessionList;
extern SessionList GSessionAddresses;               // 0x111f5620

// The steps of the session as the library makes them. The names are invented.
class CoopNetwork {
public:
    ~CoopNetwork();                                 // 0x4f1d30
    static void operator delete(void *Block);       // 0x487b90
};
extern CoopNetwork *GNetwork;                       // 0x111f55a0

// Something that is made with the library and lives as long. The name is invented.
class CoopLibraryObject {
public:
    virtual ~CoopLibraryObject();
};
extern CoopLibraryObject *GUnk_111f55c8;
extern INT GUnk_111f55b4;
extern UBOOL GUnk_111f55f4;

// Functions of the library that join and open sessions.
bool Unk_10d81f70(Quazal::CallContext *Call, SessionList *Sessions, INT Unknown3, INT Milliseconds);
bool Unk_10d825e0(const TCHAR *Name, INT Unknown2);
bool Unk_10d829b0(INT Unknown1, Quazal::SessionDescription *Description, INT Unknown3);
bool Unk_10d82c60(Quazal::StationURL *Url);
bool Unk_10d82ce0(Quazal::CallContext *Call, Quazal::StationURL *Url);
bool Unk_10d82d60(Quazal::SessionDescription *Description);


// SendObject (0x5bac0): brings the other stations or this one up to date. The name is invented.
inline INT SendObject(Quazal::DuplicatedObject *Object)
{
    if (!Object)
        return 0;
    if (Object->IsADuplicationMaster())
        return Object->Update();
    return Object->Refresh();
}

// SendLocalInformation: tells the other station about this player. The name is invented.
inline INT SendLocalInformation()
{
    if (!GUnk_111f55a8)
        return 0;
    GUnk_111f55cc = 1;
    if (GetLocalInformation()->IsADuplicationMaster())
        return GetLocalInformation()->Update();
    return GetLocalInformation()->Refresh();
}

#endif // CAMPAIGN_NETZ_SESSION_OBJECT_VIEWS_H
