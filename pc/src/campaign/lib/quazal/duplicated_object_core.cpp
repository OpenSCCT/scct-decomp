// duplicated_object_core.cpp -- what one context needs for duplicated objects, from DOCore.cpp
#include "instance_table.h"
#include "result.h"
#include "system_component.h"

namespace Quazal {

class Operation;
class TransportProtocol;

// VIEW: members of the library's network, to be joined with network.cpp. The names are invented.
namespace NetworkUse {
    void Start();                                                                       // 0x49b780
    void Stop();                                                                        // 0x49b4a0
}

class CoreConnectionManager;

// VIEW: a transport, to be joined with root_transport.h. The names are invented.
class CoreTransport {
public:
    virtual ~CoreTransport();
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
    virtual Result SetConnectionManager(CoreConnectionManager *manager);                // slot 15
};

// VIEW: the transports of a context, to be joined with transport_protocol.h. The names are invented.
class CoreTransports : public RootObject {
public:
    typedef TransportProtocol *(*ProtocolSource)();

    CoreTransports();                                                                   // 0x49cd60
    ~CoreTransports();                                                                  // 0x49cf50

    static void SetProtocolSource(ProtocolSource source);                               // 0x49cd80
    void Clear();                                                                       // 0x49cec0
    CoreTransport *Find(const wchar_t *name);                                           // 0x49cf20
    unsigned int GetCount() const;                                                      // 0x49cf30
    CoreTransport *Get(unsigned int index) const;                                       // 0x49cf40
    void AddReliableTransport();                                                        // 0x49cff0

private:
    unsigned int unk_00[8];
};

// VIEW: to be joined with station_manager.h
class CoreStationManager : public SystemComponent {
public:
    CoreStationManager();                                                               // 0x4b1330
    virtual void Trace() const;

private:
    unsigned int unk_18[12];
};

// VIEW: to be joined with object_directory.h
class CoreObjectDirectory : public RootObject {
public:
    CoreObjectDirectory();                                                              // 0x4bbce0
    ~CoreObjectDirectory();                                                             // 0x4bbd40

    void StopStores();                                                                  // 0x4bbe20

private:
    unsigned int unk_00[21];
};

// VIEW: to be joined with obj_dup_protocol.h
class CoreObjDupProtocol : public RootObject {
public:
    CoreObjDupProtocol();                                                               // 0x4a75d0
    virtual ~CoreObjDupProtocol();

    static TransportProtocol *GetTransportProtocol();                                   // 0x4a9360

private:
    unsigned int unk_04[19];
};

// VIEW: to be joined with connection_manager_base.h
class CoreConnectionManager : public RootObject {
public:
    CoreConnectionManager(CoreObjDupProtocol *protocol);                                // 0x4db9d0
    virtual ~CoreConnectionManager();

    void AddTransport(CoreTransport *transport, bool isOwned);                          // 0x4dad00
    void SetContext(unsigned int context) { m_context = context; }

private:
    unsigned int m_context;         // +0x04
    unsigned int unk_08[15];
};

// VIEW: to be joined with session_discovery.h
class CoreDiscoveryTable : public RootObject {
public:
    CoreDiscoveryTable();                                                               // 0x4b7250
    ~CoreDiscoveryTable();                                                              // 0x4b6e10

    void SetTransportProtocol(TransportProtocol *protocol);                             // 0x4b63f0

private:
    unsigned int unk_00[25];
};

// The participants of a session, guess. The names are invented.
class CoreParticipants : public RootObject {
public:
    CoreParticipants();                                                                 // 0x4e13d0
    virtual ~CoreParticipants();

private:
    unsigned int unk_04[32];
};

// VIEW: to be joined with operation_callbacks.h
class CoreOperationCallbacks : public RootObject {
public:
    CoreOperationCallbacks();                                                           // 0x4b9cc0
    ~CoreOperationCallbacks();                                                          // 0x4b9b00

private:
    unsigned int unk_00[8];
};

// VIEW: to be joined with protocol.h
class CoreRequestBroker : public RootObject {
public:
    CoreRequestBroker(CoreRequestBroker *parent);                                       // 0x4d8cb0
    virtual ~CoreRequestBroker();

private:
    unsigned int unk_04[14];
};

// VIEW: to be joined with connection_manager_base.h. A component that has nothing but its state.
class ComponentState : public SystemComponent {
public:
    ComponentState(const String &name) : SystemComponent(name) {}
    virtual void Trace() const;
};

// VIEW: to be joined with object_operation.h
struct OperationTrace {
    typedef bool (*Filter)(Operation *operation);

    static void SetFilter(Filter filter) { s_filter = filter; }
    static bool IsTraced(Operation *operation);                                         // 0x4d3780

    static Filter s_filter;                                                             // 0x1131b170
};

// FAKEMATCH: L"DOCore.cpp" ten times more; the original was built without the merging of equal texts
extern const wchar_t g_szDOCore2[];
extern const wchar_t g_szDOCore3[];
extern const wchar_t g_szDOCore4[];
extern const wchar_t g_szDOCore5[];
extern const wchar_t g_szDOCore6[];
extern const wchar_t g_szDOCore7[];
extern const wchar_t g_szDOCore8[];
extern const wchar_t g_szDOCore9[];
extern const wchar_t g_szDOCore10[];
extern const wchar_t g_szDOCore11[];

// DOCore.cpp names the class. The members' names are invented.
class DOCore : public InstanceControl {
public:
    enum { INDEX = 6 };

    DOCore();                                                                           // 0x4c3e90
    virtual ~DOCore();                                                                  // slot 0: 0x4c42f0

private:
    CoreTransports *m_pTransports;          // +0x14
    CoreConnectionManager *m_pConnectionManager;    // +0x18
    CoreStationManager *m_pStationManager;  // +0x1c
    CoreObjectDirectory *m_pObjectDirectory;        // +0x20
    CoreObjDupProtocol *m_pObjDupProtocol;  // +0x24
    CoreDiscoveryTable *m_pDiscoveryTable;  // +0x28
    CoreParticipants *m_pParticipants;      // +0x2c
    CoreRequestBroker *m_pRequestBroker;    // +0x30
    CoreOperationCallbacks *m_pOperationCallbacks;  // +0x34
    ComponentState *m_pJoinProcessing;      // +0x38
    ComponentState *m_pFaultProcessing;     // +0x3c
    bool m_bFaulty;                         // +0x40
};

// DOCore::DOCore -- makes the parts one after the other. The name follows from the class.
DOCore::DOCore() : InstanceControl(INDEX), m_bFaulty(false)
{
    NetworkUse::Start();
    OperationTrace::SetFilter(OperationTrace::IsTraced);
    m_pStationManager = new (L"DOCore.cpp", 0x23) CoreStationManager;
    m_pObjectDirectory = new (g_szDOCore2, 0x24) CoreObjectDirectory;
    m_pTransports = new (g_szDOCore3, 0x25) CoreTransports;
    m_pTransports->AddReliableTransport();
    m_pObjDupProtocol = new (g_szDOCore4, 0x29) CoreObjDupProtocol;
    m_pConnectionManager = new (g_szDOCore5, 0x2a) CoreConnectionManager(m_pObjDupProtocol);
    m_pConnectionManager->AddTransport(m_pTransports->Find(L"prudp"), false);
    CoreTransports::SetProtocolSource(CoreObjDupProtocol::GetTransportProtocol);
    for (unsigned int i = 0; i < m_pTransports->GetCount(); i++) {
        m_pTransports->Get(i)->SetConnectionManager(m_pConnectionManager);
    }
    m_pDiscoveryTable = new (g_szDOCore6, 0x32) CoreDiscoveryTable;
    m_pParticipants = new (g_szDOCore7, 0x33) CoreParticipants;
    m_pRequestBroker = new (g_szDOCore8, 0x34) CoreRequestBroker(0);
    m_pConnectionManager->SetContext(Context::GetCurrent());
    m_pDiscoveryTable->SetTransportProtocol(CoreObjDupProtocol::GetTransportProtocol());
    m_pOperationCallbacks = new (g_szDOCore9, 0x39) CoreOperationCallbacks;
    m_pJoinProcessing = new (g_szDOCore10, 0x3a) ComponentState(L"Join processing");
    m_pFaultProcessing = new (g_szDOCore11, 0x3b) ComponentState(L"Fault processing");
}

// DOCore::~DOCore -- takes the parts down. The name follows from the class.
DOCore::~DOCore()
{
    if (m_bFaulty) {
        m_pObjectDirectory->StopStores();
        m_pStationManager->SetState(SystemComponent::Faulty, false);
    }
    delete m_pJoinProcessing;
    delete m_pFaultProcessing;
    delete m_pParticipants;
    delete m_pDiscoveryTable;
    delete m_pObjDupProtocol;
    delete m_pObjectDirectory;
    delete m_pStationManager;
    delete m_pConnectionManager;
    delete m_pOperationCallbacks;
    delete m_pRequestBroker;
    m_pTransports->Clear();
    delete m_pTransports;
    NetworkUse::Stop();
}

} // namespace Quazal
