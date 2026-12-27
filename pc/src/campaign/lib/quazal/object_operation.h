// object_operation.h -- the things that happen to duplicated objects
#ifndef CAMPAIGN_QUAZAL_OBJECT_OPERATION_H
#define CAMPAIGN_QUAZAL_OBJECT_OPERATION_H

#include "duplicated_object.h"
#include "list.h"
#include "result.h"

namespace Quazal {

class Station;
class StationClass;

// Something that happens. Its second virtual function gives the kind. The members' names are invented.
class Operation : public RootObject {
public:
    // Something that belongs to the operation while it runs. The names are invented.
    class UserValue {
    public:
        UserValue(unsigned int value) : m_value(value) {}

        unsigned int m_value;
    };

    enum Phase { BEFORE = 0, AFTER = 1 };

    enum Kind {
        KIND_FAULT_RECOVERY = 1,
        KIND_ADD_TO_STORE = 2,
        KIND_CALL_METHOD = 3,
        KIND_UPDATE_DATA_SET = 4,
        KIND_REMOVE_FROM_STORE = 5,
        KIND_CHANGE_MASTER_STATION = 9,
        KIND_CHANGE_DUP_SET = 0xa,
        KIND_JOIN_SESSION = 0xb
    };
    enum Event { EVENT_BEGIN = 0, EVENT_END = 1, EVENT_APPROVED = 2, EVENT_DENIED = 3, EVENT_CUSTOM = 4 };

    Operation(unsigned int station);                                                    // 0x4a4770
    virtual ~Operation() {}                                                             // slot 0: 0x4a4840
    virtual int GetKind() = 0;                                                          // slot 1
    virtual const wchar_t *GetName() = 0;                                               // slot 2
    virtual void Trace();                                                               // slot 3
    virtual void TraceDetails(int event, unsigned int kinds);                                            // slot 4
    // GetNewStation -- the station that is to take part, or 0. The name is invented.
    virtual DOHandle GetNewStation() { return DOHandle(0); }    // slot 5: 0x4a2220
    virtual Operation *Copy() { return 0; }                                             // slot 6: 0x4a2230
    virtual bool Concerns(unsigned char dataSet) { return true; }                              // slot 7
    virtual bool ChangesObject() { return true; }                                       // slot 8

    const wchar_t *GetEventName(int event) const;                                       // 0x4a4790: invented name
    UserValue GetUserValue() const;                                                     // 0x4a47f0: invented name
    void SetUserValue(UserValue value);                                                 // 0x4a4800: invented name
    void Deny();                                                                        // 0x4a4810
    void TraceEvent(int event);                                                         // 0x4a4820
    void TraceNow(unsigned int kinds);                                                  // 0x4a4860: invented name

    // Asks the program whether an operation goes to the trace log. The name is invented.
    typedef bool (__cdecl *TraceFilter)(Operation *operation);
    static TraceFilter s_traceFilter;                   // 0x1131b170

    // IsDenied -- whether the operation may not go on. The name is invented.
    bool IsDenied() const { return m_bDenied; }                                         // 0x4837d0

    // GetStation -- the station that the operation comes from. The name is invented.
    DOHandle GetStation() const { return m_station; }

protected:
    bool m_bDenied;                 // +0x04
    UserValue m_userValue;          // +0x08
    DOHandle m_station;             // +0x0c: where it comes from
};

// Something that happens to a duplicated object. The names are invented.
class DOOperation : public Operation {
public:
    DOOperation(DOHandle station, DuplicatedObject *object);                            // 0x4d3820
    DOOperation(DOHandle station, DOHandle object);                                     // 0x4d3880
    virtual ~DOOperation();

    // SetHandled -- guess: says that the object has looked at the operation.
    void SetHandled() { m_bHandled = true; }                                            // 0x483880

    // ClearHandled -- guess: says that nobody has looked at the operation yet.
    void ClearHandled() { m_bHandled = false; }                                         // 0x483780

protected:
    DORef m_target;                 // +0x10
    bool m_bHandled;                // +0x1c
};

// A station has taken over an object whose master has gone. Its own text gives the name.
class FaultRecoveryOperation : public DOOperation {
public:
    FaultRecoveryOperation(DuplicatedObject *object, DOHandle master, Generation generation);         // 0x4bd450
    virtual ~FaultRecoveryOperation();
    virtual int GetKind();
    virtual const wchar_t *GetName();
    virtual void Trace();
    virtual void TraceDetails(int event, unsigned int kinds);
    virtual bool Concerns(unsigned char dataSet);
    virtual bool ChangesObject();

    // Cast -- the operation if it is of this kind. The name is invented.
    static FaultRecoveryOperation *Cast(Operation *operation)
    {
        if (operation != 0 && operation->GetKind() == KIND_FAULT_RECOVERY) {
            return (FaultRecoveryOperation *)operation;
        }
        return 0;
    }

    // GetMaster -- the station that has taken over. The name is invented.
    DOHandle GetMaster() const { return m_master.GetHandle(); }

    // GetGeneration -- the number of changes of the master. The name is invented.
    const Generation &GetGeneration() const { return m_generation; }                    // 0x4838b0

private:
    DORefOf<Station, StationClass> m_master;        // +0x20
    Generation m_generation;        // +0x2c
};

// Makes an object known on this station. Its own text gives the name.
class AddToStoreOperation : public DOOperation {
public:
    // 0x4bd530
    AddToStoreOperation(DOHandle station, DuplicatedObject *object, bool discovered, Message *message);
    virtual ~AddToStoreOperation();
    virtual int GetKind();
    virtual const wchar_t *GetName();
    virtual void Trace();
    virtual void TraceDetails(int event, unsigned int kinds);

    // Cast -- the operation if it is of this kind. The name is invented.
    static AddToStoreOperation *Cast(Operation *operation)
    {
        if (operation != 0 && operation->GetKind() == KIND_ADD_TO_STORE) {
            return (AddToStoreOperation *)operation;
        }
        return 0;
    }

    // IsDiscovered -- whether the object comes from another station. The name is invented.
    bool IsDiscovered() const { return m_bDiscovered; }

    // IsNew -- whether the object has been made here. The name is invented.
    bool IsNew() const { return !m_bDiscovered; }                                       // 0x483910

    // GetMessage -- the message with the data sets, or 0. The name is invented.
    Message *GetMessage() const { return m_pMessage; }                                  // 0x483920

private:
    bool m_bDiscovered;             // +0x20
    Message *m_pMessage;            // +0x24
};

// New data for an object. Its own text gives the name.
class UpdateDataSetOperation : public DOOperation {
public:
    // 0x4bd610
    UpdateDataSetOperation(DOHandle station, DuplicatedObject *object, unsigned char dataSet, Message *message);
    UpdateDataSetOperation(DOHandle station, DuplicatedObject *object, Message *message);       // 0x4bd6b0
    virtual ~UpdateDataSetOperation();
    virtual bool Concerns(unsigned char dataSet);                                       // slot 7: 0x4bd690
    virtual int GetKind();
    virtual const wchar_t *GetName();
    virtual void Trace();
    virtual void TraceDetails(int event, unsigned int kinds);

    // Cast -- the operation if it is of this kind. The name is invented.
    static UpdateDataSetOperation *Cast(Operation *operation)
    {
        if (operation != 0 && operation->GetKind() == KIND_UPDATE_DATA_SET) {
            return (UpdateDataSetOperation *)operation;
        }
        return 0;
    }

    // IsForAll -- whether the message has all data sets. The name is invented.
    bool IsForAll() const { return m_bAll; }                                            // 0x4839e0

    // GetDataSet -- the number of the data set. The name is invented.
    unsigned char GetDataSet() const { return m_dataSet; }                              // 0x4839d0

    // GetMessage -- the message with the data. The name is invented.
    Message *GetMessage() const { return m_pMessage; }                                  // 0x4839f0

private:
    bool m_bAll;                    // +0x20
    unsigned char m_dataSet;        // +0x21
    Message *m_pMessage;            // +0x24
};

// Forgets an object on this station. Its own text gives the name.
class RemoveFromStoreOperation : public DOOperation {
public:
    // 0x4b8f20
    RemoveFromStoreOperation(DOHandle station, DuplicatedObject *object, bool a, bool notify);
    virtual ~RemoveFromStoreOperation();
    virtual int GetKind();
    virtual const wchar_t *GetName();
    virtual void Trace();
    virtual void TraceDetails(int event, unsigned int kinds);

    // Cast -- the operation if it is of this kind. The name is invented.
    static RemoveFromStoreOperation *Cast(Operation *operation)
    {
        if (operation != 0 && operation->GetKind() == KIND_REMOVE_FROM_STORE) {
            return (RemoveFromStoreOperation *)operation;
        }
        return 0;
    }

    // MustNotify -- whether the stations with a copy are told. The name is invented.
    bool MustNotify() const { return m_bNotify; }                                       // 0x4838e0

private:
    bool m_b20;                     // +0x20
    bool m_bNotify;                 // +0x21
};

// Makes another station the master of an object. ChangeMasterStationOperation.cpp names the class.
class ChangeMasterStationOperation : public DOOperation {
public:
    // 0x4b9010
    ChangeMasterStationOperation(DOHandle station, DuplicatedObject *object, DOHandle from, DOHandle to,
        Generation generation, List<DOHandle> *duplicas, unsigned int origin);
    virtual ~ChangeMasterStationOperation();
    virtual int GetKind();
    virtual const wchar_t *GetName();
    virtual void Trace();
    virtual void TraceDetails(int event, unsigned int kinds);
    virtual DOHandle GetNewStation();                                      // slot 5: 0x4b9190
    virtual Operation *Copy();                                                          // slot 6: 0x4b90f0

    // Cast -- the operation if it is of this kind. The name is invented.
    static ChangeMasterStationOperation *Cast(Operation *operation)
    {
        if (operation != 0 && operation->GetKind() == KIND_CHANGE_MASTER_STATION) {
            return (ChangeMasterStationOperation *)operation;
        }
        return 0;
    }

    // IsForLocalStation -- whether this station becomes the master. The name is invented.
    bool IsForLocalStation() const { return m_to.GetHandle() == GetLocalStation(); }    // 0x47e670

    // GetOldMaster -- the station that was the master. The name is invented.
    DOHandle GetOldMaster() const { return m_from.GetHandle(); }                        // 0x484240

    // GetNewMaster -- the station that becomes the master. The name is invented.
    DOHandle GetNewMaster() const { return m_to.GetHandle(); }                          // 0x484250

    // GetGeneration -- the number of changes of the master. The name is invented.
    Generation GetGeneration() const { return m_generation; }                           // 0x484260

    // GetDuplicas -- the numbers of the stations that have a copy, or 0. The name is invented.
    List<DOHandle> *GetDuplicas() const { return m_pDuplicas; }                         // 0x483960

    // GetOrigin -- guess: why the master changes. 0 is a request of the old master.
    unsigned int GetOrigin() const { return m_origin; }                                 // 0x483950

private:
    DORefOf<Station, StationClass> m_from;          // +0x20
    DORefOf<Station, StationClass> m_to;            // +0x2c
    Generation m_generation;        // +0x38
    List<DOHandle> *m_pDuplicas;    // +0x3c
    unsigned int m_origin;          // +0x40
};

// Changes the stations that have a copy of an object. ChangeDupSetOperation.cpp names the class.
class ChangeDupSetOperation : public DOOperation {
public:
    // 0x4bbb30
    ChangeDupSetOperation(DOHandle caller, DuplicatedObject *object, DOHandle station, bool add, unsigned int flags);
    virtual ~ChangeDupSetOperation();
    virtual int GetKind();
    virtual const wchar_t *GetName();
    virtual void Trace();
    virtual void TraceDetails(int event, unsigned int kinds);
    virtual DOHandle GetNewStation();                                      // slot 5: 0x4bbbf0
    virtual Operation *Copy();                                                          // slot 6: 0x4bbc10

    // Cast -- the operation if it is of this kind. The name is invented.
    static ChangeDupSetOperation *Cast(Operation *operation)
    {
        if (operation != 0 && operation->GetKind() == KIND_CHANGE_DUP_SET) {
            return (ChangeDupSetOperation *)operation;
        }
        return 0;
    }

    void SetCallId(unsigned short id);                                                  // 0x4bbb10

    // GetCallId -- the number of the call that asks for the change. The name is invented.
    unsigned short GetCallId() const { return m_callId; }                               // 0x483970

    // GetDuplica -- the station that gets or loses its copy. The name is invented.
    DOHandle GetDuplica() const { return m_changed.GetHandle(); }                       // 0x484270

    // IsRemoval -- whether the station loses its copy. The name is invented.
    bool IsRemoval() const { return !m_bAdd; }                                          // 0x483990

    unsigned int GetFlags() const { return m_flags; }                                   // 0x4839a0
    bool unk_get_34() const { return m_b34; }                                           // 0x483980
    void unk_clear_34() { m_b34 = false; }                                              // 0x4b7f60

private:
    DORefOf<Station, StationClass> m_changed;       // +0x20
    bool m_bAdd;                    // +0x2c
    unsigned short m_callId;        // +0x2e
    unsigned int m_flags;           // +0x30
    bool m_b34;                     // +0x34
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_OBJECT_OPERATION_H
