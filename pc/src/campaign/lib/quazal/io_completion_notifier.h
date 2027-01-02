// io_completion_notifier.h -- waits for the transfers that Windows carries out in the background
#ifndef CAMPAIGN_QUAZAL_IO_COMPLETION_NOTIFIER_H
#define CAMPAIGN_QUAZAL_IO_COMPLETION_NOTIFIER_H

#include "critical_section_object.h"
#include "io_completion.h"

namespace Quazal {

// IOCompletionNotifier.cpp names the class. The names of its members are invented.
class IOCompletionNotifier : public RootObject {
public:
    enum { MAXIMUM_COMPLETIONS = 8 };

    IOCompletionNotifier();                                                                 // 0x4e6000
    ~IOCompletionNotifier();                                                                // 0x4e6070

    bool Wait(unsigned int milliseconds);                                                   // 0x4e5eb0
    IOCompletion *CreateCompletion();                                                       // 0x4e60c0
    void DestroyCompletion(IOCompletion *completion);                                       // 0x4e6170
    static bool StartSockets();                                                             // 0x4e61e0
    static bool StopSockets();                                                              // 0x4e6220

private:
    enum { NO_EVENT = 0xffffffff };

    unsigned int WaitForEvents(const WSAEVENT *events, unsigned int count, unsigned int milliseconds) const;  // 0x4e5e70

    CriticalSection m_section;      // +0x00
    IOCompletion *m_completions[MAXIMUM_COMPLETIONS];       // +0x04
    unsigned int unk_24;            // +0x24
    WSAEVENT *m_events;             // +0x28: one for each completion
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_IO_COMPLETION_NOTIFIER_H
