// player_input_steps_views.h -- the values of a player's input, kept for the last forty steps
#ifndef CAMPAIGN_PLAYER_INPUT_STEPS_VIEWS_H
#define CAMPAIGN_PLAYER_INPUT_STEPS_VIEWS_H

#include "../lib/quazal/message.h"
#include "../lib/quazal/quazal_string.h"

namespace Quazal {

// A member that a debugging query asks for by name. VIEW: to be joined with lib/quazal/do_class.h
class NameQuery {
public:
    const String &GetName() const { return m_name; }

    unsigned int unk_0;              // +0x00
    unsigned int unk_4;              // +0x04
    String m_name;                   // +0x08
};

// Writes a stick's value as text. The name is invented.
bool DescribeValue(const void *value, String *text);                            // 0x1ffcf0

// The value of one step. The names are invented.
template <class T> struct StepSlot {
    bool m_bUsed;                    // +0x00
    T m_value;                       // +0x04

    T Get()
    {
        m_bUsed = true;
        return m_value;
    }
};

// The value of the current step and those of the last forty. The names are invented.
template <class T> class StepValues {
public:
    enum { COUNT = 40, KEPT = 20 };

    StepSlot<T> &SlotOf(unsigned int step) { return m_slots[step % COUNT]; }

    bool IsUsed(unsigned int step) { return m_slots[step % COUNT].m_bUsed; }

    // Get -- the value of a step, when there is one
    bool Get(T *value, unsigned int step)
    {
        if (IsUsed(step)) {
            *value = SlotOf(step).Get();
            return true;
        }
        return false;
    }

    // GetFlag -- the bit that stands for the value, when there is one in the step
    unsigned int GetFlag(unsigned int step, unsigned int flag)
    {
        if (IsUsed(step)) {
            return flag;
        }
        return 0;
    }

    // Take -- makes the value of a step the current one and forgets an old step
    bool Take(unsigned int step)
    {
        bool bFound;
        StepSlot<T> &slot = m_slots[step % COUNT];
        if (slot.m_bUsed) {
            slot.m_bUsed = true;
            m_value = slot.m_value;
            bFound = true;
        } else {
            bFound = false;
        }
        if (step >= KEPT) {
            m_slots[(step - KEPT) % COUNT].m_bUsed = false;
        }
        return bFound;
    }

    T m_value;                       // +0x000
    T unk_4;                        // +0x004
    unsigned int unk_8;              // +0x008
    StepSlot<T> m_slots[COUNT];      // +0x00c
    T m_sent;                        // +0x14c: the value that was stored last
    bool m_bSent;                    // +0x150
};

// The sticks of a player. VIEW: part of AxisInput, to be joined with player_input_definition.h
class AxisInput {
public:
    bool Describe(NameQuery *member, String *text);

    bool GetForward(float *value, unsigned int step);
    bool TakeForward(unsigned int step);
    bool HasForward(unsigned int step);
    bool GetLookUp(float *value, unsigned int step);
    bool TakeLookUp(unsigned int step);
    bool HasLookUp(unsigned int step);
    bool GetR(float *value, unsigned int step);
    bool TakeR(unsigned int step);
    bool HasR(unsigned int step);
    bool GetStrafe(float *value, unsigned int step);
    bool TakeStrafe(unsigned int step);
    bool HasStrafe(unsigned int step);
    bool GetTurn(float *value, unsigned int step);
    bool TakeTurn(unsigned int step);
    bool HasTurn(unsigned int step);
    bool GetU(float *value, unsigned int step);
    bool TakeU(unsigned int step);
    bool HasU(unsigned int step);
    void SetForward(const float &value, unsigned int step);
    void SetLookUp(const float &value, unsigned int step);
    void SetR(const float &value, unsigned int step);
    void SetStrafe(const float &value, unsigned int step);
    void SetTurn(const float &value, unsigned int step);
    void SetU(const float &value, unsigned int step);

    unsigned int GetUsed(unsigned int step);
    void WriteStep(Message *message, unsigned int step);
    void ReadStep(Message *message, unsigned char used, unsigned int step);
    bool TakeStep(unsigned int step);

    unsigned int unk_0;              // +0x000
    StepValues<float> m_forward;     // +0x004
    StepValues<float> m_lookUp;      // +0x158
    StepValues<float> m_r;           // +0x2ac
    StepValues<float> m_strafe;      // +0x400
    StepValues<float> m_turn;        // +0x554
    StepValues<float> m_u;           // +0x6a8
};

} // namespace Quazal

#endif // CAMPAIGN_PLAYER_INPUT_STEPS_VIEWS_H
