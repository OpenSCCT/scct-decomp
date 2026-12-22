// versus_object_construction.h -- allocation, arrays and strings as object constructors use them
#ifndef VERSUS_OBJECT_CONSTRUCTION_H
#define VERSUS_OBJECT_CONSTRUCTION_H

#include "versus_build.h"
#include "unreal_object.h"
#include "unreal_math.h"

enum EInternal { EC_Internal };
enum ENoInit { E_NoInit };

inline void *operator new(unsigned int, EInternal *Storage) { return Storage; }
inline void operator delete(void *, EInternal *) {}

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

class FArray {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;

    FArray(ENoInit) {}
    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    FArray(INT InNum, INT ElementSize) : ArrayNum(InNum), ArrayMax(InNum)
    {
        Data = 0;
        if (ArrayMax)
            Realloc(ElementSize);
    }
    ~FArray()
    {
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
        }
        ArrayNum = ArrayMax = 0;
    }
    void Remove(INT Index, INT Count, INT ElementSize);     // RVA 0x119c0
    void Realloc(INT ElementSize);                          // RVA 0x4600
};

template<class T> class TArray : public FArray {
public:
    TArray() {}
    explicit TArray(INT InNum) : FArray(InNum, sizeof(T)) {}
    TArray(ENoInit) : FArray(E_NoInit) {}
    ~TArray() { Remove(0, ArrayNum); }
    T &operator()(INT Index) { return ((T *)Data)[Index]; }
    void Remove(INT Index, INT Count)
    {
        for (INT i = Index; i < Index + Count; i++)
            (&(*this)(i))->~T();
        FArray::Remove(Index, Count, sizeof(T));
    }
};

// An array that also records the object it belongs to.
template<class T> class TTransArray : public TArray<T> {
public:
    UObject *Owner;
    TTransArray(UObject *InOwner, INT InNum = 0) : TArray<T>(InNum), Owner(InOwner) {}
};

// An array without a capacity field.
class FSimpleArray {
public:
    void *Data;
    INT ArrayNum;
    FSimpleArray() : Data(0), ArrayNum(0) {}
    ~FSimpleArray()
    {
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
        }
        ArrayNum = 0;
    }
    void Remove(INT Index, INT Count, INT ElementSize);     // RVA 0x11aa0
};

template<class T> class TSimpleArray : public FSimpleArray {
public:
    ~TSimpleArray() { Remove(0, ArrayNum, sizeof(T)); }
};

class FString : public TArray<TCHAR> {
public:
    FString(ENoInit) : TArray<TCHAR>(E_NoInit) {}
    ~FString();                                             // RVA 0x48b0
};

// A string member of a script class: the class object supplies its value.
class FStringNoInit : public FString {
public:
    FStringNoInit() : FString(E_NoInit) {}
};

#endif
