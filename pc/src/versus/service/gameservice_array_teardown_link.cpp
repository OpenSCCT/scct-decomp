// gameservice_array_teardown_link.cpp -- the destructors of the game service's arrays
//
// Link context only, never a unit of its own. UGameServiceSubsystem's exception clean-up calls
// these destructors, and the link picks how they take the array from their bodies. They are
// recorded at 0x170550, 0x170640 and 0x1706e0.
#include "../build.h"
#include "../core/owning_arrays.h"

// A dynamic string; its destructor is a function of its own.
class FString : public FArray {
public:
    ~FString();
};

#include "../ubi/ubi_account.h"
#include "gameservice_result.h"
#include "game_service_room.h"

template class TArray<FUbiAccount>;
template class TArray<FRoomInfo>;
template class TArray<FGameServiceResult>;
