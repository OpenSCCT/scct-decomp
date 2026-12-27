// player_input_definition.h -- the part of PlayerInput that its definition gives
#ifndef CAMPAIGN_PLAYER_INPUT_DEFINITION_H
#define CAMPAIGN_PLAYER_INPUT_DEFINITION_H

#include "../lib/quazal/sync_object_definition.h"

class CoopKeyEvent;
class CoopTurnEvent;

namespace Quazal {

class KeyInputQueue;
class TurnInputQueue;
class SoundEventQueue;

Message &operator>>(Message &message, KeyInputQueue &queue);
Message &operator>>(Message &message, TurnInputQueue &queue);
Message &operator>>(Message &message, SoundEventQueue &queue);

// The keys pressed in the last steps. The names are invented.
class KeyInputQueue {
private:
    unsigned int unk_0[0x120];
};

// The keys and the turn of the last steps. The names are invented.
class TurnInputQueue {
private:
    unsigned int unk_0[0x121];
};

// The sound events of the last steps. The names are invented.
class SoundEventQueue {
private:
    unsigned int unk_0[0x120];
};

// The buttons of a player in the last steps. The names are invented.
class ControllerSteps : public DataSet {
public:
    ControllerSteps();

    unsigned int unk_0;              // +0x000
    unsigned int m_buttons0;         // +0x004
    unsigned int unk_8[0x54];        // +0x008
    unsigned int m_buttons1;         // +0x158
    unsigned int unk_15c[0x54];      // +0x15c
};

// The buttons of a player. The names are invented.
class ControllerInput : public ControllerSteps {
public:
    ControllerInput()
    {
        m_buttons1 = 0;
        m_buttons0 = 0;
    }
    ~ControllerInput();

    bool Describe(NameQuery *member, String *text);
    void Write(Message *message, unsigned __int64 time, bool complete);

    // Read -- takes the members from a message. The name is invented.
    void Read(Message *message)
    {
        *message >> m_buttons0;
        *message >> m_buttons1;
    }
};

// The sticks of a player. The names are invented.
class AxisInput : public DataSet {
public:
    AxisInput();
    ~AxisInput();

    bool Describe(NameQuery *member, String *text);
    void Write(Message *message, unsigned __int64 time, bool complete);

    // Read -- takes the members from a message. The name is invented.
    void Read(Message *message)
    {
        *message >> m_axis0;
        *message >> m_axis1;
        *message >> m_axis2;
        *message >> m_axis3;
        *message >> m_axis4;
        *message >> m_axis5;
    }

    unsigned int unk_0;              // +0x000
    float m_axis0;                   // +0x004
    unsigned int unk_8[0x54];        // +0x008
    float m_axis1;                   // +0x158
    unsigned int unk_15c[0x54];      // +0x15c
    float m_axis2;                   // +0x2ac
    unsigned int unk_2b0[0x54];      // +0x2b0
    float m_axis3;                   // +0x400
    unsigned int unk_404[0x54];      // +0x404
    float m_axis4;                   // +0x554
    unsigned int unk_558[0x54];      // +0x558
    float m_axis5;                   // +0x6a8
    unsigned int unk_6ac[0x54];      // +0x6ac
};

// The keys of a player. The names are invented.
class KeyInputQueues : public DataSet {
public:
    KeyInputQueues();
    ~KeyInputQueues();

    bool Describe(NameQuery *member, String *text);
    void Write(Message *message, unsigned __int64 time, bool complete);

    // Read -- takes the members from a message. The name is invented.
    void Read(Message *message)
    {
        *message >> m_queue0;
        *message >> m_queue1;
    }

    unsigned int unk_0;              // +0x000
    KeyInputQueue m_queue0;          // +0x004
    TurnInputQueue m_queue1;         // +0x484
};

// What else a player does. The names are invented.
class MiscInput : public DataSet {
public:
    MiscInput();
    ~MiscInput();

    bool Describe(NameQuery *member, String *text);
    void Write(Message *message, unsigned __int64 time, bool complete);

    // Read -- takes the members from a message. The name is invented.
    void Read(Message *message)
    {
        *message >> m_value;
    }

    unsigned int unk_0;              // +0x000
    unsigned int m_value;            // +0x004
    unsigned int unk_8[0x54];        // +0x008
};

// The sounds a player makes. The names are invented.
class SoundEvents : public DataSet {
public:
    SoundEvents();
    ~SoundEvents();

    bool Describe(NameQuery *member, String *text);
    void Write(Message *message, unsigned __int64 time, bool complete);

    // Read -- takes the members from a message. The name is invented.
    void Read(Message *message)
    {
        *message >> m_queue;
    }

    unsigned int unk_0;              // +0x000
    SoundEventQueue m_queue;         // +0x004
};

// The voice of a player. The names are invented.
class SoundInput : public DataSet {
public:
    SoundInput();
    ~SoundInput();

    bool Describe(NameQuery *member, String *text);
    void Write(Message *message, unsigned __int64 time, bool complete);

    // Read -- takes the members from a message. The name is invented.
    void Read(Message *message)
    {
        *message >> m_value0;
        *message >> m_value1;
    }

    unsigned int unk_0;              // +0x000
    float m_value0;                  // +0x004
    unsigned int unk_8[0x54];        // +0x008
    float m_value1;                  // +0x158
    unsigned int unk_15c[0x54];      // +0x15c
};

// The part of PlayerInput that is made from its definition. The name is invented.
class PlayerInputData : public SyncObject {
public:
    PlayerInputData();
    virtual ~PlayerInputData() {}
    virtual bool IsWellKnown() const { return false; }
    virtual void OnOperation(Operation *operation, int phase);
    virtual bool IsReliable() { return true; }
    virtual void WriteSteps(Message *message, unsigned int first, unsigned int last);
    virtual void ReadSteps(Message *message, unsigned int first, unsigned int last);
    virtual bool unk_slot_18(unsigned int step);
    virtual void unk_slot_20();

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

    ControllerInput m_controllerInput; // +0x48
    AxisInput m_dsAxis;               // +0x2f4
    KeyInputQueues m_dsKeyInputQueues; // +0xaf0
    MiscInput m_misc;                 // +0x13f8
    SoundEvents m_soundEvents;        // +0x1550
    SoundInput m_soundInput;          // +0x19d4
};

// The strings of the library name the class.
class PlayerInput : public PlayerInputData {
public:
    PlayerInput();
    virtual ~PlayerInput();

    // What UInput calls. The names are invented.
    float GetAxis(int key);                                     // 0x1a1760
    double GetPadKey(int key, bool pressed);                    // 0x1a17e0: 1 when it was pressed or released
    void SetAxis(int key, float value);                         // 0x1a2c00
    bool SetPadKey(int key, bool pressed);                      // 0x1a2d50
    bool ReceiveKey(CoopKeyEvent *event);                       // 0x1a2eb0: takes the next one from the queue
    bool ReceiveTurn(CoopTurnEvent *event);                     // 0x1a2f10
    void SetFirstAngle(int value);                              // 0x1a2f70
    void SetSecondAngle(int value);                             // 0x1a2fe0
    void SetWaiting(int value);                                 // 0x1a3060: whether the streamer has to load
    bool SendKey(const CoopKeyEvent *event);                    // 0x1a3b70
    bool SendTurn(const CoopTurnEvent *event);                  // 0x1a3c20
    void ClearReleasedKeys();                                   // 0x137c50
    void ClearPressedKeys();                                    // 0x137ce0
    float GetFirstAngle();                                      // 0x1a1830
    float GetSecondAngle();                                     // 0x1a1840

    int m_player;                     // +0x1c80, the number of the player
    unsigned int unk_1c84;
    unsigned int m_pressedKeys;       // +0x1c88
    unsigned int m_releasedKeys;      // +0x1c8c
};

// The name is invented.
class PlayerInputClass : public DOClassOf<PlayerInputData, SyncObjectClass> {
public:
    PlayerInputClass(unsigned int id) : DOClassOf<PlayerInputData, SyncObjectClass>(id) {}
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

#endif // CAMPAIGN_PLAYER_INPUT_DEFINITION_H
