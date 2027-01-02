// composed_objects.cpp -- the global objects of the Quazal Net-Z library whose constructors stand in the start-up code
//
// Every object has a data section of its own, which the byte gate needs to tell them apart. Names without a source are
// invented.
#include <list>
#include <map>
#include "critical_section.h"
#include "mem_allocator.h"
#include "net_time.h"
#include "quazal_string.h"

namespace Quazal {

class PerformanceProfile;
class PerfCounter;

// VIEW: the base of ApplicationNames, to be joined with root_object.h
class CountedRoot {
public:
    CountedRoot();                  // 0x49d560
    ~CountedRoot();                 // 0x49d570
};

// Two texts behind an empty base. Invented name.
class TextPair : public CountedRoot {
public:
    TextPair() {}
    ~TextPair() {}

private:
    String m_first;                 // +0x00
    String m_second;                // +0x04
};

// VIEW: part of Log, to be joined with log.h
class Log {
public:
    Log();                          // 0x497ef0
    virtual ~Log();                 // 0x497c30

protected:
    void *m_pOutput;                // +0x04
    void *m_pLock;                  // +0x08
    void *m_pDevice;                // +0x0c
    unsigned int m_flags;           // +0x10
};

// The log of the library's messages. Invented name.
class MessageLog : public Log {
public:
    MessageLog()
    {
        m_flags = 2;
        m_bOpen = false;
    }
    virtual ~MessageLog() {}

private:
    bool m_bOpen;                   // +0x14
};

// The log of the calls. Invented name.
class CallLog : public Log {
public:
    CallLog() { m_flags = 1; }
    virtual ~CallLog() {}
};

// The numbers of the methods by their names. Invented name.
typedef std::map<String, unsigned short, std::less<String>, MemAllocator<std::pair<const String, unsigned short> > >
    MethodMap;

// VIEW: ProfileRegistry with its constructor and destructor, to be joined with performance_profile.h
class ProfileRegistry {
public:
    ProfileRegistry() {}
    ~ProfileRegistry() {}

private:
    CriticalSection m_lock;                                                             // +0x00
    std::list<PerformanceProfile *, MemAllocator<PerformanceProfile *> > m_profiles;    // +0x04
};

// VIEW: PerfCounterRegistry with its constructor and destructor, to be joined with perf_counter.h
class PerfCounterRegistry {
public:
    PerfCounterRegistry() {}
    ~PerfCounterRegistry() {}

private:
    CriticalSection m_lock;                                                             // +0x00
    std::list<PerfCounter *, MemAllocator<PerfCounter *> > m_counters;                  // +0x04
};

// An object that a class description keeps for itself, on or off from the start. Invented names.
class Switch {
public:
    Switch(bool on);                // 0x4c48e0
    virtual ~Switch() {}

private:
    unsigned int m_count;           // +0x04
    bool m_bKnown;                  // +0x08
    unsigned int m_value;           // +0x0c
    bool m_bOn;                     // +0x10
};

// The four switches differ in their method tables only. Invented names.
template<int NUMBER> class NumberedSwitch : public Switch {
public:
    NumberedSwitch(bool on) : Switch(on) {}
    virtual ~NumberedSwitch();
};

// The units of the performance counter. Invented name.
class CounterScale {
public:
    CounterScale()
    {
        QueryPerformanceFrequency(&m_frequency);
        m_milliseconds = 1000.0 / m_frequency.QuadPart;
    }
    ~CounterScale() {}

private:
    LARGE_INTEGER m_frequency;      // +0x00
    double m_milliseconds;          // +0x08
};

#pragma bss_seg(".bss$01")
static TextPair s_names;                                // 0x1131a5f4
#pragma bss_seg(".bss$02")
static MessageLog s_messageLog;                         // 0x1131a6fc
#pragma bss_seg(".bss$03")
static CallLog s_callLog;                               // 0x1131a714: Log::GetTraceLog returns it
#pragma bss_seg(".bss$04")
static MethodMap s_methods;                             // 0x1131b160: MethodIDGenerator
#pragma bss_seg(".bss$05")
static NumberedSwitch<1> s_switch1(true);               // 0x1131b1b8
#pragma bss_seg(".bss$06")
static ProfileRegistry s_profiles;                      // 0x1131b2cc: PerformanceProfile::s_registry
#pragma bss_seg(".bss$07")
static const Time &s_noTime = Time();                   // 0x1131b2e8
#pragma bss_seg(".bss$08")
static PerfCounterRegistry s_counters;                  // 0x1131b2ec: PerfCounter::s_registry
#pragma bss_seg(".bss$09")
static NumberedSwitch<2> s_switch2(true);               // 0x1131b300
#pragma bss_seg(".bss$10")
static NumberedSwitch<3> s_switch3(true);               // 0x1131b38c
#pragma bss_seg(".bss$11")
static CounterScale s_counterScale;                     // 0x1131b3c8
#pragma bss_seg(".bss$12")
static NumberedSwitch<4> s_switch4(false);              // 0x1132b794
#pragma bss_seg()

} // namespace Quazal
