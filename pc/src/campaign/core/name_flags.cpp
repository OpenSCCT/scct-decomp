// name_flags.cpp -- the flags of a name
#include "containers.h"
#include "../object/name.h"

// VIEW: part of FName, to be joined with name.h
struct FFlaggedName : public FName {
    void SetFlags(DWORD Set) const;
};

// FName::SetFlags (0x3d2480): adds flags to the entry of this name. The name is invented.
void FFlaggedName::SetFlags(DWORD Set) const
{
    Names(Index)->Flags |= Set;
}
