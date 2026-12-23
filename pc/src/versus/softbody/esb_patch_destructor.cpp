// esb_patch_destructor.cpp -- destroying the soft body of a patch
#include "esb_classes.h"
#include "../core/memory_operators.h"
#include "../object/object_destroy.h"

// UESBPatch::~UESBPatch
UESBPatch::~UESBPatch() { ConditionalDestroy(); }

// Scaffolding for the link, not part of the unit.
// TArray<FStreamVertex>::~TArray (0x1ee510)
template<> __declspec(noinline) TArray<FStreamVertex>::~TArray()
{
    FArray::Remove(0, ArrayNum, sizeof(FStreamVertex));
}
void Driver_EsbPatchDestructor(UESBPatch *Patch, TArray<FStreamVertex> *Vertices)
{
    Patch->UESBPatch::~UESBPatch();
    Patch[1].UESBPatch::~UESBPatch();
    Vertices->~TArray();
}
