// array_instances.cpp -- array destructors and Min<DOUBLE> that the link kept as functions
//
// The shapes are those of Unreal Engine 2 UnTemplate.h. The array of two fields has no recovered
// name; FSimpleArray is invented.

#include "../build.h"
#include "../../unreal_types.h"
#include "memory_allocator.h"
#include "containers.h"
#include "array_free.h"
#include "array_destroy.h"
#include "array_remove.h"

/* Versus array without a capacity field. */
class FSimpleArray
{
public:
    ~FSimpleArray()
    {
        if (Data)
        {
            GMalloc->Free(Data);
            Data = 0;
        }
        ArrayNum = 0;
    }
    void Remove(INT Index, INT Count, INT ElementSize);

    void *Data;
    INT ArrayNum;
};

template<class T> class TSimpleArray : public FSimpleArray
{
public:
    ~TSimpleArray()
    {
        Remove(0, ArrayNum);
    }
    void Remove(INT Index, INT Count = 1)
    {
        FSimpleArray::Remove(Index, Count, sizeof(T));
    }
};

struct FEightBytes { INT A, B; }; // an 8-byte element of unknown type

template TArray<BYTE>::~TArray();
template TSimpleArray<BYTE>::~TSimpleArray();
template TArray<FEightBytes>::~TArray();

template<class T> inline T Min(const T A, const T B)
{
    return (A <= B) ? A : B;
}
template DOUBLE Min(const DOUBLE, const DOUBLE);

// TArray::Empty
template <class T> __declspec(noinline) void TArray<T>::Empty(INT Slack)
{
    FArray::Empty(sizeof(T), Slack);
}
template void TArray<FLOAT>::Empty(INT Slack);

// Scaffolding for the link, not part of the units.
void Driver_Empty(TArray<FLOAT> *First, TArray<FLOAT> *Second, INT Slack)
{
    First->Empty(Slack);
    Second->Empty(0);
}
