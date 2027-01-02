// timed_callbacks.cpp -- functions of an object that are called again after a number of milliseconds
//
// The tables are at 0x111496c0 and 0x111496cc. All names in this file are invented.
#include "../win32/kernel32.h"

#pragma pack(push, 4)

// The processor's counter as milliseconds.
class MillisecondCounter {
public:
    unsigned int GetTime()
    {
        LARGE_INTEGER count;
        QueryPerformanceCounter(&count);
        return (unsigned int)(count.QuadPart * m_scale);
    }

private:
    LARGE_INTEGER m_frequency;
    double m_scale;
};

MillisecondCounter *GetMillisecondCounter(); // 0x4fbc20

class TimedObject;

// A function of a timed object with the place of the class it belongs to.
struct TimedFunction {
    void (__fastcall *m_function)(char *object);
    int m_offset;
};

// One function and when it was called.
struct TimedCallback {
    unsigned int m_period;
    unsigned int m_lastTime;
    TimedFunction m_function;
    int unk_10;
    int unk_14;
};

// A list of callbacks.
class TimedCallbackList {
public:
    struct Node {
        Node *m_previous;
        Node *m_next;
        TimedCallback m_value;
    };

    // An empty list.
    TimedCallbackList() : m_first(0), m_last(0), m_count(0) {}
    // Takes the callbacks out first.
    virtual ~TimedCallbackList() { Clear(); }
    // Counts a new callback and returns how many there are. The name is invented.
    virtual int OnAdd() { return ++m_count; }
    // Counts a callback less and returns how many there are. The name is invented.
    virtual int OnRemove() { return --m_count; }

    void AddLast(TimedCallback value);  // 0x4fb7c0
    TimedCallback RemoveFirst();        // 0x4fb880
    void Clear();

    Node *m_first;
    Node *m_last;
    int m_count;
};

// Calls its functions when their time has come.
class TimedObject {
public:
    // An object without callbacks.
    TimedObject() : m_duration(0.0) {}
    virtual ~TimedObject();

    void AddCallback(unsigned int period, TimedFunction function, int newUnk10, int newUnk14);
    void CallDue();

    double m_duration;
    TimedCallbackList m_callbacks;
};

#pragma pack(pop)

// Takes all callbacks out. The name is invented.
void TimedCallbackList::Clear()
{
    while (m_count) {
        RemoveFirst();
    }
}

// Forgets the callbacks. The name is invented.
TimedObject::~TimedObject()
{
}

// Adds a function that is called after each period. The name is invented.
void TimedObject::AddCallback(unsigned int period, TimedFunction function, int newUnk10, int newUnk14)
{
    TimedCallback callback;
    callback.m_period = period;
    callback.m_lastTime = GetMillisecondCounter()->GetTime();
    callback.m_function = function;
    callback.unk_10 = newUnk10;
    callback.unk_14 = newUnk14;
    m_callbacks.AddLast(callback);
}

// Calls the functions whose period is over. The name is invented.
void TimedObject::CallDue()
{
    unsigned int time = GetMillisecondCounter()->GetTime();
    for (TimedCallbackList::Node *node = m_callbacks.m_first; node; node = node->m_next) {
        TimedCallback &callback = node->m_value;
        if (time - callback.m_lastTime > callback.m_period) {
            callback.m_function.m_function((char *)this + callback.m_function.m_offset);
            callback.m_lastTime = time;
        }
    }
}

// Makes an object without callbacks. It stands here only so that the compiler writes the constructors of the file.
TimedObject *MakeTimedObject()
{
    return new TimedObject;
}
