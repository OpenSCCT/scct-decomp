// instance_table.h -- one set of the library's singletons for each context of the Quazal Net-Z library
#ifndef CAMPAIGN_QUAZAL_INSTANCE_TABLE_H
#define CAMPAIGN_QUAZAL_INSTANCE_TABLE_H

#include "root_object.h"

namespace Quazal {

// The contexts of a program. The names are invented.
namespace Context {
    enum { ACTIVE_CONTEXT = 0 };

    unsigned int GetCurrent();                  // 0x498f30
    void SetCurrent(unsigned int context);      // 0x498f20
    void Switch(unsigned int context);          // 0x498ef0
    bool IsValid(unsigned int context);         // 0x498e80
    unsigned int GetHighest();                  // 0x498d50
}

// What the table keeps about one singleton. The names are invented.
class InstanceControl : public RootObject {
public:
    // The places in the table.
    enum Index {
        INDEX_CORE = 4,
        INDEX_SESSION_DISCOVERY = 6
    };

    virtual ~InstanceControl();                 // slot 0

    void *GetInstance() const { return m_pInstance; }

private:
    unsigned int unk_04;            // +0x04
    unsigned int unk_08;            // +0x08
    void *m_pInstance;              // +0x0c
};

// InstanceTable.cpp names the class; its members' names are invented.
class InstanceTable {
public:
    InstanceControl *Get(unsigned int index, unsigned int context);     // 0x61930

    // The singleton with this index in the current context, or 0.
    static void *GetInstance(unsigned int index)
    {
        InstanceControl *control = s_table.Get(index, Context::GetCurrent());
        if (control == 0) {
            return 0;
        }
        return control->GetInstance();
    }

private:
    static InstanceTable s_table;   // 0x1131b110
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_INSTANCE_TABLE_H
