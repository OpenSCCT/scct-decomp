// game_service_array_destructors.cpp -- destructors of the game service's record arrays
//
// Only the size of each element is known, from the FArray::Remove call its array makes.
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
    INT ArrayNum;
    INT ArrayMax;
};

template<class T> class TArray : public FArray {
public:
    ~TArray() { Remove(0, ArrayNum, sizeof(T)); }
};

struct FServiceRecord_1C { BYTE unk_0[0x1c]; };
struct FServiceRecord_2C { BYTE unk_0[0x2c]; };
struct FServiceRecord_34 { BYTE unk_0[0x34]; };
struct FServiceRecord_50 { BYTE unk_0[0x50]; };
struct FServiceRecord_68 { BYTE unk_0[0x68]; };
struct FServiceRecord_7C { BYTE unk_0[0x7c]; };
struct FServiceRecord_84 { BYTE unk_0[0x84]; };

template class TArray<FServiceRecord_1C>;
template class TArray<FServiceRecord_2C>;
template class TArray<FServiceRecord_34>;
template class TArray<FServiceRecord_50>;
template class TArray<FServiceRecord_68>;
template class TArray<FServiceRecord_7C>;
template class TArray<FServiceRecord_84>;

struct FServiceArrays {
    TArray<FServiceRecord_1C> A;
    TArray<FServiceRecord_2C> B;
    TArray<FServiceRecord_34> C;
    TArray<FServiceRecord_50> D;
    TArray<FServiceRecord_68> E;
    TArray<FServiceRecord_7C> F;
    TArray<FServiceRecord_84> G;
};

// Scaffolding for the link, not part of the unit.
void Driver_ServiceArrays(FServiceArrays *First, FServiceArrays *Second)
{
    First->~FServiceArrays();
    Second->~FServiceArrays();
}
