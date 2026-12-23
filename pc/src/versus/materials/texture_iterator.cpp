// texture_iterator.cpp -- TObjectIterator<UTexture>'s constructor (0xe2f60)
#include "../build.h"
#include "../../unreal_types.h"
#include "../object/object.h"


template <class T> class TArray {
public:
    INT Num() const { return ArrayNum; }
    T &operator()(INT Index) { return Data[Index]; }

    T  *Data;
    INT ArrayNum;
    INT ArrayMax;
};

class UClass;

class UClass : public UObject {
public:
    UClass *SuperField;
};

inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    for (UClass *TempClass = Class; TempClass; TempClass = TempClass->SuperField)
        if (TempClass == SomeBase)
            return 1;
    return 0;
}

class UTexture : public UObject {
public:
    static UClass *StaticClass() { return &PrivateStaticClass; }
    static UClass PrivateStaticClass;
};

// Visits every live object of class T.
template <class T> class TObjectIterator {
public:
    TObjectIterator();
    TObjectIterator<T> &operator++();

protected:
    TArray<UObject *> *Objects;
    INT                Index;
};

// TObjectIterator<T>::TObjectIterator
template <class T> __declspec(noinline) TObjectIterator<T>::TObjectIterator()
    : Objects(&UObject::GObjObjects), Index(-1)
{
    ++*this;
}

// TObjectIterator<T>::operator++, 0xe2f80
template <class T> __declspec(noinline) TObjectIterator<T> &TObjectIterator<T>::operator++()
{
    while (++Index < Objects->Num()
        && (!(*Objects)(Index) || !(*Objects)(Index)->IsA(T::StaticClass())))
        ;
    return *this;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_TextureIterator()
{
    TObjectIterator<UTexture> First;
    TObjectIterator<UTexture> Second;
    ++First;
    ++Second;
    Escape(&First);
    Escape(&Second);
}
