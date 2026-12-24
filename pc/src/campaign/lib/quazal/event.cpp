// event.cpp -- one event of a group that a thread of the Quazal Net-Z library can wait for
#include "event_handler.h"

namespace Quazal {

// Event::Event -- belongs to a group. The name is invented.
Event::Event(EventHandler *handler, const wchar_t *name, unsigned int data)
    : m_pHandler(handler), m_name(name), m_data(data)
{
}

// Event::~Event -- has nothing to give back. The name is invented.
Event::~Event()
{
}

// Event::SetName -- changes the name. The name is invented.
void Event::SetName(const wchar_t *name)
{
    m_name = name;
}

// Event::GetName -- the name of the event. The name is invented.
const wchar_t *Event::GetName() const
{
    return m_name;
}

// Event::Signal -- wakes a thread that waits for the event. The name is invented.
void Event::Signal()
{
    m_pHandler->Signal(this);
}

// Event::IsSignaled -- looks at the event without waiting. The name is invented.
bool Event::IsSignaled()
{
    return m_pHandler->IsSignaled(this);
}

// Event::Reset -- takes a signal back. The name is invented.
void Event::Reset()
{
    m_pHandler->Reset(this);
}

// Event::SetData -- keeps a value for the owner. The name is invented.
void Event::SetData(unsigned int data)
{
    m_data = data;
}

// Event::GetData -- the value of the owner. The name is invented.
unsigned int Event::GetData() const
{
    return m_data;
}

// Event::GetHandler -- the group. The name is invented.
EventHandler *Event::GetHandler() const
{
    return m_pHandler;
}

// Event::GetHandle -- the event object of Windows. The name is invented.
HANDLE Event::GetHandle()
{
    return m_pHandler->GetHandle(this);
}

} // namespace Quazal
