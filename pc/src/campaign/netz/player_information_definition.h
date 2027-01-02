// player_information_definition.h -- the part of PlayerInformation that its definition gives
#ifndef CAMPAIGN_PLAYER_INFORMATION_DEFINITION_H
#define CAMPAIGN_PLAYER_INFORMATION_DEFINITION_H

#include "../lib/quazal/quazal_string.h"
#include "../lib/quazal/remote_call.h"
#include "../lib/quazal/root_do.h"

namespace Quazal {

// What every station has to know of a player. The names are invented.
class PlayerRepData : public DataSet {
public:
    PlayerRepData();
    ~PlayerRepData();

    bool Describe(NameQuery *member, String *text);
    void Write(Message *message, unsigned __int64 time, bool complete);

    // Read -- takes the members from a message. The name is invented.
    void Read(Message *message)
    {
        int i;
        for (i = 0; i < 0x11; i++) {
            *message >> m_statistics[i];
        }
        *message >> m_b44;
        *message >> m_b45;
        *message >> m_b46;
        *message >> m_b47;
        *message >> m_b48;
        *message >> m_b49;
        *message >> m_b4a;
        *message >> m_b4b;
        for (i = 0; i < 0x14; i++) {
            *message >> m_uc4c[i];
        }
        for (i = 0; i < 0x10; i++) {
            *message >> m_uc60[i];
        }
        *message >> m_uc70;
        *message >> m_uc71;
        *message >> m_i74;
        *message >> m_i78;
        *message >> m_i7c;
        *message >> m_i80;
        *message >> m_text84;
        *message >> m_text88;
        *message >> m_text8c;
        *message >> m_b90;
    }

    int m_statistics[0x11];          // +0x00
    bool m_b44;                      // +0x44
    bool m_b45;                      // +0x45
    bool m_b46;                      // +0x46
    bool m_b47;                      // +0x47
    bool m_b48;                      // +0x48
    bool m_b49;                      // +0x49
    bool m_b4a;                      // +0x4a
    bool m_b4b;                      // +0x4b
    unsigned char m_uc4c[0x14];      // +0x4c
    unsigned char m_uc60[0x10];      // +0x60
    unsigned char m_uc70;            // +0x70
    unsigned char m_uc71;            // +0x71
    int m_i74;                       // +0x74
    int m_i78;                       // +0x78
    int m_i7c;                       // +0x7c
    int m_i80;                       // +0x80
    String m_text84;                 // +0x84
    String m_text88;                 // +0x88
    String m_text8c;                 // +0x8c
    bool m_b90;                      // +0x90
};

// The part of PlayerInformation that is made from its definition. The name is invented.
class PlayerInformationData : public RootDO {
public:
    PlayerInformationData();
    virtual ~PlayerInformationData() {}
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

    bool CallKick(RMCContext *context);
    void DispatchKick(CallMethodOperation *operation);
    static void ReadKick(RMCContext *context);
    void Kick();

    PlayerRepData m_repData;          // +0x44
};

// The strings of the library name the class.
class PlayerInformation : public PlayerInformationData {
public:
    PlayerInformation();
    virtual ~PlayerInformation();
};

// The name is invented.
class PlayerInformationClass : public DOClassOf<PlayerInformationData, RootDOClass> {
public:
    PlayerInformationClass(unsigned int id);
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

private:
    unsigned short m_kick;                          // number of the method
};

} // namespace Quazal

#endif // CAMPAIGN_PLAYER_INFORMATION_DEFINITION_H
