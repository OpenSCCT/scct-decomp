// versus_core_field_iterator.h -- walks over a structure's fields of one class
#ifndef VERSUS_CORE_FIELD_ITERATOR_H
#define VERSUS_CORE_FIELD_ITERATOR_H

#include "unreal_types.h"
#include "versus_core_class_flags.h"

class UField;
class UStruct;

// The fields of class T of a structure and of the ones it inherits from. ClassFlag is the flag that
// marks T and the classes derived from it: the steps at 0x1f850 (properties) and 0x4efc0 (states)
// test it. Without one the step asks the field whether it is a T, as at 0x21e5d0.
template <class T, DWORD ClassFlag = 0> class TFieldIterator {
public:
    TFieldIterator(UStruct *InStruct)
        : Struct(InStruct), Field(InStruct ? InStruct->Children : 0)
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
    void IterateToNext();

protected:
    UStruct *Struct;
    UField *Field;
};

#endif
