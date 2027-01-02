// power_box_start.cpp -- AEPowerBox::PostBeginPlay

#include "power_box.h"

// AEPowerBox::PostBeginPlay (0x2fb350) -- tells every object that gets its power here where it comes from. The name is
// that of the virtual function.
void AEPowerBox::PostBeginPlay()
{
    AEGameplayObject::PostBeginPlay();
    for (INT i = 0; i < PoweredObjects.Num(); i++) {
        if (PoweredObjects(i))
            PoweredObjects(i)->PowerBox = this;
    }
}
