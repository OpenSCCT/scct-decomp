// versus_sbase_actor_array_link.cpp -- TArray<AActor *>'s copy constructor (retail 0x10ff00) and
// destructor (retail 0x17bf30) as context for the units that copy the level's actor list
#include "versus_sbase_hud_layout.h"
#include "versus_malloc.h"

extern const TCHAR FArray_ProtectedCstorTag[];

inline FArray::~FArray()
{
    if (Data) {
        GMalloc->Free(Data);
        Data = 0;
    }
    ArrayNum = ArrayMax = 0;
}

inline FArray::FArray(INT InNum, INT ElementSize) : ArrayNum(InNum), ArrayMax(InNum)
{
    if (!ArrayMax)
        Data = 0;
    else
        Data = GMalloc->Malloc(ArrayMax * ElementSize, FArray_ProtectedCstorTag);
}

inline void *operator new(size_t Size, void *Place) { return Place; }

template<class T> __declspec(noinline) TArray<T>::TArray(const TArray &Other)
    : FArray(Other.ArrayNum, sizeof(T))
{
    ArrayNum = 0;
    for (INT i = 0; i < Other.ArrayNum; i++)
        new (&(*this)(FArray::Add(1, sizeof(T)))) T(((T *)Other.Data)[i]);
}

template<class T> __declspec(noinline) TArray<T>::~TArray()
{
    FArray::Remove(0, ArrayNum, sizeof(T));
}

// Scaffolding for the link: the two functions called from ordinary code.
void Escape(void *);
void Driver_ActorArray(TArray<AActor *> *Array, TArray<AActor *> *Other)
{
    TArray<AActor *> Copy(*Array);
    TArray<AActor *> Second(*Other);
    Escape(&Copy);
    Escape(&Second);
}
