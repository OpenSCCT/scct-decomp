// do_class.h -- the description of a class of duplicated objects
#ifndef CAMPAIGN_QUAZAL_DO_CLASS_H
#define CAMPAIGN_QUAZAL_DO_CLASS_H

#include "duplicated_object.h"
#include "quazal_string.h"

namespace Quazal {

// The name of a data set, or of a member of one, that a watcher asks for. The names are invented.
class NameQuery {
public:
    // GetName -- the name. The name of the function is invented.
    const String &GetName() const { return m_name; }                                    // 0x19c7e0

private:
    unsigned int unk_0;             // +0x00
    unsigned int unk_4;             // +0x04
    String m_name;                  // +0x08
};

// DOClass.cpp names the class. The members' names are invented.
class DOClass : public RootObject {
public:
    enum { ROOT = 1 };

    DOClass(unsigned int id);                                                           // 0x4a0670
    virtual ~DOClass();                                                                 // slot 0: 0x4a05d0
    virtual int unk_slot_1() { return 0; }                                              // slot 1: 0x19c900
    virtual void AddDataSets(int remove);                                               // slot 2: 0x49f0c0
    virtual DuplicatedObject *Create() = 0;                                             // slot 3
    virtual void Delete(DuplicatedObject *object) = 0;                                  // slot 4
    virtual bool unk_slot_5(DuplicatedObject *object) = 0;                              // slot 5
    virtual bool unk_slot_6(DuplicatedObject *object, int value) = 0;                   // slot 6
    virtual void Trace(DuplicatedObject *object, unsigned int flags) = 0;                    // slot 7
    virtual int unk_slot_8(int, int);                                                   // slot 8: 0x49f090
    virtual void unk_slot_9(int, int, int);                                             // slot 9: 0x49f0a0
    virtual void WriteDataSets(DuplicatedObject *object, void *context, Message *message) = 0;  // slot 10
    virtual void ReadDataSets(DuplicatedObject *object, Message *message) = 0;          // slot 11
    virtual bool Read(DuplicatedObject *object, Message *message, unsigned char id) = 0;        // slot 12
    virtual bool Update(DuplicatedObject *object, DataSet *dataSet, const unsigned __int64 &time) = 0;      // slot 13
    virtual bool Forget(DuplicatedObject *object, DataSet *dataSet, void *context) = 0; // slot 14
    virtual bool IsA(unsigned int classId) { return classId == ROOT ? true : false; }   // slot 15: 0x19c910
    virtual const wchar_t *GetName() = 0;                                               // slot 16
    // slot 17: 0x19c920
    virtual bool DescribeMember(DuplicatedObject *, NameQuery *, NameQuery *, String *) { return false; }
    // slot 18: 0x19c930
    virtual bool DispatchMessage(DuplicatedObject *, unsigned short, Message *) { return false; }
    virtual bool DispatchCall(CallMethodOperation *) { return false; }                  // slot 19: 0x19c940
    virtual bool DispatchResult(RMCContext *) { return false; }                         // slot 20: 0x19c950
    virtual bool HasId(unsigned int classId);                                           // slot 21: 0x4a0660
    virtual void unk_slot_22(int, int, int);                                            // slot 22: 0x49f0d0

    unsigned int GetId() const { return m_id; }                                         // invented name
    void Register();                                                                    // 0x49f080
    void RemoveDataSets();                                                              // 0x49f0b0: invented name
    bool HasRemoteIDGenerator();                                                        // 0x49f850: invented name
    DOHandle GetNewHandle();                                                            // 0x49f130
    bool CreateIDGenerator();                                                           // 0x49f170: invented name
    bool GetNewInstance(unsigned int *instance, unsigned int milliseconds);             // 0x49f8e0: invented name
    bool ReserveInstances(unsigned int first);                                          // 0x49f9e0: invented name

    static int unk_10d9f030(unsigned int classId);                                      // 0x49f030
    static DOClass *Find(unsigned int classId);                                         // 0x49f0e0: invented name
    void AddDataSet(unsigned char id);                                                  // 0x4a04c0

    // GetDataSet -- the entry for one of the data sets. The name is invented.
    DataSetEntry *GetDataSet(unsigned char id)                                          // 0x19d110
    {
        DataSetMap::iterator entry = m_dataSets.find(id);
        return (*entry).second;
    }

    enum { NO_INSTANCE = 0xffffffff, LAST_INSTANCE = 0x3ffffe };

protected:
    typedef std::map<unsigned char, DataSetEntry *, std::less<unsigned char>,
        MemAllocator<std::pair<const unsigned char, DataSetEntry *> > > DataSetMap;

    unsigned int m_id;              // +0x04
    unsigned int m_nextInstance;    // +0x08
    DataSetMap m_dataSets;          // +0x0c
};

// Passes what a class does with its objects on to the type of the objects. The names are invented.
template<class Object, class Base> class DOClassOf : public Base {
public:
    DOClassOf(unsigned int id) : Base(id) {}
    virtual ~DOClassOf() {}

    virtual void WriteDataSets(DuplicatedObject *object, void *context, Message *message)
    {
        ((Object *)object)->WriteDataSets(message, context);
    }

    virtual void ReadDataSets(DuplicatedObject *object, Message *message)
    {
        ((Object *)object)->ReadDataSets(message);
    }

    virtual bool Read(DuplicatedObject *object, Message *message, unsigned char id)
    {
        return ((Object *)object)->Read(message, id);
    }

    virtual bool Update(DuplicatedObject *object, DataSet *dataSet, const unsigned __int64 &time)
    {
        return ((Object *)object)->Update(dataSet, time);
    }

    virtual bool Forget(DuplicatedObject *object, DataSet *dataSet, void *context)
    {
        return ((Object *)object)->Forget(dataSet, context);
    }

    virtual bool HasId(unsigned int classId) { return classId == m_id ? true : false; }
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_DO_CLASS_H
