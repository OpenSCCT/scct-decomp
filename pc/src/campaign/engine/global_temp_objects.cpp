// global_temp_objects.cpp -- UGlobalTempObjects: global pointers that a garbage collection clears
#include "global_temp_objects.h"

// UGlobalTempObjects::AddReference: puts a global pointer on the list.
void UGlobalTempObjects::AddReference(UObject **Reference)
{
    GlobalObjectPtrs.AddItem(Reference);
}

// UGlobalTempObjects::UGlobalTempObjects: the list itself is never collected.
UGlobalTempObjects::UGlobalTempObjects()
{
    AddToRoot();
}
