// duplicated_object.h -- an object that exists on several stations, one of which is its master
#ifndef CAMPAIGN_QUAZAL_DUPLICATED_OBJECT_H
#define CAMPAIGN_QUAZAL_DUPLICATED_OBJECT_H

#include <map>

#include "data_set_operations.h"
#include "do_handle.h"
#include "mem_allocator.h"

namespace Quazal {

class CallMethodOperation;
class DOClass;
class RMCContext;

DOClass *GetDOClass(unsigned int classId);                                              // 0x483ac0: invented name

// A counted reference to a duplicated object. DORef.cpp names the class; the members' names are invented.
class DORef {
public:
    DORef();                                                                            // 0x48ebd0
    ~DORef();                                                                           // 0x48ed80

private:
    DuplicatedObject *m_pObject;    // +0x00
    DOHandle m_handle;              // +0x04
    bool m_bStrong;                 // +0x08
};

// The duplicated objects or stations that belong together. The names are invented.
class ObjectSet {
public:
    ObjectSet(unsigned char kind);                                                      // 0x49a470
    virtual ~ObjectSet();                                                               // 0x49a4c0

private:
    typedef std::map<unsigned int, DuplicatedObject *, std::less<unsigned int>,
        MemAllocator<std::pair<const unsigned int, DuplicatedObject *> > > ObjectMap;

    ObjectMap m_objects;            // +0x04
    unsigned char m_kind;           // +0x10
};

// What a station needs to make its copy of an object. The names are invented.
class DORequest {
public:
    // GetHandle -- the number of the object. The name is invented.
    const DOHandle &GetHandle() const { return m_handle; }

private:
    DOHandle m_handle;              // +0x00
    bool m_b4;                      // +0x04
    bool m_bUsed;                   // +0x05
    void *m_pInitialData;           // +0x08
};

// Something that happens to a duplicated object. Its second virtual function gives the kind. The names are invented.
class Operation {
public:
    enum Phase { BEFORE = 0, AFTER = 1 };

    virtual ~Operation();                                                               // slot 0
    virtual int GetKind();                                                              // slot 1
    virtual const wchar_t *GetName();                                                   // slot 2
    virtual void Trace();                                                               // slot 3
    virtual void unk_slot_4(void *, void *);                                            // slot 4
    virtual void unk_slot_5(void *);                                                    // slot 5
    virtual int unk_slot_6();                                                           // slot 6
    virtual bool Concerns(unsigned char dataSet);                                       // slot 7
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
    virtual int unk_slot_5(int);                                                        // slot 5: 0x483ec0
    virtual void OnOperation(Operation *, int) {}                                       // slot 6: 0x483e90
    virtual void unk_slot_7(Operation *operation);                                      // slot 7: 0x485930
    virtual void unk_slot_8(Operation *) {}                                             // slot 8: 0x483ea0
    virtual void unk_slot_9(Operation *) {}                                             // slot 9: 0x483eb0
    virtual float unk_slot_10() { return 0.0f; }                                        // slot 10: 0x19cd30
    virtual int unk_slot_11(int);                                                       // slot 11: 0x484fd0
    virtual void unk_slot_12(int) {}                                                    // slot 12: 0x19cd40
    virtual bool IsReliable() { return true; }                                          // slot 13
    virtual bool unk_slot_14() { return false; }                                        // slot 14: 0x19cd50
    virtual void unk_slot_15(int, int, int) {}                                          // slot 15: 0x19cd60

    static DuplicatedObject *Create(unsigned int classId, unsigned int flags);          // 0x486a90
    static DuplicatedObject *Create(unsigned int classId, DOHandle handle);             // 0x486ab0
    static DuplicatedObject *Create(DORequest *request);                                // 0x485880

    void WriteDataSets(Message *message, void *context) {}
    void ReadDataSets(Message *message) {}
    bool Update(DataSet *dataSet, Time time);                                           // 0x483a90
    bool Read(Message *message, unsigned char id);                                      // 0x483a50
    bool Forget(DataSet *dataSet, void *context);                                       // 0x483a60

    // GetClass -- the class of the object. The name is invented.
    DOClass *GetClass() const { return GetDOClass(m_handle.GetClassId()); }

    // GetHandle -- the number of the object. The name is invented.
    DOHandle GetHandle() const
    {
        if (m_handle.GetInstance() == 0) {
            SignalError(0, 0, 0xe000000e, 0);
            return DOHandle(0);
        }
        return m_handle;
    }

protected:
    unsigned short m_us4;           // +0x04
    unsigned short m_us6;           // +0x06
    DORef m_self;                   // +0x08
    bool m_b14;                     // +0x14
    unsigned short m_flags;         // +0x16
    ObjectSet m_duplicas;           // +0x18
    DOHandle m_handle;              // +0x2c
    ObjectSet m_cachedDuplicas;     // +0x30
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_DUPLICATED_OBJECT_H
