// versus_object_compact.cpp -- closes the gaps in the table of objects

#include "versus_core_objects.h"

// Gives back the memory an array holds beyond its elements.
template<class T> inline void ShrinkArray(TArray<T> &Array)
{
    if (Array.ArrayMax != Array.ArrayNum) {
        Array.ArrayMax = Array.ArrayNum;
        Array.Data = GMalloc->Realloc(Array.Data, Array.ArrayMax * sizeof(T), L"FArray");
    }
}

// Frees an array's memory and leaves it empty.
template<class T> inline void EmptyArray(TArray<T> &Array)
{
    Array.ArrayNum = 0;
    if (Array.Data) {
        GMalloc->Free(Array.Data);
        Array.Data = 0;
        Array.ArrayMax = 0;
    }
}

// CompactObjectTable, name invented
void CompactObjectTable()
{
    TArray<UObject *> Unused;       // retail builds and destroys an array it never fills
    INT NewIndex = 0;
    for (INT i = 0; i < UObject::GObjObjects.Num(); i++) {
        UObject *Object = UObject::GObjObjects(i);
        if (Object) {
            Object->Index = NewIndex;
            UObject::GObjObjects(NewIndex++) = Object;
        }
    }
    INT FreeCount = UObject::GObjObjects.Num() - NewIndex;
    UObject::GObjObjects.Remove(NewIndex, FreeCount);
    ShrinkArray(UObject::GObjObjects);
    EmptyArray(UObject::GObjAvailable);
}

// Scaffolding for the link, not part of the unit.
void Driver_CompactObjectTable()
{
    CompactObjectTable();
}
