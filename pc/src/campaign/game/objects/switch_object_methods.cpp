// switch_object_methods.cpp -- AESwitchObject: a switch and the objects that it sets off
#include "switch_object.h"

// AESwitchObject::PostBeginPlay: overrides the virtual function in slot 81. The switch owns the
// linked objects. Empty links go.
void AESwitchObject::PostBeginPlay()
{
    AEGameplayObject::PostBeginPlay();
    for (INT i = 0; i < TriggeredObjects.Num();) {
        if (TriggeredObjects(i)) {
            TriggeredObjects(i)->SetOwner(this);
            i++;
        } else
            TriggeredObjects.Remove(i);
    }
}
