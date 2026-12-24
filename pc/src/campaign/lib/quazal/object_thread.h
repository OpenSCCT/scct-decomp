// object_thread.h -- the threads of the Quazal Net-Z library, from ObjectThreadRoot.cpp
#ifndef CAMPAIGN_QUAZAL_OBJECT_THREAD_H
#define CAMPAIGN_QUAZAL_OBJECT_THREAD_H

#include "atomic_counter.h"
#include "platform_api.h"
#include "quazal_string.h"
#include "thread_variable.h"

namespace Quazal {

// The thread of Windows. The name is invented.
struct ThreadHandle : public RootObject {
    ThreadHandle() : m_handle(INVALID_HANDLE_VALUE) {}      // 0x4bf9b0
    ~ThreadHandle() {}                                      // 0x4bf9c0

    HANDLE m_handle;                // +0x00
};

// A thread that runs a function of the derived class. ObjectThreadRoot.cpp names the class; its members' names are
// invented.
class ObjectThreadRoot : public RootObject {
public:
    enum { FOREVER = 0xffffffff };

    ObjectThreadRoot(const String &name);                   // 0x4bff70
    virtual ~ObjectThreadRoot();                            // 0x4bffd0
    virtual void Run() = 0;                                 // slot 1

    static int GetDefaultPriority();                        // 0x4bf9f0
    static void SetDefaultPriority(int priority);           // 0x4bfa00
    void NoteStart(unsigned int id);                        // 0x4bfa20
    static void NoteEnd();                                  // 0x4bfa60
    bool WaitForEnd(unsigned int milliseconds);             // 0x4bfaa0
    void SetPriority(int priority);                         // 0x4bfaf0
    void SetStarted();                                      // 0x4bfb10
    void SetName(const String &name);                       // 0x4bfb20
    static unsigned int GetCurrentId();                     // 0x4bfb30
    ThreadHandle *GetThreadHandle() const;                  // 0x4bfb40
    static ObjectThreadRoot *GetCurrent();                  // 0x4c0fb0
    bool Launch();                                          // 0x4c1020
    static const wchar_t *GetCurrentName();                 // 0x4c10b0

    unsigned int GetId() const { return m_id; }

private:
    void Execute();                                         // 0x4c0000
    static unsigned int __stdcall ThreadMain(void *thread); // 0x4c0fc0

    String m_name;                  // +0x04
    ThreadHandle *m_pHandle;        // +0x08
    unsigned int m_id;              // +0x0c
    int m_priority;                 // +0x10
    bool m_bLaunched;               // +0x14
    bool m_bStarted;                // +0x15
    bool m_bEnded;                  // +0x16

    static int s_defaultPriority;                           // 0x111cd79c
    static ThreadVariable<ObjectThreadRoot *> s_current;    // 0x1131b240
    static AtomicCounter s_threadCount;                     // 0x1131b258
};

// The library packs its structures to four bytes: the method is eight bytes long and stands at 0x1c.
#pragma pack(push, 4)

// A thread that calls a method of an object. The name is invented.
template<class T, class A> class ObjectThread : public ObjectThreadRoot {
public:
    typedef void (T::*Method)(A argument);

    ObjectThread(const String &name) : ObjectThreadRoot(name), m_object(0), m_method(0) {}

    void Launch(T *object, Method method, A argument, bool ownsArgument)
    {
        m_object = object;
        m_method = method;
        m_argument = argument;
        m_bOwnsArgument = ownsArgument;
        ObjectThreadRoot::Launch();
    }

    virtual void Run()
    {
        SetStarted();
        (m_object->*m_method)(m_argument);
    }

private:
    T *m_object;                    // +0x18
    Method m_method;                // +0x1c
    A m_argument;                   // +0x24
    bool m_bOwnsArgument;           // +0x28: the meaning is a guess
};

#pragma pack(pop)

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_OBJECT_THREAD_H
