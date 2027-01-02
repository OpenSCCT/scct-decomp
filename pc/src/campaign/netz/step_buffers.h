// step_buffers.h -- what the data sets of a co-op session keep for each of the last 40 steps
//
// Both kinds of data set read it: those that hold one value of a step and those that hold all the
// events of a step. The names are invented, the library names none of these classes.
#ifndef CAMPAIGN_NETZ_STEP_BUFFERS_H
#define CAMPAIGN_NETZ_STEP_BUFFERS_H

#include <deque>
#include "../lib/quazal/data_set_operations.h"
#include "../lib/quazal/do_class.h"
#include "../lib/quazal/mem_allocator.h"
#include "../lib/quazal/message.h"
#include "../lib/quazal/quazal_string.h"

namespace Quazal {

const unsigned int STEP_COUNT = 40;         // how many steps a table holds
const unsigned int STEP_LIFE = 20;          // a step is thrown away when the one 20 later is played

// WriteValue -- puts one member of a data set into a message
template<class T> inline void WriteValue(Message *message, const T &value)
{
    *message << value;
}

// ReadValue -- the same from a message
template<class T> inline void ReadValue(Message *message, T &value)
{
    *message >> value;
}

// DescribeValue -- writes a member as text
inline bool DescribeValue(const unsigned int &value, String *text)
{
    String::Format(text, L"%d", value);
    return true;
}

// DescribeValue -- the same for a number with a fraction
inline bool DescribeValue(const float &value, String *text)
{
    String::Format(text, L"%f", value);
    return true;
}

// DescribeValue -- an event has no text
template<class T> inline bool DescribeValue(const T &, String *)
{
    return false;
}

// WriteEvent -- puts one event of a queue into a message
template<class T> inline void WriteEvent(Message *message, const T &event)
{
    *message << event;
}

// The value of one step, when there is one.
template<class T> class StepSlot {
public:
    // StepSlot -- a slot without a value
    StepSlot() { m_bSet = false; }

    // IsSet -- whether the step has a value
    bool IsSet() const { return m_bSet; }

    // Clear -- forgets the value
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
    // IsSetAt -- whether a step has a value
    bool IsSetAt(unsigned int step) const { return m_slots[step % STEP_COUNT].IsSet(); }

    // ClearAt -- forgets the value of a step
    void ClearAt(unsigned int step) { m_slots[step % STEP_COUNT].Clear(); }

    // OpenAt -- the value of a step, which counts as set from now on
    T &OpenAt(unsigned int step) { return m_slots[step % STEP_COUNT].Open(); }

    // GetAt -- the value of a step, or 0 when there is none
    T *GetAt(unsigned int step)
    {
        if (IsSetAt(step)) {
            return &OpenAt(step);
        }
        return 0;
    }

    StepSlot<T> m_slots[STEP_COUNT];
};

// The last value of a member, when there was one.
template<class T> class LastValue {
public:
    // LastValue -- nothing was stored yet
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

    // Clear -- forgets the value of a step
    void Clear(const unsigned int &step) { ClearAt(step); }

    // Set -- stores the value of a step when it is not the last one again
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

// The functions of a member that holds one value of a step: SetX stores it, GetX copies it, PlayX
// makes it the value of the member and throws an old step away, HasX tells whether there is one.
#define STEP_VALUE(T, name, member)                                                             \
    void Set##name(const T &value, unsigned int step) { member.m_steps.Set(step, value); }      \
    bool Get##name(T &value, unsigned int step) { return member.m_steps.Get(step, value); }     \
    bool Play##name(unsigned int step)                                                          \
    {                                                                                           \
        bool found = member.m_steps.Get(step, member.m_value);                                  \
        if (step >= STEP_LIFE) {                                                                \
            member.m_steps.Clear(step - STEP_LIFE);                                             \
        }                                                                                       \
        return found;                                                                           \
    }                                                                                           \
    bool Has##name(unsigned int step) { return member.m_steps.IsSetAt(step); }

// A queue on the heap of the library. The second base has no data and takes the four bytes behind
// the queue.
template<class T> class EventDeque : public std::deque<T, MemAllocator<T> >, public RootObject {
};

// A table of queues. A queue is emptied before its slot is used again.
template<class T> class StepQueueTable : public StepTable<EventDeque<T> > {
public:
    typedef EventDeque<T> Queue;

    // ~StepQueueTable -- empties all the queues
    ~StepQueueTable()
    {
        for (int i = 0; i < (int)STEP_COUNT; i++) {
            Reset(i);
        }
    }

    // IsSet -- whether a step has a queue
    bool IsSet(const unsigned int &step) const { return IsSetAt(step); }

    // Get -- the queue of a step, or 0 when it has none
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

// The functions of a member that holds the events of a step: IsXEmpty and HasX look for one, ResetX
// throws all away, PushX adds one and PlayX hands them to those that wait and throws an old step
// away.
#define STEP_QUEUE(T, name, waiting, steps)                                                     \
    bool Is##name##Empty(const unsigned int &step) { return steps.IsEmpty(step); }              \
    bool Has##name(unsigned int step) { return !Is##name##Empty(step); }                        \
    bool Reset##name(const unsigned int &step) { return steps.Reset(step); }                    \
    void Push##name(const T &event, const unsigned int &step) { steps.Push(step, event); }      \
    bool Play##name(const unsigned int &step, bool forget)                                      \
    {                                                                                           \
        if (steps.IsSet(step)) {                                                                \
            waiting.insert(waiting.end(), steps.Get(step)->begin(), steps.Get(step)->end());    \
        }                                                                                       \
        if (forget && step >= STEP_LIFE) {                                                      \
            return Reset##name(step - STEP_LIFE);                                               \
        }                                                                                       \
        return true;                                                                            \
    }

// A data set of a co-op session. Its first four bytes are not known.
class StepDataSet : public DataSet {
public:
    unsigned int unk_0;         // +0x00
};

// The functions that every data set of a co-op session has. GetMask gives a bit for each member that
// has something for a step, WriteStep and ReadStep send those members, PlayStep plays all of them.
#define STEP_DATA_SET_FUNCTIONS()                                                               \
    bool Describe(NameQuery *member, String *text);                                             \
    void Write(Message *message, Time time, bool complete);                                     \
    unsigned int GetMask(unsigned int step);                                                    \
    void WriteStep(Message *message, unsigned int step);                                        \
    void ReadStep(Message *message, unsigned int mask, unsigned int step);                      \
    bool PlayStep(unsigned int step);

} // namespace Quazal

#endif // CAMPAIGN_NETZ_STEP_BUFFERS_H
