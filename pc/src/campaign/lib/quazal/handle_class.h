// handle_class.h -- the number of a duplicated object: its class in the upper bits, its instance in the lower
#ifndef CAMPAIGN_QUAZAL_HANDLE_CLASS_H
#define CAMPAIGN_QUAZAL_HANDLE_CLASS_H

#define CAMPAIGN_QUAZAL_DO_HANDLE_H     // this header takes the place of the other one

#include "last_error.h"
#include "message.h"
#include "root_object.h"

namespace Quazal {

// The number of an object within its class. The names are invented.
class InstanceNumber {
public:
    InstanceNumber(unsigned int value) : m_value(value) {}
    InstanceNumber(const InstanceNumber &other) : m_value(other.m_value) {}

    unsigned int GetValue() const { return m_value; }

private:
    unsigned int m_value;           // +0x00
};

// The strings of the library speak of a DOHandle. The members' names are invented.
// VIEW: DOHandle with its base class and its destructor, to be joined with do_handle.h
class DOHandle : public RootObject {
public:
    enum { CLASS_SHIFT = 22, INSTANCE_MASK = 0x3fffff };

    DOHandle() : m_value(0) {}
    DOHandle(unsigned int value) : m_value(value) {}                                    // 0x49d510
    DOHandle(const DOHandle &other) : m_value(other.m_value) {}                         // 0x19c7f0
    ~DOHandle() {}

    DOHandle &operator=(const DOHandle &other)
    {
        m_value = other.m_value;
        return *this;
    }

    void SetInstance(InstanceNumber instance);                                          // 0x49d3a0
    void SetClass(unsigned int classId);                                                // 0x49d3c0
    void Write(Message *message, int unread) const;                                     // 0x49d3e0
    const wchar_t *GetClassName() const;                                                // 0x49d450
    bool IsWellKnown() const;                                                           // 0x49d400
    bool IsOfKind(unsigned int classId) const;                                          // 0x49d4a0: invented name
    bool IsOfClass(unsigned int classId) const;                                         // 0x49d4f0

    unsigned int GetInstance() const { return m_value & INSTANCE_MASK; }
    unsigned int GetClassId() const { return m_value >> CLASS_SHIFT; }                  // 0x19c810
    unsigned int GetValue() const { return m_value; }

    bool operator==(const DOHandle &other) const { return m_value == other.m_value; }
    bool operator!=(DOHandle other) const { return m_value != other.m_value; }
    bool operator<(const DOHandle &other) const { return m_value < other.m_value; }
    bool operator>(const DOHandle &other) const { return m_value > other.m_value; }

private:
    unsigned int m_value;           // +0x00
};

// IsSame -- compares two numbers that it gets by value, as the library does. The name is invented.
inline bool IsSame(DOHandle a, DOHandle b) { return a == b; }

// AppendHandle -- appends the number of an object without a call. The name is invented.
inline void AppendHandle(Message *message, DOHandle handle) { *message << handle.GetValue(); }

Message &operator<<(Message &message, const DOHandle &handle);                          // 0x49d520
Message &operator>>(Message &message, DOHandle &handle);                                // 0x49d540

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_HANDLE_CLASS_H
