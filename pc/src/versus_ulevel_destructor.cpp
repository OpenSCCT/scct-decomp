// versus_ulevel_destructor.cpp -- the ULevel destructor and that of the member at 0x39e8
//
// The ULevel destructor is the one its class declares in versus_level_class_members.h.
#include "versus_level_class_members.h"
#include "versus_memory_operators.h"

// FLevelMember_39e8::~FLevelMember_39e8
FLevelMember_39e8::~FLevelMember_39e8()
{
    delete unk_14;
    for (INT i = 0; i < unk_4.Num(); i++)
        GMalloc->Free(unk_4(i));
    GMalloc->Free(unk_3c);
}

// Destroys a level, so that this object file holds its destructor.
void DestroyLevel(ULevel *Level)
{
    Level->ULevel::~ULevel();
}
