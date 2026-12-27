// caller_stack.h -- who has made the calls that the current thread works on
#ifndef CAMPAIGN_QUAZAL_CALLER_STACK_H
#define CAMPAIGN_QUAZAL_CALLER_STACK_H

#include "list.h"
#include "root_object.h"
#include "thread_variable.h"

namespace Quazal {

// Who has made a call. The names are invented.
struct Caller {
    Caller(unsigned int user, unsigned int station) : m_user(user), m_station(station) {}

    unsigned int m_user;            // +0x00
    unsigned int m_station;         // +0x04
};

// Has a stack of callers for each thread. The names are invented.
class CallerStack : public RootObject {
public:
    typedef List<Caller> Callers;

    CallerStack();                                                                      // 0x4df8e0
    ~CallerStack();                                                                     // 0x4df680

    static CallerStack *GetInstance();                                                  // 0x4de450

    void Push(unsigned int user, unsigned int station);                                 // 0x4df910
    void Pop();                                                                         // 0x4df960
    unsigned int GetUser();                                                             // 0x4df9a0
    unsigned int GetStation();                                                          // 0x4df9d0

private:
    ThreadVariable<Callers> m_callers;      // +0x00
};

// Notes a caller for the length of a block. The names are invented.
class CallerScope {
public:
    CallerScope(unsigned int user, unsigned int station)                                // 0x4d7020
    {
        CallerStack::GetInstance()->Push(user, station);
    }
    ~CallerScope() { CallerStack::GetInstance()->Pop(); }                               // 0x4d7040
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_CALLER_STACK_H
