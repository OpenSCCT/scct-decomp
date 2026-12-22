// versus_object_array_index.cpp -- indexing the array of objects an iterator walks
#include "versus_build.h"
#include "unreal_types.h"

class UnnamedClass_4bc0;

// The array of objects an iterator walks.
class FObjectArray {
public:
    UnnamedClass_4bc0 **Data;
    INT ArrayNum;
    INT ArrayMax;

    UnnamedClass_4bc0 *&operator()(INT Index);
};

// FObjectArray::operator()
__declspec(noinline) UnnamedClass_4bc0 *&FObjectArray::operator()(INT Index)
{
    return Data[Index];
}

// Scaffolding for the link, not part of the unit.
UnnamedClass_4bc0 *Driver_Index(FObjectArray *Array, INT Index)
{
    return (*Array)(Index);
}
