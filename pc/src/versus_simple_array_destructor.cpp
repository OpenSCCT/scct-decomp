// versus_simple_array_destructor.cpp -- the destructor of an array of eight-byte items that keeps
// no capacity
//
// versus_vd3_item_0364.cpp has the same destructor under TArray's name. The storage it frees when
// an exception passes is that of the two-field array, whose destructor is at 0xca50.
#include "versus_malloc.h"

// An array without a capacity field.
class FSimpleArray {
public:
    void *Data;
    INT ArrayNum;

    ~FSimpleArray()
    {
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
        }
        ArrayNum = 0;
    }
    void Remove(INT Index, INT Count, INT ElementSize);     // 0x11aa0
};

template<class T> class TSimpleArray : public FSimpleArray {
public:
    ~TSimpleArray() { Remove(0, ArrayNum, sizeof(T)); }
};

struct FElement_8 { BYTE unk_0[0x8]; };

// Scaffolding for the link, not part of the unit.
void Driver_SimpleArray(TSimpleArray<FElement_8> *Arrays)
{
    Arrays[0].~TSimpleArray();
    Arrays[1].~TSimpleArray();
}
