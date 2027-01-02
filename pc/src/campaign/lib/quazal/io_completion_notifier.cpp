// io_completion_notifier.cpp -- waits for the transfers that Windows carries out in the background
#include "io_completion_notifier.h"
#include "memory_manager.h"

namespace Quazal {

// IOCompletionNotifier::WaitForEvents -- the index of the event that has come, or NO_EVENT. The name is invented.
unsigned int IOCompletionNotifier::WaitForEvents(const WSAEVENT *events, unsigned int count, unsigned int milliseconds) const
{
    unsigned int result = WSAWaitForMultipleEvents(count, events, 0, milliseconds, 0);
    if (result == WSA_WAIT_IO_COMPLETION || result == WSA_WAIT_TIMEOUT || result == WSA_WAIT_FAILED) {
        return NO_EVENT;
    }
    return result;
}

// IOCompletionNotifier::Wait -- whether a transfer has come to its end in that time. The name is invented.
bool IOCompletionNotifier::Wait(unsigned int milliseconds)
{
    {
        ScopedLock lock(m_section);
        for (unsigned int i = 0; i < MAXIMUM_COMPLETIONS; i++) {
            if (m_completions[i] != 0 && m_completions[i]->IsComplete()) {
                return true;
            }
        }
    }
    unsigned int index = WaitForEvents(m_events, MAXIMUM_COMPLETIONS, milliseconds);
    if (index != NO_EVENT) {
        ScopedLock lock(m_section);
        if (m_completions[index] == 0) {
            WSAResetEvent(m_events[index]);
        }
        for (unsigned int i = 0; i < MAXIMUM_COMPLETIONS; i++) {
            if (m_completions[i] != 0 && WaitForEvents(&m_events[i], 1, 0) != NO_EVENT) {
                m_completions[i]->SetComplete();
                WSAResetEvent(m_events[i]);
            }
        }
        return true;
    }
    return false;
}

// IOCompletionNotifier::IOCompletionNotifier -- makes the events.
IOCompletionNotifier::IOCompletionNotifier()
{
    m_events = AllocateArray<WSAEVENT>(MAXIMUM_COMPLETIONS, L"IOCompletionNotifier.cpp", 0x22);
    for (unsigned int i = 0; i < MAXIMUM_COMPLETIONS; i++) {
        m_completions[i] = 0;
        m_events[i] = WSACreateEvent();
        WSAResetEvent(m_events[i]);
    }
}

// IOCompletionNotifier::~IOCompletionNotifier -- closes the events.
IOCompletionNotifier::~IOCompletionNotifier()
{
    for (unsigned int i = 0; i < MAXIMUM_COMPLETIONS; i++) {
        WSACloseEvent(m_events[i]);
    }
    ReleaseArray(m_events);
}

// IOCompletionNotifier::CreateCompletion -- a transfer with one of the events. The name is invented.
IOCompletion *IOCompletionNotifier::CreateCompletion()
{
    ScopedLock lock(m_section);
    unsigned int i;
    for (i = 0; i < MAXIMUM_COMPLETIONS; i++) {
        if (m_completions[i] == 0) {
            break;
        }
    }
    m_completions[i] = new (L"IOCompletionNotifier.cpp", 0x3e) IOCompletion;
    m_completions[i]->SetEvent(m_events[i]);
    return m_completions[i];
}

// IOCompletionNotifier::DestroyCompletion -- frees the event for another transfer. The name is invented.
void IOCompletionNotifier::DestroyCompletion(IOCompletion *completion)
{
    ScopedLock lock(m_section);
    unsigned int i;
    for (i = 0; i < MAXIMUM_COMPLETIONS; i++) {
        if (m_completions[i] == completion) {
            break;
        }
    }
    delete m_completions[i];
    m_completions[i] = 0;
    WSAResetEvent(m_events[i]);
}

// IOCompletionNotifier::StartSockets -- asks for version 2.2 of Windows Sockets. The name is invented.
bool IOCompletionNotifier::StartSockets()
{
    WSADATA data;
    if (WSAStartup(0x202, &data) == SOCKET_ERROR) {
        WSACleanup();
        return false;
    }
    return true;
}

// IOCompletionNotifier::StopSockets -- the name is invented.
bool IOCompletionNotifier::StopSockets()
{
    WSACleanup();
    return true;
}

} // namespace Quazal
