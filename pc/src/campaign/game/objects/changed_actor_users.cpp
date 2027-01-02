// changed_actor_users.cpp -- the list of those whom AEChangedActorManager asks about changed objects
// The names are those of the project's own array class and of the structure in the scripts.

#include "changed_actor_manager.h"

// TArray<FUserInfo>::Last (0x2e7ee0) -- an entry counted from the end.
template FUserInfo &TArray<FUserInfo>::Last(INT Count);

// Invented: makes the compiler put out the assignment of FUserInfo (0x2e8910), which nobody wrote.
void CopyUserInfo(FUserInfo &Target, const FUserInfo &Source)
{
    Target = Source;
}
