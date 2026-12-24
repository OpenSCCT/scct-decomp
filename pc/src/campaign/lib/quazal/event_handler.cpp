// event_handler.cpp -- a group of events that a thread can wait for, from EventHandler.cpp
#include <string.h>

#include "event_handler.h"
#include "last_error.h"

namespace Quazal {

// EventHandler::Find -- the place of an event in the group. The name is invented.
unsigned short EventHandler::Find(Event *event)
{
    ScopedLock lock(m_lock);
    unsigned short i;
    for (i = 0; i < m_capacity; i++) {
        if (m_events[i] == event) {
            break;
        }
    }
    if (i == m_capacity) {
        return 0;
    }
    return i;
}

// EventHandler::Signal -- wakes a thread that waits for the event. The name is invented.
void EventHandler::Signal(Event *event)
{
    SetEvent(m_pHandles->m_handles[Find(event)]);
}

// EventHandler::GetHandle -- the event object of Windows. The name is invented.
HANDLE EventHandler::GetHandle(Event *event)
{
    return m_pHandles->m_handles[Find(event)];
}

// EventHandler::Reset -- takes a signal back. The name is invented.
void EventHandler::Reset(Event *event)
{
    ResetEvent(m_pHandles->m_handles[Find(event)]);
}

// EventHandler::IsSignaled -- looks at an event without waiting. The name is invented.
bool EventHandler::IsSignaled(Event *event)
{
    return WaitForMultipleObjects(1, &m_pHandles->m_handles[Find(event)], 0, 0) == 0;
}

// EventHandler::WaitForEvent -- waits until an event of the group is signaled. The name is invented.
bool EventHandler::WaitForEvent(unsigned int milliseconds, Event **event)
{
    for (;;) {
        unsigned long index = WaitForMultipleObjects(m_capacity, m_pHandles->m_handles, 0, milliseconds);
        if (index == WAIT_TIMEOUT) {
            SignalError(0, 0, 0xe000000c, 0);
            return false;
        }
        if (index == WAIT_FAILED) {
            SignalError(0, 0, 0xe0000002, GetLastError());
            return false;
        }
        ScopedLock lock(m_lock);
        if (m_events[(unsigned short)index] != 0) {
            m_events[(unsigned short)index]->Reset();
            *event = m_events[(unsigned short)index];
            return true;
        }
    }
}

// EventHandler::EventHandler -- makes the event objects of Windows. EventHandler.cpp names the class.
EventHandler::EventHandler(unsigned short capacity)
{
    m_pHandles = new (L"EventHandler.cpp", 0x2f) HandleArray;
    m_capacity = capacity;
    m_pHandles->m_handles = AllocateArray<HANDLE>(m_capacity, L"EventHandler.cpp", 0x32);
    for (int i = 0; i < m_capacity; i++) {
        m_pHandles->m_handles[i] = CreateEventA(0, 0, 0, 0);
        ResetEvent(m_pHandles->m_handles[i]);
    }
    m_events = AllocateArray<Event *>(m_capacity, L"EventHandler.cpp", 0x4c);
    memset(m_events, 0, m_capacity * sizeof(Event *));
    m_count = 0;
}

// EventHandler::CreateEvent -- gives an event a free place in the group. The name is invented.
Event *EventHandler::CreateEvent(const wchar_t *name, unsigned int data)
{
    ScopedLock lock(m_lock);
    int i;
    for (i = 0; i < m_capacity; i++) {
        if (m_events[i] == 0) {
            break;
        }
    }
    m_events[i] = new (L"EventHandler.cpp", 0x6e) Event(this, name, data);
    m_count++;
    Reset(m_events[i]);
    return m_events[i];
}

// EventHandler::ReleaseEvent -- deletes an event and frees its place. The name is invented.
void EventHandler::ReleaseEvent(Event *event)
{
    ScopedLock lock(m_lock);
    ResetEvent(m_pHandles->m_handles[Find(event)]);
    m_events[Find(event)] = 0;
    delete event;
}

// EventHandler::Wait -- waits until an event of the group is signaled. The name is invented.
bool EventHandler::Wait(unsigned int milliseconds, Event **event)
{
    return WaitForEvent(milliseconds, event);
}

// EventHandler::~EventHandler -- closes the event objects of Windows. EventHandler.cpp names the class.
EventHandler::~EventHandler()
{
    for (int i = 0; i < m_capacity; i++) {
        if (m_pHandles->m_handles[i] != INVALID_HANDLE_VALUE) {
            CloseHandle(m_pHandles->m_handles[i]);
        }
    }
    ReleaseArray(m_events);
    ReleaseArray(m_pHandles->m_handles);
    delete m_pHandles;
}

} // namespace Quazal
