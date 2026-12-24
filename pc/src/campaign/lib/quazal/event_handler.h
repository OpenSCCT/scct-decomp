// event_handler.h -- a group of events that a thread can wait for, from EventHandler.cpp
#ifndef CAMPAIGN_QUAZAL_EVENT_HANDLER_H
#define CAMPAIGN_QUAZAL_EVENT_HANDLER_H

#include "critical_section.h"

namespace Quazal {

class EventHandler;

// One event of an EventHandler. The names of the class and of its functions are invented.
class Event : public RootObject {
public:
    Event(EventHandler *handler, const wchar_t *name, unsigned int data);   // 0x4c1240
    ~Event();                                                               // 0x4c1260

    void SetName(const wchar_t *name);          // 0x4c1270
    const wchar_t *GetName() const;             // 0x4c1280
    void Signal();                              // 0x4c1290
    bool IsSignaled();                          // 0x4c12a0
    void Reset();                               // 0x4c12b0
    void SetData(unsigned int data);            // 0x4c12c0
    unsigned int GetData() const;               // 0x4c12d0
    EventHandler *GetHandler() const;           // 0x4c12e0
    HANDLE GetHandle();                         // 0x4c12f0

private:
    EventHandler *m_pHandler;       // +0x00
    const wchar_t *m_name;          // +0x04
    unsigned int m_data;            // +0x08
    unsigned int unk_0c;            // +0x0c
};

// EventHandler.cpp names the class; its members' names are invented.
class EventHandler : public RootObject {
public:
    EventHandler(unsigned short capacity);                                  // 0x4bf6c0
    ~EventHandler();                                                        // 0x4bf8f0

    unsigned short Find(Event *event);                                      // 0x4bf440
    void Signal(Event *event);                                              // 0x4bf4b0
    HANDLE GetHandle(Event *event);                                         // 0x4bf4e0
    void Reset(Event *event);                                               // 0x4bf500
    bool IsSignaled(Event *event);                                          // 0x4bf530
    bool WaitForEvent(unsigned int milliseconds, Event **event);            // 0x4bf560
    Event *CreateEvent(const wchar_t *name, unsigned int data);             // 0x4bf7c0
    void ReleaseEvent(Event *event);                                        // 0x4bf870
    bool Wait(unsigned int milliseconds, Event **event);                    // 0x4bf8e0

private:
    struct HandleArray : public RootObject {
        ~HandleArray() {}

        HANDLE *m_handles;          // +0x00
    };

    CriticalSection m_lock;         // +0x00
    HandleArray *m_pHandles;        // +0x04
    Event **m_events;               // +0x08
    unsigned int m_count;           // +0x0c
    unsigned short m_capacity;      // +0x10
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_EVENT_HANDLER_H
