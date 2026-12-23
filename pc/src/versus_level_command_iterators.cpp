// versus_level_command_iterators.cpp -- object iterators the level's console commands use
#include "versus_build.h"
#include "versus_unreal_object.h"

template<class T> class TObjectArray {
public:
    T *Data;
    INT ArrayNum;
    INT ArrayMax;
    INT Num() const { return ArrayNum; }
    T &operator()(INT Index) { return Data[Index]; }
};
extern TObjectArray<UObject *> GObjObjects;

class UFilterClass : public UObject {
public:
    UFilterClass *SuperField;
};

inline UBOOL IsA(UObject *Object, UFilterClass *Base)
{
    for (UFilterClass *Class = (UFilterClass *)Object->Class; Class; Class = Class->SuperField)
        if (Class == Base)
            return 1;
    return 0;
}

// Walks the object table and stops at each object of the class or of one derived from it.
template<class T> class TObjectIterator {
public:
    __declspec(noinline) TObjectIterator() : Array(&GObjObjects), Index(-1) { ++*this; }
    __declspec(noinline) TObjectIterator &operator++()
    {
        while (++Index < Array->Num() &&
               (!(*Array)(Index) || !IsA((*Array)(Index), T::StaticClass())))
            ;
        return *this;
    }
    __declspec(noinline) operator UBOOL() { return Index < Array->Num(); }
    UObject *operator*() { return (*Array)(Index); }

    TObjectArray<UObject *> *Array;
    INT Index;
};

class UMeshAnimation : public UObject {
public:
    static UFilterClass PrivateStaticClass;
    static UFilterClass *StaticClass() { return &PrivateStaticClass; }
};
class UPolys : public UObject {
public:
    static UFilterClass PrivateStaticClass;
    static UFilterClass *StaticClass() { return &PrivateStaticClass; }
};

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_f83f0()
{
    Escape(UMeshAnimation::StaticClass());
    Escape(UPolys::StaticClass());
    for (TObjectIterator<UMeshAnimation> A; A; ++A)
        Escape(*A);
    for (TObjectIterator<UPolys> B; B; ++B)
        Escape(*B);
}
void Driver_f83f0_2()
{
    for (TObjectIterator<UMeshAnimation> A; A; ++A)
        Escape(*A);
    for (TObjectIterator<UPolys> B; B; ++B)
        Escape(*B);
}
