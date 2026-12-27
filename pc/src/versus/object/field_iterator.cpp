// field_iterator.cpp -- the steps of the walks over the fields of a structure, by class of field
#include "class_core.h"
#include "property_types.h"

// Goes on to the next field that is a T, here or in the structures this one inherits from.
template <class T, DWORD ClassFlag> void TFieldIterator<T, ClassFlag>::IterateToNext()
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

template class TFieldIterator<UField>;
template class TFieldIterator<UDelegateProperty>;

// Scaffolding for the link, not part of the units.
void Escape(void *);

void Driver_FieldIterators(TFieldIterator<UField> *Fields, TFieldIterator<UDelegateProperty> *Delegates)
{
    Fields->IterateToNext();
    Escape(Fields);
    Delegates->IterateToNext();
    Escape(Delegates);
}
