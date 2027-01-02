// session_class_views.h -- parts of other classes that the functions of Session use
#ifndef CAMPAIGN_QUAZAL_SESSION_CLASS_VIEWS_H
#define CAMPAIGN_QUAZAL_SESSION_CLASS_VIEWS_H

#include "session_class.h"

#include "authentication_info.h"
#include "clock.h"
#include "do_class_list.h"
#include "job_scheduler.h"
#include "join_session_operation.h"
#include "last_error.h"
#include "library_version.h"
#include "log.h"
#include "obj_dup_protocol.h"
#include "object_operation.h"
#include "promotion_referee_definition.h"
#include "root_do.h"
#include "selection_iterators.h"
#include "step_sequence_job.h"
#include "system_component.h"
#include "well_known_handle.h"


namespace Quazal {

// VIEW: the entry of the table that has the parts of the duplication, to be joined with network_control.h
class SessionParts : public InstanceControl {
public:
    static SessionParts *GetInstance() { return (SessionParts *)InstanceTable::GetControl(INDEX_SESSION_DISCOVERY); }

    SessionDiscoveryTable *GetDiscoveryTable() const { return m_pDiscoveryTable; }
    SystemComponent *GetJoinComponent() const { return m_pJoinComponent; }

private:
    unsigned int unk_14[5];
    SessionDiscoveryTable *m_pDiscoveryTable;       // +0x28
    unsigned int unk_2c[3];
    SystemComponent *m_pJoinComponent;              // +0x38
};

// VIEW: what the table says about the session that this program offers, to be joined with session_discovery.h
class OfferedSession {
public:
    static OfferedSession *Of(SessionDiscoveryTable *table) { return (OfferedSession *)table; }

    SessionDescription *GetDescription();                                               // 0x4b6590
    void AllowJoin() { m_bJoinAllowed = true; }                                         // 0x47fee0
    void RefuseJoin() { m_bJoinAllowed = false; }                                       // 0x47fef0
    CriticalSection &GetLock() { return m_lock; }

private:
    CriticalSection m_lock;         // +0x00
    unsigned int unk_04[23];
    bool m_bJoinAllowed;            // +0x60
};

// VIEW: what the session changes in its description, to be joined with session_description.h
class OfferedDescription {
public:
    static OfferedDescription *Of(SessionDescription *description) { return (OfferedDescription *)description; }

    unsigned int GetSessionType() const { return m_sessionType; }
    void SetSessionType(unsigned int type) { m_sessionType = type; }
    void SetChangeHandler(void (*handler)()) { m_pChanged = handler; }                  // 0x47fd80

private:
    unsigned int unk_00[8];
    unsigned int m_sessionType;     // +0x20
    unsigned int unk_24[3];
    void (*m_pChanged)();           // +0x30
};

// VIEW: a change of the master, to be joined with object_operation.h
class SessionMasterChange : public DOOperation {
public:
    // Cast -- the operation if it is of this kind.
    static SessionMasterChange *Cast(Operation *operation)
    {
        return (SessionMasterChange *)ChangeMasterStationOperation::Cast(operation);
    }

    DOHandle GetOldMaster() const { return m_from.GetHandle(); }                        // 0x484240
    DOHandle GetNewMaster() const { return m_to.GetHandle(); }                          // 0x484250
    bool IsForLocalStation() const { return GetNewMaster() == GetLocalStation(); }
    bool IsFromLocalStation() const;                                                    // 0x480870
    bool ConcernsLocalStation() const;                                                  // 0x480890

private:
    StationRef m_from;              // +0x20
    StationRef m_to;                // +0x2c
};

// VIEW: to be joined with root_transport.h
class WellKnownPort {
public:
    static WellKnownPort *GetInstance()
    {
        return (WellKnownPort *)InstanceTable::GetControl(InstanceControl::INDEX_ROOT_TRANSPORT);
    }

    static void Set(unsigned short port);                                               // 0x49ac00
    static unsigned short Get();                                                        // 0x49ac30
};

// VIEW: one transport and the transports of a context, to be joined with transport_protocol.h
class SessionTransport {
public:
    enum { OPTION_CONNECT_DIRECTLY = 0x102 };

    virtual ~SessionTransport();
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
    virtual Result SetOption(unsigned int option, const bool &value);                   // slot 21
};

class SessionTransports {
public:
    static SessionTransports *GetCurrent();                                             // 0x49cd90
    SessionTransport *Find(const wchar_t *name);                                        // 0x49cf20
};

// VIEW: a function of Station that lies in another source file, to be joined with station_class.h
class SessionStation : public Station {
public:
    void LookForMaster();                                                               // 0x47d6b0
};

// VIEW: the job that makes this station a part of a session, to be joined with join_session_job.h
class JobJoinSession : public Job {
public:
    JobJoinSession(const List<StationURL> &urls, unsigned int callId);                  // 0x4b60c0
    virtual ~JobJoinSession();
    virtual void Prepare();

private:
    unsigned int unk_64[64];
};

// VIEW: to be joined with do_class.h
class NumberedClass {
public:
    static NumberedClass *Of(DOClass *description) { return (NumberedClass *)description; }

    DOHandle GetIDGenerator();                                                          // 0x49f130
};

// VIEW: the object that chooses a new master, to be joined with promotion_referee_definition.h
class SessionReferee : public PromotionReferee {
public:
    bool IsElecting();                                                                  // 0x4a4c20

    static DOHandle s_handle;       // 0x1131b1ac
};

typedef DORefOf<SessionReferee, PromotionRefereeClass> SessionRefereeRef;

// VIEW: the groups of components, to be joined with job_terminate_library.cpp. The names are invented.
class LibraryComponents : public SystemComponent {
public:
    SystemComponent *GetSessionGroup() const { return m_pSessionGroup; }

private:
    unsigned int unk_18[5];
    SystemComponent *m_pSessionGroup;       // +0x2c
};

class CoreComponents {
public:
    static LibraryComponents *GetComponents();                                          // 0x4c3a40
};

// VIEW: to be joined with obj_dup_protocol.h
class SessionProtocolBase {
public:
    unsigned int unk_00;
};

class SessionProtocol : public PacketHandler, public SessionProtocolBase {
public:
    void OnSearchEnd(int unread);                                                       // 0x47fda0

    static SessionProtocol *GetInstance() { return (SessionProtocol *)ObjDupProtocol::GetInstance(); }
};

// Session::GetDiscoveryTable -- the sessions that were found in the network. The name is invented.
inline SessionDiscoveryTable *Session::GetDiscoveryTable()
{
    return SessionParts::GetInstance()->GetDiscoveryTable();
}

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_SESSION_CLASS_VIEWS_H
