// context_variable_class.h -- a global variable that has a value of its own in every context
#ifndef CAMPAIGN_QUAZAL_CONTEXT_VARIABLE_CLASS_H
#define CAMPAIGN_QUAZAL_CONTEXT_VARIABLE_CLASS_H

#define CAMPAIGN_QUAZAL_PSEUDO_GLOBAL_VARIABLE_H    // this header takes the place of the other one

// The path of the original header, as the including source file reached it.
#ifndef CONTEXT_VARIABLE_FILE
#define CONTEXT_VARIABLE_FILE L"..\\Core/PseudoGlobalVariable.h"
#endif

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
// VIEW: PseudoGlobalVariable with all its members, to be joined with pseudo_global_variable.h
template<class T> class PseudoGlobalVariable : public PseudoGlobalVariableRoot {
public:
    // PseudoGlobalVariable -- a variable with its default value, known to the list of all variables.
    PseudoGlobalVariable(const T &value)
    {
        m_default = value;
        m_value = m_default;
        m_values = 0;
        PseudoGlobalVariableList::s_list.Add(this);
        if (s_contextCount > 1) {
            AllocateContexts();
        }
    }

    virtual ~PseudoGlobalVariable();

    // AllocateContexts -- makes room for the values of all contexts. The name is invented.
    virtual void AllocateContexts()
    {
        if (s_contextCount == 0xffffffff) {
            new T[s_contextCount];
        }
        m_values = (T *)AllocateBlock(s_contextCount * sizeof(T), CONTEXT_VARIABLE_FILE, 0x77, ALLOC_TABLE);
        for (unsigned int i = 0; i < s_contextCount; i++) {
            ::new ((void *)(m_values + i)) T(m_default);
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

    // GetAt -- the value in one context. The name is invented.
    T &GetAt(unsigned int context)
    {
        if (context == 0) {
            return m_value;
        }
        return m_values[context];
    }

    // SetAt -- stores the value of one context. The name is invented.
    void SetAt(unsigned int context, const T &value)
    {
        if (context == 0) {
            m_value = value;
        } else {
            m_values[context] = value;
        }
    }

    // Get -- the value in the current context.
    T &Get()
    {
        unsigned int context = Context::GetCurrent();
        if (context == 0) {
            return m_value;
        }
        return m_values[context];
    }

    // PseudoGlobalVariable::operator= -- stores the value of the current context.
    PseudoGlobalVariable &operator=(const T &value)
    {
        SetAt(Context::GetCurrent(), value);
        return *this;
    }

private:
    T *m_values;                    // +0x08: one for each context
    T m_value;                      // +0x0c: used in context 0
    T m_default;
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_CONTEXT_VARIABLE_CLASS_H
