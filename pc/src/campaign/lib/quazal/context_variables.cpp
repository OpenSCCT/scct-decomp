// context_variables.cpp -- the global variables of the Quazal Net-Z library that have a value of their own in every context
//
// Every object has a data section of its own, which the byte gate needs to tell them apart. Names without a source are
// invented.
#include "clock.h"
#include "list.h"

namespace Quazal {

// VIEW: part of PseudoGlobalVariableRoot, to be joined with pseudo_global_variable.h
class PseudoGlobalVariableRoot {
public:
    PseudoGlobalVariableRoot();                 // 0x4ad360
    virtual ~PseudoGlobalVariableRoot();

    static unsigned int s_contextCount;         // 0x111ca7c8

private:
    PseudoGlobalVariableRoot *m_pNext;          // +0x04
};

// VIEW: part of PseudoGlobalVariableList, to be joined with pseudo_global_variable.h
class PseudoGlobalVariableList {
public:
    void Add(PseudoGlobalVariableRoot *variable);       // 0x4ad420
    void Remove(PseudoGlobalVariableRoot *variable);    // 0x4ad480

    static PseudoGlobalVariableList s_list;             // 0x1131b188
};

// VIEW: PseudoGlobalVariable with its constructor, to be joined with pseudo_global_variable.h
template<class T> class PseudoGlobalVariable : public PseudoGlobalVariableRoot {
public:
    PseudoGlobalVariable(const T &value)
    {
        m_default = value;
        m_value = m_default;
        m_values = 0;
        PseudoGlobalVariableList::s_list.Add(this);
        if (s_contextCount > 1) {
            AllocateContexts();
        }
    }
    virtual ~PseudoGlobalVariable();

    virtual void AllocateContexts();

private:
    T *m_values;                    // +0x08
    T m_value;                      // +0x0c
    T m_default;
};

// The kinds of values, one for each variable: only their size is known.
struct Value1;
struct Value2;
struct Value3;
struct Value4;
struct Value5;
struct Value6;
struct Value7;
struct Value8;

#pragma bss_seg(".bss$01")
static PseudoGlobalVariable<Value1 *> s_variable1(0);       // 0x1131a5e0
#pragma bss_seg(".bss$02")
static PseudoGlobalVariable<Value2 *> s_variable2(0);       // 0x1131a630
#pragma bss_seg(".bss$03")
static PseudoGlobalVariable<unsigned short> s_port(9103);   // 0x1131b13c
#pragma bss_seg(".bss$04")
static PseudoGlobalVariable<Value3 *> s_variable3(0);       // 0x1131b370
#pragma bss_seg(".bss$05")
static PseudoGlobalVariable<Value4 *> s_variable4(0);       // 0x1131b3b0
#pragma bss_seg(".bss$06")
static PseudoGlobalVariable<Value5 *> s_variable5(0);       // start 0x7ae5c0
#pragma bss_seg(".bss$07")
static PseudoGlobalVariable<Value6 *> s_variable6(0);       // start 0x7ae7c0
#pragma bss_seg(".bss$08")
static PseudoGlobalVariable<Value7 *> s_variable7(0);       // start 0x7ae820
#pragma bss_seg(".bss$09")
static PseudoGlobalVariable<Value8 *> s_variable8(0);       // start 0x7ae8c0
#pragma bss_seg(".bss$10")
static PseudoGlobalVariable<Time> s_time(Clock::GetNow());          // 0x1131a604
#pragma bss_seg(".bss$11")
static PseudoGlobalVariable<List<Value1 *> > s_list((List<Value1 *>()));      // 0x1131a644
#pragma bss_seg()

} // namespace Quazal
