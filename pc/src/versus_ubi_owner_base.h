// versus_ubi_owner_base.h -- a polymorphic base several ubi.com library classes share

#ifndef VERSUS_UBI_OWNER_BASE_H
#define VERSUS_UBI_OWNER_BASE_H

#include "versus_ubi_allocation.h"

// Four of the five destructor copies read install the vtable at VA 0x10be124c for this base
// and nothing else; the copy at file offset 0x261260 installs another one, 0x10be1b1c, so
// its base is a different class of the same shape. The two members are not identified; the
// class name is descriptive and invented.
class UbiOwnerBase : public ExtAlloc::OverrideAllocOperators {
public:
    virtual ~UbiOwnerBase()
    {
    }

    int unk_4;
    int unk_8;
};

#endif
