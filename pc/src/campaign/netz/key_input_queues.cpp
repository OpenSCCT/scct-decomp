// key_input_queues.cpp -- the keys and turns of a player: the events of the last forty steps
#include "coop_input_events.h"
#include <deque>
#include "../lib/quazal/mem_allocator.h"
#include "../lib/quazal/root_object.h"

namespace Quazal {

// VIEW: these templates are part of step_buffers.h, to be joined with it
const unsigned int STEP_COUNT = 40;         // how many steps a table holds
const unsigned int STEP_LIFE = 20;          // a step is thrown away when the one 20 later is played

// The value of one step, when there is one.
template<class T> class StepSlot {
public:
    StepSlot() { m_bSet = false; }

    bool IsSet() const { return m_bSet; }
    void Clear() { m_bSet = false; }

    // Open -- the value, which counts as set from now on
    T &Open()
    {
        m_bSet = true;
        return m_value;
    }

    bool m_bSet;                // +0x00
    T m_value;                  // +0x04
};

// The slots of the last steps.
template<class T> class StepTable {
public:
    bool IsSetAt(unsigned int step) const { return m_slots[step % STEP_COUNT].IsSet(); }
    void ClearAt(unsigned int step) { m_slots[step % STEP_COUNT].Clear(); }
    T &OpenAt(unsigned int step) { return m_slots[step % STEP_COUNT].Open(); }

    // GetAt -- the value of a step, or 0 when there is none
    T *GetAt(unsigned int step)
    {
        if (m_slots[step % STEP_COUNT].IsSet()) {
            return &m_slots[step % STEP_COUNT].Open();
        }
        return 0;
    }

    StepSlot<T> m_slots[STEP_COUNT];
};

// The last value of a member, when there was one.
template<class T> class LastValue {
public:
    LastValue() { m_bSet = false; }

    T m_value;                  // +0x00
    bool m_bSet;                // +0x04
};

// A table of values. A value is stored only when it differs from the last one.
template<class T> class StepValueTable : public StepTable<T> {
public:
    // Get -- copies the value of a step, when there is one
    bool Get(const unsigned int &step, T &value)
    {
        if (IsSetAt(step)) {
            value = OpenAt(step);
            return true;
        }
        return false;
    }

    void Clear(const unsigned int &step) { ClearAt(step); }

    bool Set(const unsigned int &step, const T &value)
    {
        if (!m_last.m_bSet || m_last.m_value != value) {
            m_last.m_bSet = true;
            m_last.m_value = value;
            OpenAt(step) = value;
        }
        return true;
    }

    LastValue<T> m_last;        // +0x140
};

// A member of a data set with its value of the last steps.
template<class T> class StepValue {
public:
    T m_value;                  // +0x00
    LastValue<T> m_old;         // +0x04
    StepValueTable<T> m_steps;  // +0x0c
};

// The functions of a member that holds one value of a step
#define STEP_VALUE(T, name, member)                                                                                    \
    void Set##name(const T &value, unsigned int step) { member.m_steps.Set(step, value); }                             \
    bool Get##name(T &value, unsigned int step) { return member.m_steps.Get(step, value); }                            \
    bool Play##name(unsigned int step)                                                                                 \
    {                                                                                                                  \
        bool found = member.m_steps.Get(step, member.m_value);                                                         \
        if (step >= STEP_LIFE) {                                                                                       \
            member.m_steps.Clear(step - STEP_LIFE);                                                                    \
        }                                                                                                              \
        return found;                                                                                                  \
    }                                                                                                                  \
    bool Has##name(unsigned int step) { return member.m_steps.IsSetAt(step); }

// A queue on the heap of the library. The second base has no data and takes the four bytes behind the queue.
template<class T> class EventDeque : public std::deque<T, MemAllocator<T> >, public RootObject {
};

// A table of queues. A queue is emptied before its slot is used again.
template<class T> class StepQueueTable : public StepTable<EventDeque<T> > {
public:
    typedef EventDeque<T> Queue;

    ~StepQueueTable()
    {
        for (int i = 0; i < (int)STEP_COUNT; i++) {
            Reset(i);
        }
    }

    bool IsSet(const unsigned int &step) const { return IsSetAt(step); }
    Queue *Get(const unsigned int &step) { return GetAt(step); }

    // IsEmpty -- whether a step has no event
    bool IsEmpty(const unsigned int &step) { return !IsSetAt(step) || OpenAt(step).empty(); }

    // Reset -- throws the events of a step away
    bool Reset(const unsigned int &step)
    {
        if (IsSetAt(step)) {
            OpenAt(step).clear();
            ClearAt(step);
            return true;
        }
        return false;
    }

    // Push -- adds an event to a step
    void Push(const unsigned int &step, const T &event) { OpenAt(step).push_back(event); }
};

// The events of one kind: those that wait and those of the last steps. The names are invented.
template<class T> class QueuedEvents {
public:
    typedef EventDeque<T> Queue;

    // Push -- adds an event to a step
    void Push(const T &event, const unsigned int &step) { m_steps.Push(step, event); }

    unsigned int unk_0;              // +0x000
    unsigned int unk_4;              // +0x004
    Queue m_waiting;                 // +0x008
    StepQueueTable<T> m_steps;       // +0x020
};

// The keys and turns of a player. VIEW: part of KeyInputQueues, to be joined with player_input_definition.h
class KeyInputQueues {
public:
    void PushKey(const CoopKeyEvent &event, const unsigned int &step);
    bool TakeKeys(const unsigned int &step, bool bForget);
    bool ResetKeys(const unsigned int &step);                                   // 0x201d20
    void PushTurn(const CoopTurnEvent &event, const unsigned int &step);
    bool TakeTurns(const unsigned int &step, bool bForget);
    bool ResetTurns(const unsigned int &step);                                  // 0x201d70

    void ReadStep(Message *message, unsigned char used, unsigned int step);
    bool TakeStep(unsigned int step);

    unsigned int unk_0;              // +0x000
    QueuedEvents<CoopKeyEvent> m_keys;   // +0x004
    unsigned int unk_484;            // +0x484
    QueuedEvents<CoopTurnEvent> m_turns; // +0x488
};

// KeyInputQueues::PushKey -- adds a key to a step. The name is invented.
void KeyInputQueues::PushKey(const CoopKeyEvent &event, const unsigned int &step)
{
    m_keys.Push(event, step);
}

// KeyInputQueues::TakeKeys -- makes the keys of a step wait and forgets an old step. The name is invented.
bool KeyInputQueues::TakeKeys(const unsigned int &step, bool bForget)
{
    if (m_keys.m_steps.IsSet(step)) {
        m_keys.m_waiting.insert(m_keys.m_waiting.end(), m_keys.m_steps.Get(step)->begin(),
            m_keys.m_steps.Get(step)->end());
    }
    if (bForget && step >= STEP_LIFE) {
        return ResetKeys(step - STEP_LIFE);
    }
    return true;
}

// KeyInputQueues::PushTurn -- adds a turn to a step. The name is invented.
void KeyInputQueues::PushTurn(const CoopTurnEvent &event, const unsigned int &step)
{
    m_turns.Push(event, step);
}

// KeyInputQueues::TakeTurns -- makes the turns of a step wait and forgets an old step. The name is invented.
bool KeyInputQueues::TakeTurns(const unsigned int &step, bool bForget)
{
    if (m_turns.m_steps.IsSet(step)) {
        m_turns.m_waiting.insert(m_turns.m_waiting.end(), m_turns.m_steps.Get(step)->begin(),
            m_turns.m_steps.Get(step)->end());
    }
    if (bForget && step >= STEP_LIFE) {
        return ResetTurns(step - STEP_LIFE);
    }
    return true;
}

// KeyInputQueues::ReadStep -- takes the events of a step from a message. The name is invented.
void KeyInputQueues::ReadStep(Message *message, unsigned char used, unsigned int step)
{
    unsigned char count;

    if (used & 1) {
        *message >> count;
        ResetKeys(step);
        if (count) {
            StepSlot<EventDeque<CoopKeyEvent> > &slot = m_keys.m_steps.m_slots[step % STEP_COUNT];
            while (count) {
                CoopKeyEvent event;
                *message >> event;
                slot.Open().push_back(event);
                count--;
            }
        }
    }
    if (used & 2) {
        *message >> count;
        ResetTurns(step);
        if (count) {
            StepSlot<EventDeque<CoopTurnEvent> > &slot = m_turns.m_steps.m_slots[step % STEP_COUNT];
            while (count) {
                CoopTurnEvent event;
                *message >> event;
                slot.Open().push_back(event);
                count--;
            }
        }
    }
}

// KeyInputQueues::TakeStep -- makes the events of a step wait, true when both kinds were there. The name is
// invented.
bool KeyInputQueues::TakeStep(unsigned int step)
{
    bool bAll = true;
    bAll &= TakeKeys(step, true);
    bAll &= TakeTurns(step, true);
    return bAll;
}

} // namespace Quazal
