// versus_gameservice_array_destructors.cpp -- destructors of the game service subsystem's members
//
// Only the size of an array's element is known, from the FArray::Remove call its array makes.
#include "versus_build.h"
#include "unreal_types.h"
#include "versus_malloc.h"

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

// A saved account.
struct FGameServiceAccount {
    FString Name;
    FString Password;
    _WORD   Flags;

    ~FGameServiceAccount();
};

// FGameServiceAccount::~FGameServiceAccount
FGameServiceAccount::~FGameServiceAccount()
{
}

struct FServiceRecord_44 { BYTE unk_0[0x44]; };
struct FServiceRecord_414 { BYTE unk_0[0x414]; };

template class TArray<FServiceRecord_44>;
template class TArray<FServiceRecord_414>;

struct FServiceMembers {
    TArray<FServiceRecord_44>  A;
    TArray<FServiceRecord_414> B;
    FGameServiceAccount        C;
};

// Scaffolding for the link, not part of the unit.
void Driver_ServiceMembers(FServiceMembers *First, FServiceMembers *Second)
{
    First->~FServiceMembers();
    Second->~FServiceMembers();
}
