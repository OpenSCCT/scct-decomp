// global_object_views.h -- what the start-up code of the Quazal Net-Z library needs to know about its global objects
#ifndef CAMPAIGN_QUAZAL_GLOBAL_OBJECT_VIEWS_H
#define CAMPAIGN_QUAZAL_GLOBAL_OBJECT_VIEWS_H

namespace Quazal {

// VIEW: part of CriticalSection, to be joined with critical_section.h
class CriticalSection {
public:
    CriticalSection();              // 0x48b2d0
    ~CriticalSection();             // 0x48b2e0

private:
    void *m_pSection;               // +0x00
};

// VIEW: part of AtomicCounter, to be joined with atomic_counter.h
class AtomicCounter {
public:
    AtomicCounter(int value) { m_value = value; }

private:
    int m_value;                    // +0x00
    CriticalSection m_lock;         // +0x04
};

// VIEW: part of ThreadVariable, to be joined with thread_variable.h
template<class T> class ThreadVariable {
public:
    ThreadVariable(T defaultValue);
    virtual ~ThreadVariable();

private:
    T m_default;                    // +0x04
    CriticalSection m_lock;         // +0x08
    void *m_values[3];              // +0x0c
};

// VIEW: the ready-made constructor of InstanceTable, to be joined with instance_table.h
class InstanceTable {
public:
    InstanceTable();                // 0x4c75f0
    ~InstanceTable();               // 0x4c7610

private:
    unsigned char unk_0[0x2c];
};

// VIEW: part of DOHandle behind its static objects, to be joined with do_handle.h. 0x4b6240 clears the number and
// the two flags behind it. Invented names.
class RegisteredClass {
public:
    RegisteredClass();              // 0x4b6240
    ~RegisteredClass();

private:
    unsigned int m_id;              // +0x00
    bool m_bRegistered;             // +0x04
    bool m_bWellKnown;              // +0x05
};

// A table of random numbers. Invented name.
class RandomTable {
public:
    RandomTable();                  // 0x4c7520
    ~RandomTable();

private:
    unsigned char unk_0[0x9cc];
};

// A mark that remembers the highest fill level of a queue. VIEW: part of WaterMark, to be joined with water_mark.h
class WaterMark {
public:
    WaterMark(const unsigned short *name, unsigned int period);    // 0x4be570
    ~WaterMark();

private:
    unsigned char unk_0[0x24];
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_GLOBAL_OBJECT_VIEWS_H
