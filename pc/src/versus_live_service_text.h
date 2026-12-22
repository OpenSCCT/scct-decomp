// versus_live_service_text.h -- the array and string classes as the ladder natives use them
//
// The shared headers skip their own copies once VERSUS_ARRAYS_H is defined: this one adds the
// text constructors and the destructor of an array of structures. Include it first.
#ifndef VERSUS_LIVE_SERVICE_TEXT_H
#define VERSUS_LIVE_SERVICE_TEXT_H

#include "unreal_types.h"

#define VERSUS_ARRAYS_H

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

// The untyped storage of every dynamic array.
class FArray {
public:
    void *Data;
    INT   ArrayNum;
    INT   ArrayMax;

    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    ~FArray()
    {
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
        }
        ArrayNum = ArrayMax = 0;
    }
    void Remove(INT Index, INT Count, INT ElementSize);
};

// A dynamic array of T.
template<class T> class TArray : public FArray {
public:
    TArray() {}
    ~TArray() { Remove(0, ArrayNum); }
    T &operator()(INT Index) { return ((T *)Data)[Index]; }
    void Remove(INT Index, INT Count);
};

template<class T> __declspec(noinline) void TArray<T>::Remove(INT Index, INT Count)
{
    for (INT i = Index; i < Index + Count; i++)
        (&(*this)(i))->~T();
    FArray::Remove(Index, Count, sizeof(T));
}

// A dynamic string: an array of TCHAR that includes the terminating zero.
class FString {
public:
    void *Data;
    INT   ArrayNum;
    INT   ArrayMax;

    FString() : Data(0), ArrayNum(0), ArrayMax(0) {}
    FString(const FString &Other);
    FString(const TCHAR *Text);
    FString(const ANSICHAR *Text);
    ~FString();
    FString &operator=(const FString &Other);
    FString &operator=(const TCHAR *Text);
    const TCHAR *operator*() const { return ArrayNum ? (const TCHAR *)Data : L""; }
};

#endif // VERSUS_LIVE_SERVICE_TEXT_H
