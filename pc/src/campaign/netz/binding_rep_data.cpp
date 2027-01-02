// binding_rep_data.cpp -- the names of the objects that the stations of a co-op session share
#include "../lib/quazal/data_set_operations.h"
#include "../lib/quazal/quazal_string.h"

namespace Quazal {

Message &operator<<(Message &message, const String &text);                      // 0x4a44e0

// The names themselves.
// VIEW: part of BindingRepData, to be joined with binding_array_definition.h
class BindingRepMembers : public DataSet {
public:
    BindingRepMembers();
    ~BindingRepMembers();

    String m_names[0xff];            // +0x00
};

// The names of the shared objects.
// VIEW: part of BindingRepData, to be joined with binding_array_definition.h
class BindingRepData : public BindingRepMembers {
public:
    BindingRepData();
    ~BindingRepData();

    void Write(Message *message, unsigned __int64 time, bool complete);
};

// BindingRepData::Write -- appends all names to a message.
void BindingRepData::Write(Message *message, unsigned __int64 time, bool complete)
{
    for (int i = 0; i < 0xff; i++) {
        *message << m_names[i];
    }
}

// BindingRepMembers::BindingRepMembers -- starts with empty names.
BindingRepMembers::BindingRepMembers()
{
}

// BindingRepMembers::~BindingRepMembers -- gives the names back.
BindingRepMembers::~BindingRepMembers()
{
}

// BindingRepData::~BindingRepData -- gives the names back.
BindingRepData::~BindingRepData()
{
}

// BindingRepData::BindingRepData -- starts with empty names.
BindingRepData::BindingRepData()
{
}

} // namespace Quazal
