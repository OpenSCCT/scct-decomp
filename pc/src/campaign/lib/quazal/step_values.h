// step_values.h -- what an object of a simulation was like at each of the last steps, all names invented
#ifndef CAMPAIGN_QUAZAL_STEP_VALUES_H
#define CAMPAIGN_QUAZAL_STEP_VALUES_H

#include "data_set_operations.h"
#include "message.h"
#include "root_object.h"

namespace Quazal {

// Sums up the state of the simulation, so that two stations can compare theirs.
class StateHash {
public:
    StateHash();                                                                        // 0x4f4270
    StateHash(unsigned int value);                                                      // 0x4f4280
    ~StateHash();                                                                       // 0x4f4290

    StateHash operator=(const StateHash &other)
    {
        m_value = other.m_value;
        return *this;
    }

    StateHash operator+(unsigned __int64 value) const;                                  // 0x4f42a0
    StateHash operator+(unsigned int value) const;                                      // 0x4f42c0
    StateHash operator+(unsigned short value) const;                                    // 0x4f42d0
    StateHash operator+(unsigned char value) const;                                     // 0x4f42e0
    StateHash operator+(__int64 value) const;                                           // 0x4f42f0
    StateHash AddLow(unsigned int value) const;                                         // 0x4f4310
    StateHash AddLow(unsigned short value) const;                                       // 0x4f4320
    StateHash AddLow(unsigned __int64 value) const;                                     // 0x4f4330
    StateHash operator+=(unsigned __int64 value);                                       // 0x4f1da0
    StateHash operator+=(unsigned int value);                                           // 0x4f1df0

    bool operator==(const StateHash &other) const { return m_value == other.m_value; }
    bool operator!=(const StateHash &other) const { return m_value != other.m_value; }

    // GetValue -- the sum itself.
    unsigned int GetValue() const { return m_value; }

    // Read -- takes the sum from a message.
    void Read(Message *message) { *message >> m_value; }

private:
    unsigned int m_value;           // +0x00
};

// The value of one step.
template<class T> class StepSlot {
public:
    StepSlot() { m_bSet = false; }

    // Use -- the value, which counts as set from now on.
    T &Use()
    {
        m_bSet = true;
        return m_value;
    }
    void Clear() { m_bSet = false; }
    bool IsSet() const { return m_bSet; }

private:
    bool m_bSet;                    // +0x00
    T m_value;                      // behind the flag
};

// A value and whether it is known.
template<class T> class KnownValue {
public:
    KnownValue() { m_bKnown = false; }

    // Is -- whether the value is known and the same.
    bool Is(const T &value) const { return m_bKnown && m_value == value; }

    // Set -- stores the value.
    void Set(const T &value)
    {
        m_bKnown = true;
        m_value = value;
    }

private:
    T m_value;                      // +0x00
    bool m_bKnown;                  // behind the value
};

// The values of the last forty steps.
template<class T> class StepSlots {
public:
    enum {
        SIZE = 40,
        HALF = SIZE / 2
    };

    StepSlots() {}
    ~StepSlots() {}

    T &GetAt(unsigned int step) { return m_slots[step % SIZE].Use(); }
    bool Has(unsigned int step) const { return m_slots[step % SIZE].IsSet(); }
    void Clear(unsigned int step) { m_slots[step % SIZE].Clear(); }

    // Get -- the value of a step if there is one.
    bool Get(T *value, unsigned int step)
    {
        StepSlot<T> &slot = m_slots[step % SIZE];
        if (!slot.IsSet()) {
            return false;
        }
        *value = slot.Use();
        return true;
    }

private:
    StepSlot<T> m_slots[SIZE];      // +0x00
};

// The values of the last forty steps and the one that was stored last.
template<class T> class StepRing {
public:
    StepRing() {}
    ~StepRing() {}

    bool Has(const unsigned int &step) const { return m_slots.Has(step); }
    void Clear(const unsigned int &step) { m_slots.Clear(step); }
    bool Get(const unsigned int &step, T *value);
    bool Set(const unsigned int &step, const T &value);
    bool Record(const unsigned int &step, const T &value, bool check);

    StepSlots<T> m_slots;           // +0x00
    KnownValue<T> m_last;           // behind the slots
};

// A member of a data set: what it is now and what it was at the last steps.
template<class T> class StepValue {
public:
    StepValue() {}
    ~StepValue() {}

    T m_value;                      // +0x00
    KnownValue<T> m_sent;           // behind the value
    StepRing<T> m_ring;             // behind both
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_STEP_VALUES_H
