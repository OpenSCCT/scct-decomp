// chat_message_queue_definition.h -- the part of ChatMessageQueue that its definition gives
#ifndef CAMPAIGN_CHAT_MESSAGE_QUEUE_DEFINITION_H
#define CAMPAIGN_CHAT_MESSAGE_QUEUE_DEFINITION_H

#include "../lib/quazal/root_do.h"

namespace Quazal {

// Rows of values that know how to go into a message. The names are invented.
class MessageTable {
public:
    virtual ~MessageTable();                                                              // slot 0
    virtual void unk_slot_1();                                                          // slot 1
    virtual void unk_slot_2();                                                          // slot 2
    virtual void unk_slot_3();                                                          // slot 3
    virtual void unk_slot_4();                                                          // slot 4
    virtual void Write(Message *message);                                               // slot 5
    virtual void Read(Message *message);                                                // slot 6

private:
    unsigned int unk_4[0x14];
};

// The messages that have not been shown yet. The names are invented.
class ChatRepData : public DataSet {
public:
    ChatRepData();
    ~ChatRepData();

    bool Describe(NameQuery *member, String *text);
    void Write(Message *message, unsigned __int64 time, bool complete);

    // Read -- takes the members from a message. The name is invented.
    void Read(Message *message)
    {
        m_messages.Read(message);
    }

    MessageTable m_messages;         // +0x00
};

// The part of ChatMessageQueue that is made from its definition. The name is invented.
class ChatMessageQueueData : public RootDO {
public:
    ChatMessageQueueData();
    virtual ~ChatMessageQueueData() {}
    virtual bool IsWellKnown() const { return true; }
    virtual void OnOperation(Operation *operation, int phase);
    virtual bool IsReliable() { return false; }

    static DuplicatedObject *Create(unsigned int flags);
    static DuplicatedObject *Create(DOHandle handle);
    static DuplicatedObject *Create(DORequest *request);
    static DOHandle GetNewHandle();
    static void unk_nothing();

    void WriteDataSets(Message *message, void *context);
    void ReadDataSets(Message *message);
    bool Update(DataSet *dataSet, const unsigned __int64 &time);
    bool Read(Message *message, unsigned char id);
    bool Forget(DataSet *dataSet, void *context);

    ChatRepData m_repData;            // +0x44
};

// The strings of the library name the class.
class ChatMessageQueue : public ChatMessageQueueData {
public:
    ChatMessageQueue();
    virtual ~ChatMessageQueue();

private:
    unsigned int unk_98[2];
};

// The name is invented.
class ChatMessageQueueClass : public DOClassOf<ChatMessageQueueData, RootDOClass> {
public:
    ChatMessageQueueClass(unsigned int id) : DOClassOf<ChatMessageQueueData, RootDOClass>(id) {}
    virtual void AddDataSets(int remove);
    virtual DuplicatedObject *Create();
    virtual void Delete(DuplicatedObject *object);
    virtual bool unk_slot_5(DuplicatedObject *object);
    virtual bool unk_slot_6(DuplicatedObject *object, int value);
    virtual void Trace(DuplicatedObject *object, unsigned int flags);
    virtual bool IsA(unsigned int classId);
    virtual const wchar_t *GetName();
    virtual bool DescribeMember(DuplicatedObject *object, NameQuery *dataSet, NameQuery *member,
        String *text);
    virtual bool DispatchMessage(DuplicatedObject *object, unsigned short method, Message *message);
    virtual bool DispatchCall(CallMethodOperation *operation);
    virtual bool DispatchResult(RMCContext *context);
    virtual void unk_slot_22(int a, int b, int c);

    static void Register(unsigned int id);

    static unsigned int s_id;
};

} // namespace Quazal

#endif // CAMPAIGN_CHAT_MESSAGE_QUEUE_DEFINITION_H
