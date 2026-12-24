// instance_table.h -- one set of the library's singletons for each context of the Quazal Net-Z library
#ifndef CAMPAIGN_QUAZAL_INSTANCE_TABLE_H
#define CAMPAIGN_QUAZAL_INSTANCE_TABLE_H

#include "critical_section.h"
#include "root_object.h"
#include "vector.h"

namespace Quazal {

class InstanceControl;

// The contexts of a program. The names are invented.
namespace Context {
    unsigned int GetCurrent();                  // 0x498f30
    void SetCurrent(unsigned int context);      // 0x498f20
    bool Switch(unsigned int context);          // 0x498ef0
    unsigned int Create();                      // 0x498c40
    bool Delete(unsigned int context);          // 0x498c80
    void Allocate(unsigned int count);          // 0x498cd0
    void Free();                                // 0x498d10
    bool IsValid(unsigned int context);         // 0x498e80
    unsigned int GetHighest();                  // 0x498d50

    extern bool g_bSeveral;                     // 0x111ca734: the program uses more than one context
}

class InstanceControlRoot;

// The singletons of one context. The names are invented.
class InstanceContext : public RootObject {
public:
    enum { INSTANCE_COUNT = 8 };

    InstanceContext();                                                                  // 0x498ab0
    InstanceContext(InstanceControlRoot *control, unsigned int index);                  // 0x498ad0
    ~InstanceContext();                                                                 // 0x4989e0

    void Clear();                                                                       // 0x4989c0
    bool Add(InstanceControlRoot *control, unsigned int index);                         // 0x498a00
    bool Remove(InstanceControlRoot *control, unsigned int index);                      // 0x498a50
    InstanceControlRoot *Get(unsigned int index);                                       // 0x498a80

    // IsReady -- whether the constructor has succeeded. The name is invented.
    bool IsReady() const { return m_bReady; }                                           // 0x4c75e0

private:
    InstanceControlRoot *m_controls[INSTANCE_COUNT];    // +0x00
    bool m_bReady;                  // +0x20
};

// The singletons of all contexts. InstanceTable.cpp names the class; its members' names are invented.
class InstanceTable : public InstanceContext {
public:
    enum { NO_CONTEXT = 0xffff };

    InstanceTable() : m_pContexts(0) {}                                                 // 0x4c75f0
    ~InstanceTable() {}                                                                 // 0x4c7610

    unsigned int GetHighestContext();                                                   // 0x4c7710
    unsigned int CreateContext();                                                       // 0x4c7870
    bool DeleteContext(unsigned int context);                                           // 0x4c7910
    bool AddTo(InstanceControlRoot *control, unsigned int index, unsigned int context);         // 0x4c7980
    bool RemoveFrom(InstanceControlRoot *control, unsigned int index, unsigned int context);    // 0x4c79f0
    unsigned int FindContext(InstanceControlRoot *control, unsigned int index);         // 0x4c7a20
    bool Add(InstanceControlRoot *control, unsigned int index, unsigned int context);   // 0x4c7ba0
    void Remove(InstanceControlRoot *control, unsigned int index, unsigned int context);        // 0x4c7be0
    void FreeContexts();                                                                // 0x4c7ce0
    void AllocateContexts(unsigned int count);                                          // 0x4c7e90

    // HasContext -- whether the context exists. The name is invented.
    bool HasContext(unsigned int context)                                               // 0x498e40
    {
        if (context == 0) {
            return true;
        }
        if (context < m_pContexts->size() && (*m_pContexts)[context] != 0) {
            return true;
        }
        return false;
    }

    InstanceControl *Get(unsigned int index, unsigned int context);                     // 0x61930

    // GetControl -- the entry with this index in the current context. The name is invented.
    static InstanceControl *GetControl(unsigned int index) { return s_table.Get(index, Context::GetCurrent()); }

    // The singleton with this index in the current context, or 0.
    static void *GetInstance(unsigned int index);

    static InstanceTable s_table;   // 0x1131b110

    Vector<InstanceContext *> *m_pContexts;             // +0x24
    bool m_bSeveral;                // +0x28: guess, contexts can be switched
};

// What the table keeps about one singleton. The names are invented.
class InstanceControlRoot : public RootObject {
public:
    InstanceControlRoot(unsigned int index, unsigned int context);                      // 0x498b40
    virtual ~InstanceControlRoot();                                                     // slot 0: 0x498bb0

    void SetInstance(void *instance);                                                   // 0x498c00
    void *GetInstance() const { return m_pInstance; }

    static unsigned int FindContext(InstanceControlRoot *control, unsigned int index);  // 0x498d90

    static CriticalSection s_lock;  // 0x1131a694

private:
    unsigned int m_context;         // +0x04
    unsigned int m_index;           // +0x08
    void *m_pInstance;              // +0x0c
    bool m_bAdded;                  // +0x10
};

// The same for the first context. The names are invented.
class InstanceControl : public InstanceControlRoot {
public:
    // The places in the table.
    enum Index {
        INDEX_ROOT_TRANSPORT = 1,
        INDEX_OBJECT_DIRECTORY = 2,
        INDEX_CORE = 4,
        INDEX_OPERATION_FILTER = 5,
        INDEX_SESSION_DISCOVERY = 6
    };

    InstanceControl(unsigned int index);                                                // 0x498fa0
    virtual ~InstanceControl();                                                         // slot 0: 0x498ee0
};

inline void *InstanceTable::GetInstance(unsigned int index)
{
    InstanceControl *control = s_table.Get(index, Context::GetCurrent());
    if (control != 0) {
        return control->GetInstance();
    }
    return 0;
}

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_INSTANCE_TABLE_H
