// session_data_sets.cpp -- the data sets of a session as text and in messages
#include "session_definition.h"

#include "do_class.h"
#include "message.h"
#include "quazal_string.h"

namespace Quazal {

// UserDefinedState::Describe -- the text of the member. The name is invented.
bool UserDefinedState::Describe(NameQuery *member, String *text)
{
    if (member->GetName() == L"m_uiUserDefinedState") {
        String::Format(text, L"%d", m_state);
        return true;
    }
    return false;
}

// SessionState::Describe -- the text of the member. The name is invented.
bool SessionState::Describe(NameQuery *member, String *text)
{
    if (member->GetName() == L"m_bySessionState") {
        String::Format(text, L"%d", m_state);
        return true;
    }
    return false;
}

// SessionInfo::Write -- appends the members to a message. The name is invented.
void SessionInfo::Write(Message *message, unsigned __int64, bool)
{
    *message << m_master.GetValue();
    message->AppendString(m_name, 0x80);
    *message << m_id;
}

} // namespace Quazal
