// versus_material_iterator.cpp -- the constructor of TObjectIterator<UMaterial>
//
// The iterator visits every live object that is a material.
#include "versus_script_object_types.h"

inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    for (UField *Super = Class; Super; Super = Super->SuperField) {
        if (Super == SomeBase)
            return 1;
    }
    return 0;
}

class UMaterial : public UObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

extern TArray<UObject *> GObjObjects;

class FObjectIterator {
public:
    ~FObjectIterator();
    operator UBOOL() const { return Index < Objects->ArrayNum; }
    UObject *operator*() const { return ((UObject **)Objects->Data)[Index]; }

protected:
    TArray<UObject *> *Objects;
    INT Index;
};

template<class T> class TObjectIterator : public FObjectIterator {
public:
    TObjectIterator();
    __declspec(noinline) TObjectIterator &operator++();
};

// Moves to the next object of class T.
template<class T> TObjectIterator<T> &TObjectIterator<T>::operator++()
{
    while (++Index < Objects->ArrayNum && (!**this || !(**this)->IsA(T::StaticClass())))
        ;
    return *this;
}

// TObjectIterator<UMaterial>::TObjectIterator
template<class T> __declspec(noinline) TObjectIterator<T>::TObjectIterator()
{
    Objects = &GObjObjects;
    Index = -1;
    ++*this;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_VisitMaterials()
{
    Escape(&GObjObjects);
    Escape(&UMaterial::PrivateStaticClass);
    for (TObjectIterator<UMaterial> It; It; ++It)
        Escape(*It);
}
