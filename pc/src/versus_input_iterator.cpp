// versus_input_iterator.cpp -- the iterator over the live input objects: its constructor, which
// stops at the first, and its step to the next
#include "versus_sbase_hud_layout.h"

// Engine.Input; none of its members is used here.
class UInput : public UObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

extern TArray<UObject *> GObjObjects;       // every live object

inline UBOOL IsOfClass(UObject *Object, UClass *Base)
{
    for (UStruct *Class = Object->Class; Class; Class = Class->GetSuperStruct())
        if (Class == Base)
            return 1;
    return 0;
}

// Walks over every live object.
class FObjectIterator {
protected:
    FObjectIterator(INT InIndex) : Objects(&GObjObjects), Index(InIndex) {}

    TArray<UObject *> *Objects;
    INT                Index;
};

// Walks over every live object of a class.
template <class T> class TObjectIterator : public FObjectIterator {
public:
    TObjectIterator();
    TObjectIterator &operator++();
};

// TObjectIterator<UInput>::TObjectIterator
template <class T> __declspec(noinline) TObjectIterator<T>::TObjectIterator() : FObjectIterator(-1)
{
    ++*this;
}

// TObjectIterator<UInput>::operator++
template <class T> TObjectIterator<T> &TObjectIterator<T>::operator++()
{
    while (++Index < Objects->Num()
           && (!(*Objects)(Index) || !IsOfClass((*Objects)(Index), T::StaticClass())))
        ;
    return *this;
}

template class TObjectIterator<UInput>;

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_InputIterator()
{
    TObjectIterator<UInput> It;
    Escape(&It);
    TObjectIterator<UInput> Other;
    Escape(&Other);
}
