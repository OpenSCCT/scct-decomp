// duplicated_object.h -- an object that exists on several stations, one of which is its master
#ifndef CAMPAIGN_QUAZAL_DUPLICATED_OBJECT_H
#define CAMPAIGN_QUAZAL_DUPLICATED_OBJECT_H

#include <map>
#include <stdlib.h>

#include "critical_section.h"
#include "data_set_operations.h"
#include "do_handle.h"
#include "list.h"
#include "mem_allocator.h"

namespace Quazal {

class CallMethodOperation;
class DOClass;
class MigrationContext;
class NameQuery;
class OperationCallbacks;
class Operation;
class RMCContext;

DOHandle GetLocalStation();                                                             // 0x47dab0: invented name
void SetLocalStation(DOHandle station);                                                 // 0x47e0a0: invented name
DOHandle GetStationHandle(unsigned int instance);                                       // 0x47d980: invented name
DOClass *GetDOClass(unsigned int classId);                                              // 0x483ac0: invented name

// A counted reference to a duplicated object. DORef.cpp names the class; the members' names are invented.
class DORef {
public:
    DORef();                                                                            // 0x48ebd0
    DORef(DuplicatedObject *object);                                                    // 0x48eca0
    DORef(DOHandle handle);                                                             // 0x48ef70
    DORef(const DORef &other);                                                          // 0x48efa0
    ~DORef();                                                                           // 0x48edb0

    DORef &operator=(DuplicatedObject *object);                                         // 0x48ede0
    DORef &operator=(const DOHandle &handle);                                           // 0x48eee0
    DORef &operator=(const DORef &other);                                               // 0x48ef20

    void Initialize();                                                                  // 0x48ebb0
    void Release();                                                                     // 0x48ed80
    void MakeWeak();                                                                    // 0x48ed00
    void MakeStrong();                                                                  // 0x48ed40
    void Resolve();                                                                     // 0x48ee40
    bool Wait(unsigned int milliseconds);                                               // 0x48efe0

    // Poll -- whether the object is here by now. The text of a wait loop names the function.
    bool Poll()
    {
        if (m_pObject == 0) {
            Resolve();
        }
        return m_pObject != 0;
    }

    // Get -- the object if it is here. The name is invented.
    DuplicatedObject *Get() const { return m_pObject; }

    // GetHandle -- the number of the object. The name is invented.
    const DOHandle &GetHandle() const { return m_handle; }

protected:
    void Detach();                                                                      // 0x48ebf0
    void Attach(DuplicatedObject *object);                                              // 0x48ec20

    DuplicatedObject *m_pObject;    // +0x00
    DOHandle m_handle;              // +0x04
    bool m_bStrong;                 // +0x08
};

// A reference to an object of a certain class. The names are invented.
template<class T, class C> class DORefOf : public DORef {
public:
    DORefOf() {}
    DORefOf(DOHandle handle) : DORef(handle) {}
    DORefOf(const DORef &other) : DORef(other) {}

    DORefOf &operator=(T *object)
    {
        DORef::operator=(object);
        return *this;
    }

    // IsValid -- whether the reference has an object and it is of the class.
    bool IsValid() const
    {
        if (m_pObject == 0) {
            SignalError(0, 0, 0xa0030004, 0);
            return false;
        }
        if (!m_pObject->GetClass()->IsA(C::s_id)) {
            SignalError(0, 0, 0xe003000c, 0);
            return false;
        }
        return true;
    }

    T *GetObject() const
    {
        if (!IsValid()) {
            return 0;
        }
        return (T *)m_pObject;
    }
};

// ObjectCast -- the object as an object of a class, or 0 if it is none. The name is invented.
template<class T, class C> T *ObjectCast(DuplicatedObject *object)
{
    if (object != 0 && object->IsA(C::s_id)) {
        return (T *)object;
    }
    return 0;
}

// The number of the class that all others come from.
struct RootClassNumber {
    enum { s_id = 1 };
};

// The duplicated objects or stations that belong together. The names are invented.
class ObjectSet {
public:
    ObjectSet(unsigned char kind);                                                      // 0x49a470
    virtual ~ObjectSet();                                                               // 0x49a4c0

    typedef std::map<unsigned int, DuplicatedObject *, std::less<unsigned int>,
        MemAllocator<std::pair<const unsigned int, DuplicatedObject *> > > ObjectMap;

    bool Add(DuplicatedObject *object);                                                 // 0x49a140
    DuplicatedObject *Find(DOHandle handle);                                            // 0x4996f0
    bool Remove(DOHandle handle);                                                       // 0x499ed0
    bool Contains(DOHandle handle);                                                     // 0x499750
    void Clear();                                                                       // 0x49a110
    void SetKind(unsigned char kind);                                                   // 0x498ff0
    unsigned int GetCount() const;                                                      // 0x499300

    ObjectMap::iterator Begin() { return m_objects.begin(); }
    ObjectMap::iterator End() { return m_objects.end(); }

private:
    ObjectMap m_objects;            // +0x04
    unsigned char m_kind;           // +0x10
};

// Counts the changes of the master of an object. The names are invented.
class Generation {
public:
    Generation(unsigned char value) : m_value(value) {}
    Generation(const Generation &other) : m_value(other.m_value) {}

    // Next -- the number that follows. The name is invented.
    Generation Next() const { return Generation((unsigned char)(m_value + 1)); }

    // GetValue -- the number itself. The name is invented.
    unsigned char GetValue() const { return m_value; }                                  // 0x483fe0

    bool operator==(const Generation &other) const { return m_value == other.m_value; }     // 0x484050

    // Compare -- how far this one is ahead. The numbers start again after 255. The name is invented.
    int Compare(const Generation &other) const
    {
        int left = m_value;
        int right = other.m_value;
        int difference = left - right;
        if (abs(difference) < 0x80) {
            return difference;
        }
        return left < right ? difference + 0x100 : difference - 0x100;
    }

    bool operator!=(const Generation &other) const { return m_value != other.m_value; }     // 0x4845d0
    bool operator>(const Generation &other) const { return Compare(other) > 0; }        // 0x484990
    bool operator<(const Generation &other) const { return other > *this; }             // 0x484be0
    bool operator>=(const Generation &other) const { return *this == other || *this > other; }      // 0x4849e0
    bool operator<=(const Generation &other) const { return other >= *this; }           // 0x484bb0
    Generation operator+(unsigned char count) const { return Generation(m_value + count); }         // 0x4845c0

    Generation &operator=(const Generation &other)                                      // 0x483fd0
    {
        m_value = other.m_value;
        return *this;
    }

private:
    unsigned char m_value;          // +0x00
};

// What a station needs to make its copy of an object. The names are invented.
class DORequest {
public:
    ~DORequest();                                                                       // 0x4b6250

    // GetHandle -- the number of the object. The name is invented.
    const DOHandle &GetHandle() const { return m_handle; }

    // SetUsed -- notes that the object exists. The name is invented.
    void SetUsed() { m_bUsed = true; }                                                  // 0x4837a0

    // IsUsed -- whether the object exists. The name is invented.
    bool IsUsed() const { return m_bUsed; }                                             // 0x4837b0

    // GetGeneration -- the number of changes of the master so far. The name is invented.
    const Generation &GetGeneration() const { return m_generation; }

private:
    DOHandle m_handle;              // +0x00
    Generation m_generation;        // +0x04
    bool m_bUsed;                   // +0x05
    void *m_pInitialData;           // +0x08
};

// DuplicatedObject.cpp names the class. The members' names are invented.
class DuplicatedObject : public RootObject {
public:
    DuplicatedObject();                                                                 // 0x484c50
    virtual ~DuplicatedObject();                                                        // slot 0: 0x484280
    virtual bool IsWellKnown() const { return false; }                                  // slot 1: 0x47df40
    virtual bool unk_slot_2() { return false; }                                         // slot 2: 0x483df0
    virtual bool unk_slot_3(int) { return false; }                                      // slot 3: 0x483e00
    virtual void unk_slot_4() {}                                                        // slot 4: 0x483e10
    virtual float GetDistance(DuplicatedObject *) { return 1000.0f; }                   // slot 5: 0x483ec0
    virtual void OnOperation(Operation *, int) {}                                       // slot 6: 0x483e90
    virtual void unk_slot_7(Operation *operation);                                      // slot 7: 0x485930
    virtual void unk_slot_8(Operation *) {}                                             // slot 8: 0x483ea0
    virtual void unk_slot_9(Operation *) {}                                             // slot 9: 0x483eb0
    virtual float unk_slot_10() { return 0.0f; }                                        // slot 10: 0x19cd30
    virtual void Trace(unsigned int kinds);                                             // slot 11: 0x484fd0
    virtual void unk_slot_12(Operation *) {}                                               // slot 12: 0x19cd40
    virtual bool IsReliable() { return true; }                                          // slot 13
    virtual bool unk_slot_14() { return false; }                                        // slot 14: 0x19cd50
    virtual void unk_slot_15(int, int, int) {}                                          // slot 15: 0x19cd60

    void AddStrongReference();                                                          // 0x48eab0
    void RemoveStrongReference();                                                       // 0x48eae0
    void AddReferences();                                                               // 0x48eb10
    void ReleaseReferences();                                                           // 0x48eb50
    void ReleaseReference();                                                            // 0x486130

    // AddReference -- counts a reference that does not keep the object alive for other stations.
    void AddReference()
    {
        ScopedLock lock(s_referenceLock);
        m_referenceCount++;
    }

    // EnterStore -- counts the reference of the store. The name is invented.
    void EnterStore()                                                                   // 0x4841f0
    {
        AddReference();
        m_flags |= FLAG_IN_STORE;
    }

    // CountDown -- drops a reference and says whether it was the last one. The name is invented.
    bool CountDown()
    {
        bool last = false;
        ScopedLock lock(s_referenceLock);
        m_referenceCount--;
        if (m_referenceCount == 0) {
            last = true;
        }
        return last;
    }

    // ReleaseLastReference -- drops a reference and deletes the object with the last one. The name is invented.
    void ReleaseLastReference()                                                         // 0x485b20
    {
        if (CountDown()) {
            OnLastReference();
        }
    }

    // IsLocalMaster -- whether the master is this station or not known yet. The name is invented.
    bool IsLocalMaster() const
    {
        if (GetLocalStation() == DOHandle(0)) {
            return true;
        }
        return GetMaster() == GetLocalStation();
    }

    // MayMigrate -- whether this station may give the object to another one. The name is invented.
    bool MayMigrate() { return IsADuplicationMaster() && !IsMigrating(); }

    enum Flag {
        FLAG_IN_STORE = 1,
        FLAG_CREATED = 4,           // the factory has made it
        FLAG_DELETED = 8,           // the factory is about to delete it
        FLAG_10 = 0x10,             // guess: its data are still to come
        FLAG_COMPLETE = 0x20        // has been added to the store
    };

    // HasFlag -- whether one of these flags is on. The name is invented.
    bool HasFlag(unsigned short flag) const { return (m_flags & flag) == flag; }

    void SetFlag(unsigned short flag);                                                  // 0x483dd0: invented name
    void ClearFlag(unsigned short flag);                                                // 0x483de0: invented name
    bool IsComplete() const;                                                            // 0x483e50: invented name

    // GetMaster -- the station that decides about the object. The name is invented.
    DOHandle GetMaster() const { return m_self.GetHandle(); }                           // 0x483870

    // GetGeneration -- counts the changes of the master. The name is invented.
    const Generation &GetGeneration() const { return m_generation; }                    // 0x483820

    // SetInstance -- numbers the object within its class. The name is invented.
    void SetInstance(InstanceNumber instance) { m_handle.SetInstance(instance); }       // 0x4837e0

    // SetClass -- says what class the object has. The name is invented.
    void SetClass(unsigned int classId) { m_handle.SetClass(classId); }

    // SetHandle -- names the object. The name is invented.
    void SetHandle(DOHandle handle) { m_handle = handle; }

    void Weaken();                                                                      // 0x483a10: invented name
    bool IsOfClass(unsigned int classId) const;                                         // 0x483a30: invented name
    static void FailCalls(DOHandle station, DOHandle object);                           // 0x483bf0: invented name
    static void FailCallsOfStation(DOHandle station);                                   // 0x483bd0: invented name
    static bool IsAlwaysKept(unsigned int classId, DuplicatedObject *object);           // 0x483e20: invented name
    bool IsWellKnownHandle() const;                                                     // 0x483dc0: invented name
    bool HasWellKnownHandle();                                                          // 0x4843b0: invented name
    void ReleaseMaster();                                                               // 0x483ed0: invented name
    void PollMaster();                                                                  // 0x483ee0: invented name
    bool HasMaster();                                                                   // 0x4848e0: invented name
    bool IsCachedDuplica(DOHandle station);                                             // 0x483ef0: invented name
    bool AddCachedDuplica(DuplicatedObject *station);                                   // 0x483f10: invented name
    bool HasDuplica(DOHandle station);                                                  // 0x483f40: invented name
    bool AddDuplica(DuplicatedObject *station);                                         // 0x483f60: invented name
    bool RemoveDuplica(DOHandle station);                                               // 0x483f70: invented name

    bool IsA(unsigned int classId);                                                     // 0x4842e0
    const wchar_t *GetClassName();                                                      // 0x484310: invented name
    bool DescribeMember(NameQuery *dataSet, NameQuery *member, String *text);           // 0x484330
    bool IsWellKnownOrSlot2();                                                          // 0x484360: invented name
    bool IsWellKnownOrSlot3(int value);                                                 // 0x484380: invented name
    unsigned int GetDuplicationKind();                                                  // 0x484490: invented name

    bool IsADuplicationMaster();                                                        // 0x4844e0
    bool IsADuplica();                                                                  // 0x484880
    bool TakeInstance(unsigned int milliseconds);                                       // 0x484530: invented name
    DOHandle GetMasterInstance();                                                       // 0x484580: invented name
    bool IsMigrating();                                                                 // 0x483c60: invented name
    bool Migrate(MigrationContext *context, DOHandle station);                          // 0x483c10
    bool Migrate(unsigned int station);                                                 // 0x483cb0
    bool StartMigration(DOHandle station);                                              // 0x483d30: invented name
    bool StartMigration(unsigned int station);                                          // 0x4844c0: invented name
    void SetMasterStation(DOHandle station, Generation generation);                     // 0x484d40: a text names it
    bool Fetch(bool notify);                                                            // 0x484a40: invented name

    bool Update(DataSet *dataSet, unsigned __int64 *time);                              // 0x484df0
    bool Update(unsigned __int64 *time);                                                // 0x485bc0
    bool Update(DataSet *dataSet);                                                      // 0x485bd0
    bool Update();                                                                      // 0x485b70
    bool Refresh(DataSet *dataSet, unsigned __int64 *time);                             // 0x484ee0: invented name
    bool Refresh(unsigned __int64 *time);                                               // 0x485c70: invented name
    bool Refresh(DataSet *dataSet);                                                     // 0x485c80: invented name
    bool Refresh();                                                                     // 0x485c20: invented name

    void SendRemoveFromCachedDuplicationSet(DOHandle station);                          // 0x4a0c50: invented name
    bool HasDuplicaAt(DOHandle station);                                                // 0x4859b0: invented name
    bool RemoveFromStore(DOHandle station, bool a, bool notify);                        // 0x4851b0: invented name
    // 0x485260: invented name
    bool ChangeMasterStation(DOHandle station, DOHandle from, DOHandle to, Generation generation,
        List<DOHandle> *duplicas, unsigned int origin);
    bool AddToDuplicationSet(DOHandle station);                                         // 0x4856d0: invented name
    static void RemoveStation(DOHandle station);                                        // 0x487160: invented name

    static void TraceOperations(unsigned int kinds);                                    // 0x485330: invented name
    static Operation *GetCurrentOperation();                                            // 0x485350: invented name
    static OperationCallbacks *GetOperationCallbacks();                                 // 0x485370: invented name

    bool PerformOperation(Operation *operation);                                        // 0x486f00: invented name
    bool ExecuteOperation(Operation *operation);                                        // 0x486e40: invented name
    void DenyOperation(Operation *operation);                                           // 0x483b40: invented name
    bool ExecuteCallMethod(Operation *operation);                                       // 0x4843c0: invented name
    bool ExecuteUpdateDataSet(Operation *operation);                                    // 0x484400: invented name
    void ExecuteChangeMasterStation(Operation *operation);                              // 0x485390: invented name
    void ExecuteAddToStore(Operation *operation);                                       // 0x485cd0: invented name
    void ExecuteRemoveFromStore(Operation *operation);                                  // 0x486320: invented name
    bool ExecuteFaultRecovery(Operation *operation);                                    // 0x4868e0: invented name
    void ExecuteChangeDupSet(Operation *operation);                                     // 0x486bf0: invented name

    void SendToDuplicas(Message *message, unsigned int flags);                          // 0x485e70: invented name
    DOHandle FindNewMaster(int unread);                                                 // 0x485e90: invented name
    void GetDuplicaHandles(List<DOHandle> *handles);                                    // 0x486b50: invented name
    void OnMasterLost();                                                                // 0x4869b0: invented name
    bool RecoverFromFault(DOHandle master, Generation generation);                      // 0x487100: invented name

    void OnLastReference();                                                             // 0x485830: invented name
    void DropReference(bool strong);                                                    // 0x4860d0: invented name
    void DestroyReference();                                                            // 0x486030: invented name
    void LeaveStore();                                                                  // 0x486180: invented name
    bool RemoveOwn();                                                                   // 0x486400: invented name
    bool Remove();                                                                      // 0x4865a0: invented name
    bool RemoveAsMaster();                                                              // 0x486510: invented name

    // GetDuplicas -- the stations that have a copy. The name is invented.
    ObjectSet *GetDuplicas();                                                           // 0x483e60
    void Send(ObjectSet *stations, Message *message, unsigned int reliable);            // 0x485750: invented name

    bool AddNew();                                                                      // 0x4873a0: invented name
    bool AddDiscovered(Message *message, DOHandle station);                             // 0x4874b0: invented name
    bool AddAgain();                                                                    // 0x4875d0: invented name
    static void ReceiveDataSet(Message *message, DOHandle handle, unsigned char dataSet);   // 0x4876d0
    bool Publish(unsigned int milliseconds);                                            // 0x4878d0: a text names it

    // 0x486600
    static DuplicatedObject *Create(unsigned int classId, DOHandle handle, unsigned int milliseconds);
    static DuplicatedObject *Create(unsigned int classId, unsigned int flags);          // 0x486a90
    static DuplicatedObject *Create(unsigned int classId, DOHandle handle);             // 0x486ab0
    static DuplicatedObject *CreateWellKnown(const DOHandle &handle);                   // 0x486a60: invented name
    static DuplicatedObject *Create(DORequest *request);                                // 0x485880

    void WriteDataSets(Message *message, void *context) {}
    void ReadDataSets(Message *message) {}
    bool Update(DataSet *dataSet, unsigned __int64 time);                                           // 0x483a90
    bool Read(Message *message, unsigned char id);                                      // 0x483a50
    Message *CreateCallMessage(const unsigned short &method);                           // 0x483b20: invented name
    bool SendCall(bool toDuplicas, Message *message);                                    // 0x486190: invented name
    void RemoveFromCachedDuplicationSet(DOHandle station);                              // 0x483f20
    bool Forget(DataSet *dataSet, void *context);                                       // 0x483a60

    // GetClassId -- the number of the class. The name is invented.
    unsigned int GetClassId() const { return m_handle.GetClassId(); }

    // GetClass -- the class of the object. The name is invented.
    DOClass *GetClass() const { return GetDOClass(m_handle.GetClassId()); }

    // GetHandle -- the number of the object. The name is invented.
    DOHandle GetHandle() const
    {
        if (DOHandle(m_handle.GetInstance()) == DOHandle(0)) {
            SignalError(0, 0, 0xe000000e, 0);
            return DOHandle(0);
        }
        return m_handle;
    }

protected:
    unsigned short m_referenceCount;        // +0x04
    unsigned short m_strongReferenceCount;  // +0x06
    DORef m_self;                   // +0x08
    Generation m_generation;        // +0x14
    unsigned short m_flags;         // +0x16
    ObjectSet m_duplicas;           // +0x18
    DOHandle m_handle;              // +0x2c
    ObjectSet m_cachedDuplicas;     // +0x30

    static CriticalSection s_referenceLock;     // 0x1131a678
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_DUPLICATED_OBJECT_H
