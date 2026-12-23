// versus_class_primes.h -- the part of UClass that numbers the classes; the names are invented
#ifndef VERSUS_CLASS_PRIMES_H
#define VERSUS_CLASS_PRIMES_H

#include "versus_array_storage.h"
#include "versus_object_globals.h"

template<class T> class TArray : public FArray {
public:
    ~TArray() { Remove(0, ArrayNum, sizeof(T)); }
    T &operator()(INT i) { return ((T *)Data)[i]; }
    INT Num() const { return ArrayNum; }

    INT Add(INT Count)
    {
        INT Index = ArrayNum;
        if ((ArrayNum += Count) > ArrayMax) {
            ArrayMax = ArrayNum + 3 * ArrayNum / 8 + 32;
            if (!Data)
                Data = GMalloc->Malloc(ArrayMax * sizeof(T), L"FArray::Add");
            else
                Data = GMalloc->Realloc(Data, ArrayMax * sizeof(T), L"FArray");
        }
        return Index;
    }
    INT AddItem(const T &Item)
    {
        INT Index = Add(1);
        (*this)(Index) = Item;
        return Index;
    }
};

class UClass;

class UObject {
public:
    virtual ~UObject();

    UBOOL IsA(UClass *Base) const;

    static TArray<UObject *> GObjObjects;

    BYTE    unk_4[0x24 - 0x4];
    UClass *Class;
};

class UClass : public UObject {
public:
    UClass *GetSuperClass() const { return SuperField; }
    UBOOL IsChildOf(const UClass *Base) const
    {
        for (const UClass *Test = this; Test; Test = Test->GetSuperClass())
            if (Test == Base)
                return 1;
        return 0;
    }
    void AssignPrime();
    static void AssignAllPrimes();

    static UClass PrivateStaticClass;

    UClass *SuperField;             // +0x28
    BYTE    unk_2c[0x10c - 0x2c];
    INT     Prime;                  // +0x10c
    INT     PrimeProduct;           // +0x110: the use count while the numbers are handed out
};

inline UBOOL UObject::IsA(UClass *Base) const
{
    for (UClass *Test = Class; Test; Test = Test->GetSuperClass())
        if (Test == Base)
            return 1;
    return 0;
}

// Walks the classes in the object table.
class FClassObjectIterator {
public:
    FClassObjectIterator() : Array(&UObject::GObjObjects), Index(-1) { First(); }
    // FAKEMATCH: the constructor calls operator++. The executable keeps that one call out of line
    // and expands the one in the loop, which this compiler does only for two functions.
    FClassObjectIterator &First();
    FClassObjectIterator &operator++()
    {
        while (++Index < Array->Num()
               && (!(*Array)(Index) || !(*Array)(Index)->IsA(&UClass::PrivateStaticClass)))
            ;
        return *this;
    }
    UClass *operator*() { return (UClass *)(*Array)(Index); }
    UClass *operator->() { return (UClass *)(*Array)(Index); }
    operator UBOOL() { return Index < Array->Num(); }

    TArray<UObject *> *Array;
    INT                Index;
};

extern const short *GClassPrimeCursor;      // the next unused number

#endif
