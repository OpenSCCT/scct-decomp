// migration_trace.cpp -- shows the object that a migration concerns
#include "duplicated_object.h"

namespace Quazal {

// VIEW: part of DOCallContext and MigrationContext, to be joined with do_call_context.h
class DOCallContext {
public:
    virtual ~DOCallContext();
    virtual void unk_slot_1();
    virtual void unk_slot_2();
    virtual void unk_slot_3();
    virtual void unk_slot_4();
    virtual void unk_slot_5();
    virtual void unk_slot_6();
    virtual void unk_slot_7();
    virtual void unk_slot_8(int kinds);                                                 // slot 8: 0x4b8830

protected:
    unsigned char unk_04[0x6c];
    DORef m_target;                 // +0x70
};
// VIEW: part of MigrationContext
class MigrationContext : public DOCallContext {
public:
    virtual void unk_slot_8(int kinds);                                                 // slot 8: 0x4b7f70
};

// MigrationContext::unk_slot_8 -- traces the object, then the call. The name is invented.
void MigrationContext::unk_slot_8(int kinds)
{
    m_target.Get()->Trace(kinds);
    DOCallContext::unk_slot_8(kinds);
}

} // namespace Quazal
