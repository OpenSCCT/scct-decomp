// versus_empty_array_slot.cpp -- a virtual function that answers an empty array or string
#include "versus_build.h"
#include "unreal_types.h"

// Three members, all zero, and a destructor: an FString or a TArray, which the code of this
// function does not tell apart.
class FEmptyArray {
public:
    FEmptyArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    ~FEmptyArray();

    void *Data;
    INT ArrayNum;
    INT ArrayMax;
};

// The class is not identified: a vtable holds this function at 0x10c0d8e4.
class FUnknown_10c0d8e4 {
public:
    virtual FEmptyArray UnkFunc_1090c930(INT unk_1, INT unk_2, INT unk_3);
};

// FUnknown_10c0d8e4::UnkFunc_1090c930
FEmptyArray FUnknown_10c0d8e4::UnkFunc_1090c930(INT unk_1, INT unk_2, INT unk_3)
{
    return FEmptyArray();
}
