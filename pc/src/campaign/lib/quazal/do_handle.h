// do_handle.h -- the number of a duplicated object: its class in the upper bits, its instance in the lower
#ifndef CAMPAIGN_QUAZAL_DO_HANDLE_H
#define CAMPAIGN_QUAZAL_DO_HANDLE_H

#include "last_error.h"

namespace Quazal {

// The strings of the library speak of a DOHandle. The members' names are invented.
class DOHandle {
public:
    enum { CLASS_SHIFT = 22, INSTANCE_MASK = 0x3fffff };

    DOHandle() : m_value(0) {}                                                          // 0x49d3e0
    DOHandle(unsigned int value) : m_value(value) {}                                    // 0x49d510
    DOHandle(const DOHandle &other) : m_value(other.m_value) {}                         // 0x19c7f0

    void SetInstance(unsigned int instance);                                            // 0x49d3a0
    void SetClass(unsigned int classId);                                                // 0x49d3c0
    bool IsWellKnown() const;                                                           // 0x49d400
    bool IsOfClass(unsigned int classId) const;                                         // 0x49d4f0

    unsigned int GetInstance() const { return m_value & INSTANCE_MASK; }
    unsigned int GetClassId() const { return m_value >> CLASS_SHIFT; }                  // 0x19c810
    unsigned int GetValue() const { return m_value; }

private:
    unsigned int m_value;           // +0x00
};

class Message;

Message &operator>>(Message &message, DOHandle &handle);                                // 0x49d540

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_DO_HANDLE_H
