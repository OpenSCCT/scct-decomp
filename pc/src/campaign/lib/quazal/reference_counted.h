// reference_counted.h -- the base of the Quazal Net-Z objects that count their users
#ifndef CAMPAIGN_QUAZAL_REFERENCE_COUNTED_H
#define CAMPAIGN_QUAZAL_REFERENCE_COUNTED_H

#include "critical_section.h"

namespace Quazal {

// Goes away with its last user. The names of the class and of its functions are invented.
class ReferenceCounted : public RootObject {
public:
    ReferenceCounted();                         // 0x4a4680
    virtual ~ReferenceCounted();                // 0x4a4690

    virtual ReferenceCounted *AddReference();   // 0x4a46a0
    virtual void ReleaseReference();            // 0x4a46e0

    unsigned short GetRefCount() const;         // 0x4a4730: a text names it

private:
    unsigned short m_references;                // +0x04

    static CriticalSection s_lock;              // 0x1131b16c
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_REFERENCE_COUNTED_H
