// chat_rep_data.cpp -- the messages of a co-op session that have not been shown yet
#include "../lib/quazal/root_do.h"
#include "shared_list.h"

namespace Quazal {

// The list of ChatMessageQueue.
// VIEW: part of ChatRepData, to be joined with chat_message_queue_definition.h
class ChatRepMembers : public DataSet {
public:
    ChatRepMembers();
    ~ChatRepMembers();

    SharedList<String> m_vQueuedChatMessage; // +0x00: the name is a string of Describe
};

// The messages that have not been shown yet.
// VIEW: part of ChatRepData, to be joined with chat_message_queue_definition.h
class ChatRepData : public ChatRepMembers {
public:
    ChatRepData();
    ~ChatRepData();

    bool Describe(NameQuery *member, String *text);
};

// ChatRepData::Describe -- looks a member up by its name. Lists have no text form, the result is always false.
bool ChatRepData::Describe(NameQuery *member, String *text)
{
    if (member->GetName() == L"m_vQueuedChatMessage") {
        return false;
    }
    return false;
}

// ChatRepMembers::~ChatRepMembers -- gives the texts back.
ChatRepMembers::~ChatRepMembers()
{
}

// ChatRepData::~ChatRepData -- gives the texts back.
ChatRepData::~ChatRepData()
{
}

// ChatRepMembers::ChatRepMembers -- starts without a message.
ChatRepMembers::ChatRepMembers()
{
}

// ChatRepData::ChatRepData -- starts without a message.
ChatRepData::ChatRepData()
{
}

} // namespace Quazal
