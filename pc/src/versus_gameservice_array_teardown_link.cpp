// versus_gameservice_array_teardown_link.cpp -- the destructors of the game service's arrays
//
// Link context only, never a unit of its own. UGameServiceSubsystem's exception clean-up calls
// these destructors, and the link picks how they take the array from their bodies. They are
// recorded at 0x170550, 0x170640 and 0x1706e0. Only the element sizes matter here.
#include "versus_build.h"
#include "versus_owning_arrays.h"

struct FGameServiceAccount {
    ~FGameServiceAccount();
    BYTE unk_0[0x1c];
};
struct FGameServiceMatch { BYTE unk_0[0x414]; };
struct FGameServiceResult { BYTE unk_0[0x44]; };

template class TArray<FGameServiceAccount>;
template class TArray<FGameServiceMatch>;
template class TArray<FGameServiceResult>;
