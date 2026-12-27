// caller_stack.cpp -- who has made the calls that the current thread works on
#include "caller_stack.h"

#include "job_scheduler.h"

namespace Quazal {

// CallerStack::GetInstance -- the stack of the current context. The name is invented.
CallerStack *CallerStack::GetInstance()
{
    return Core::GetInstance()->GetCallerStack();
}

// CallerStack::CallerStack -- no thread works for anybody yet.
CallerStack::CallerStack() : m_callers(Callers())
{
}

// CallerStack::~CallerStack -- forgets the callers of all threads.
CallerStack::~CallerStack()
{
}

// CallerStack::Push -- the thread works for this caller now. The name is invented.
void CallerStack::Push(unsigned int user, unsigned int station)
{
    Caller caller(user, station);
    ((Callers &)m_callers).push_front(caller);
}

// CallerStack::Pop -- the thread works for the caller before again. The name is invented.
void CallerStack::Pop()
{
    ((Callers &)m_callers).pop_front();
}

// CallerStack::GetUser -- the user who has made the call, or 0. The name is invented.
unsigned int CallerStack::GetUser()
{
    if (((Callers &)m_callers).size() == 0) {
        return 0;
    }
    return ((Callers &)m_callers).front().m_user;
}

// CallerStack::GetStation -- the station that has made the call, or 0. The name is invented.
unsigned int CallerStack::GetStation()
{
    if (((Callers &)m_callers).size() == 0) {
        return 0;
    }
    return ((Callers &)m_callers).front().m_station;
}

} // namespace Quazal
