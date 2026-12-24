// commandlet_partial.h -- an older partial view, which commandlet.h replaces
// UCommandlet
#ifndef CAMPAIGN_OBJECT_COMMANDLET_H
#define CAMPAIGN_OBJECT_COMMANDLET_H

#include "object_partial.h"

#ifdef SCCT_VERSUS

// Core.Commandlet: 0x1dc bytes, 23 virtual functions
class UCommandlet : public UObject {
public:
    virtual ~UCommandlet();
    virtual void VirtualSlot22();

    BYTE unk_28[0x1b4];
};

#else // Campaign

// Core.Commandlet: 0x1dc bytes, 25 virtual functions
class UCommandlet : public UObject {
public:
    virtual ~UCommandlet();
    virtual INT Main(const TCHAR *Parms);

    BYTE unk_28[0x1b4];

    DECLARE_NATIVE(execMain)
};

#endif // SCCT_VERSUS

#endif // CAMPAIGN_OBJECT_COMMANDLET_H
