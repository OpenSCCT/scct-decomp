// rope.cpp -- destroying the soft body of a rope
#include "esb_classes.h"
#include "../core/memory_operators.h"
#include "../object/object_destroy.h"

// UESBRope::~UESBRope
UESBRope::~UESBRope() { ConditionalDestroy(); }

// Scaffolding for the link, not part of the unit.
// TArray<FStreamVertex>::~TArray (0x1ee510)
template<> __declspec(noinline) TArray<FStreamVertex>::~TArray()
{
    FArray::Remove(0, ArrayNum, sizeof(FStreamVertex));
}
void Driver_EsbRopeDestructor(UESBRope *Rope, TArray<FStreamVertex> *Vertices)
{
    Rope->UESBRope::~UESBRope();
    Rope[1].UESBRope::~UESBRope();
    Vertices->~TArray();
}
