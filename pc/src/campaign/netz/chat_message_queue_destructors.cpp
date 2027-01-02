// chat_message_queue_destructors.cpp -- how the objects made from the definition of ChatMessageQueue go away
#include "../lib/quazal/root_do.h"

namespace Quazal {

// VIEW: part of ChatRepData, to be joined with chat_message_queue_definition.h
class ChatRepData : public DataSet {
public:
    ~ChatRepData();

    unsigned int m_messages[0x17];   // +0x00: a SharedList<String>
};

// VIEW: part of ChatMessageQueueData, to be joined with chat_message_queue_definition.h
class ChatMessageQueueData : public RootDO {
public:
    virtual ~ChatMessageQueueData();

    ChatRepData m_repData;       // +0x44
};

// A class between ChatMessageQueueData and ChatMessageQueue that adds no members. The name is invented.
class ChatMessageQueueDO : public ChatMessageQueueData {
public:
    virtual ~ChatMessageQueueDO();
};

// ChatMessageQueueData::~ChatMessageQueueData -- gives the texts and the base object back.
ChatMessageQueueData::~ChatMessageQueueData()
{
}

// ChatMessageQueueDO::~ChatMessageQueueDO -- gives the texts and the base object back.
ChatMessageQueueDO::~ChatMessageQueueDO()
{
}

} // namespace Quazal
