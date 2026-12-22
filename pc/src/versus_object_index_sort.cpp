// versus_object_index_sort.cpp -- qsort orders for lists of objects

#include "versus_core_objects.h"

// CompareLinkerIndex: objects by their place in the file; the name is ours
INT __cdecl CompareLinkerIndex(const void *A, const void *B)
{
    UObject *ObjectA = *(UObject **)A;
    UObject *ObjectB = *(UObject **)B;
    if (ObjectA->Linker && ObjectB->Linker)
        return ObjectA->LinkerIndex - ObjectB->LinkerIndex;
    else
        return 0;
}

// An object with a sort key at 0x110; which class it is has not been found.
struct FSortedObject {
    BYTE unk_0[0x110];
    INT SortKey;
};

// CompareSortKey: highest key first; the name is ours
INT __cdecl CompareSortKey(const void *A, const void *B)
{
    return (*(FSortedObject **)B)->SortKey - (*(FSortedObject **)A)->SortKey;
}
