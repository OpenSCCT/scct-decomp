// pseudo_global_variable.h -- a global variable that has a value of its own in every context
#ifndef CAMPAIGN_QUAZAL_PSEUDO_GLOBAL_VARIABLE_H
#define CAMPAIGN_QUAZAL_PSEUDO_GLOBAL_VARIABLE_H

#include "instance_table.h"
#include "memory_manager.h"
#include "root_object.h"

namespace Quazal {

// What all such variables have in common. The names are invented.
class PseudoGlobalVariableRoot : public RootObject {
public:
    PseudoGlobalVariableRoot();                                                         // 0x4ad360
    virtual ~PseudoGlobalVariableRoot();                                                // slot 0
    virtual void AllocateContexts() = 0;                                                // slot 1
    virtual void FreeContexts() = 0;                                                    // slot 2
    virtual void ResetContext(unsigned int context) = 0;                                // slot 3
    virtual PseudoGlobalVariableRoot *GetNext() const { return m_pNext; }               // slot 4: 0x482320
    virtual void SetNext(PseudoGlobalVariableRoot *next) { m_pNext = next; }            // slot 5: 0x482330

    static void Allocate(unsigned int count);                                           // 0x4ad380
    static void Free();                                                                 // 0x4ad3a0
    static void ResetAll(unsigned int context);                                         // 0x4ad3c0
    static unsigned int GetContextCount();                                              // 0x4ad3d0

    static unsigned int s_contextCount;                                                 // 0x111ca7c8

private:
    PseudoGlobalVariableRoot *m_pNext;      // +0x04
};

// All such variables. The names are invented.
class PseudoGlobalVariableList {
public:
    PseudoGlobalVariableList() {}                                                       // 0x4ad400

    void Add(PseudoGlobalVariableRoot *variable);                                       // 0x4ad420
    void Remove(PseudoGlobalVariableRoot *variable);                                    // 0x4ad480
    static PseudoGlobalVariableRoot *Get(unsigned int index);                           // 0x4ad4f0
    static unsigned int Find(PseudoGlobalVariableRoot *variable);                       // 0x4ad510
    void AllocateContexts();                                                            // 0x4ad540
    void FreeContexts();                                                                // 0x4ad570
    void ResetContext(unsigned int context);                                            // 0x4ad5a0
    unsigned int GetCount();                                                            // 0x4ad5d0

    virtual ~PseudoGlobalVariableList() {}                                              // slot 0

    static PseudoGlobalVariableList s_list;             // 0x1131b188

private:
    static PseudoGlobalVariableRoot *s_pFirst;          // 0x1131b18c
    static unsigned int s_count;                        // 0x1131b190
};

// PseudoGlobalVariable.h names the class. The members' names are invented.
template<class T> class PseudoGlobalVariable : public PseudoGlobalVariableRoot {
public:
    // AllocateContexts -- makes room for the values of all contexts. The name is invented.
    virtual void AllocateContexts()
    {
        m_values = (T *)AllocateBlock(s_contextCount * sizeof(T), L"..\\Core/PseudoGlobalVariable.h", 0x77,
            ALLOC_TABLE);
        for (unsigned int i = 0; i < s_contextCount; i++) {
            new ((void *)(m_values + i)) T(m_default);
        }
    }

    // FreeContexts -- gives the values of all contexts back. The name is invented.
    virtual void FreeContexts()
    {
        if (m_values != 0) {
            for (unsigned int i = 0; i < s_contextCount; i++) {
                m_values[i].~T();
            }
            MemoryManager::Release(MemoryManager::GetDefault(), m_values, ALLOC_TABLE);
            m_values = 0;
        }
    }

    // ResetContext -- gives one context the default value again. The name is invented.
    virtual void ResetContext(unsigned int context) { m_values[context] = m_default; }

    // Get -- the value in the current context.
    T &Get()
    {
        unsigned int context = Context::GetCurrent();
        if (context == 0) {
            return m_value;
        }
        return m_values[context];
    }

private:
    T *m_values;                    // +0x08: one for each context
    T m_value;                      // +0x0c: used in context 0
    T m_default;
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_PSEUDO_GLOBAL_VARIABLE_H
