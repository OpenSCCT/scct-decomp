// gameservice_array_destructors.cpp -- destructors of the game service subsystem's members
//
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/containers.h"
#include "../core/array_free.h"
#include "../core/array_destroy.h"
#include "../core/array_remove.h"

#include "../ubi/ubi_account.h"
#include "gameservice_result.h"
#include "game_service_room.h"

template class TArray<FGameServiceResult>;
template class TArray<FRoomInfo>;

struct FServiceMembers {
    TArray<FGameServiceResult>  A;
    TArray<FRoomInfo>          B;
};

// Scaffolding for the link, not part of the unit.
void Driver_ServiceMembers(FServiceMembers *First, FServiceMembers *Second, FUbiAccount *Accounts,
                           INT NumAccounts)
{
    for (INT i = 0; i < NumAccounts; i++)
        (&Accounts[i])->~FUbiAccount();
    First->~FServiceMembers();
    Second->~FServiceMembers();
}
