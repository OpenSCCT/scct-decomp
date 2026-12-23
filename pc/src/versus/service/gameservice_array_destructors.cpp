// gameservice_array_destructors.cpp -- destructors of the game service subsystem's members
//
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"

class FArray {
public:
    ~FArray()
    {
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
        }
        ArrayNum = ArrayMax = 0;
    }
    void Remove(INT Index, INT Count, INT ElementSize);

    void *Data;
    INT   ArrayNum;
    INT   ArrayMax;
};

template<class T> class TArray : public FArray {
public:
    ~TArray() { Remove(0, ArrayNum, sizeof(T)); }
};

class FString : public FArray {
public:
    ~FString();
};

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
