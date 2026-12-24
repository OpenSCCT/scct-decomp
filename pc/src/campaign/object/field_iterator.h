// field_iterator.h -- walks over the fields of one class in a structure
//
// The name and the members are taken over from Versus. Campaign asks each field whether it is a T.
#ifndef CAMPAIGN_OBJECT_FIELD_ITERATOR_H
#define CAMPAIGN_OBJECT_FIELD_ITERATOR_H

#include "class.h"

// The fields of class T of a structure and of the ones it inherits from.
template<class T> class TFieldIterator {
public:
    TFieldIterator(UStruct *InStruct) : Struct(InStruct), Field(InStruct ? InStruct->Children : 0)
    {
        IterateToNext();
    }
    operator UBOOL() const { return Field != 0; }
    void operator++()
    {
        Field = Field->Next;
        IterateToNext();
    }
    T *operator*() const { return (T *)Field; }
    T *operator->() const { return (T *)Field; }
    UStruct *GetStruct() const { return Struct; }

protected:
    void IterateToNext();

    UStruct *Struct;
    UField  *Field;
};

// Goes on to the next T, from the present field on. 0x19a90 for properties.
template<class T> void TFieldIterator<T>::IterateToNext()
{
    while (Struct) {
        while (Field) {
            if (Field->IsA(T::StaticClass()))
                return;
            Field = Field->Next;
        }
        Struct = Struct->GetInheritanceSuper();
        if (Struct)
            Field = Struct->Children;
    }
}

// The field of class T with a name, or 0. 0xe41b0 for properties. The name of the function is invented.
template<class T> T *FindField(UStruct *Owner, const TCHAR *Name)
{
    for (TFieldIterator<T> It(Owner); It; ++It) {
        if (appStricmp(It->GetName(), Name) == 0)
            return *It;
    }
    return 0;
}

#endif // CAMPAIGN_OBJECT_FIELD_ITERATOR_H
