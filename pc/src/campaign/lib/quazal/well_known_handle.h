// well_known_handle.h -- the number of an object that every station knows
#ifndef CAMPAIGN_QUAZAL_WELL_KNOWN_HANDLE_H
#define CAMPAIGN_QUAZAL_WELL_KNOWN_HANDLE_H

#include "do_handle.h"

namespace Quazal {

// A number that is made from the place in a list. The names are invented.
class WellKnownHandle : public DOHandle {
public:
    void SetClass(unsigned int classId);                                                // 0x4b6260

    static void Reset();                                                                // 0x4b62a0
    static bool IsAnyPresent();                                                         // 0x4b62d0
    static bool AreAllPresent();                                                        // 0x4b6320
    static bool Contains(DOHandle object);                                              // 0x4b6370
    static void Trace();                                                                // 0x4b63a0

private:
    bool m_bSet;                    // +0x04
    bool unk_05;                    // +0x05
    WellKnownHandle *m_pNext;       // +0x08

    static WellKnownHandle *s_pFirst;       // 0x1131b1f4
    static unsigned int s_nextInstance;     // 0x111cd788
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_WELL_KNOWN_HANDLE_H
