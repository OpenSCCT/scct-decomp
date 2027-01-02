// game_information_definition.h -- the part of GameInformation that its definition gives
#ifndef CAMPAIGN_GAME_INFORMATION_DEFINITION_H
#define CAMPAIGN_GAME_INFORMATION_DEFINITION_H

#include "../lib/quazal/root_do.h"

namespace Quazal {

// Rows of values that know how to go into a message. The names are invented.
class LoadOutTable {
public:
    virtual ~LoadOutTable();                                                              // slot 0
    virtual void unk_slot_1();                                                          // slot 1
    virtual void unk_slot_2();                                                          // slot 2
    virtual void unk_slot_3();                                                          // slot 3
    virtual void unk_slot_4();                                                          // slot 4
    virtual void Write(Message *message);                                               // slot 5
    virtual void Read(Message *message);                                                // slot 6

private:
    unsigned int unk_4[0x17];
};

// What the players have chosen for the game. The names are invented.
class GameRepData : public DataSet {
public:
    GameRepData();
    ~GameRepData();

    bool Describe(NameQuery *member, String *text);
    void Write(Message *message, unsigned __int64 time, bool complete);

    // Read -- takes the members from a message. The name is invented.
    void Read(Message *message)
    {
        m_iLoadOutHost.Read(message);
        m_iLoadOutClient.Read(message);
    }

    LoadOutTable m_iLoadOutHost;     // +0x00
    LoadOutTable m_iLoadOutClient;   // +0x60
};

// The part of GameInformation that is made from its definition. The name is invented.
class GameInformationData : public RootDO {
public:
    GameInformationData();
    virtual ~GameInformationData() {}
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

    GameRepData m_repData;            // +0x44
};

// The strings of the library name the class.
class GameInformation : public GameInformationData {
public:
    GameInformation();
    virtual ~GameInformation();
};

// The name is invented.
class GameInformationClass : public DOClassOf<GameInformationData, RootDOClass> {
public:
    GameInformationClass(unsigned int id) : DOClassOf<GameInformationData, RootDOClass>(id) {}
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

#endif // CAMPAIGN_GAME_INFORMATION_DEFINITION_H
