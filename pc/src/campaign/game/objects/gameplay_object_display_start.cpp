// gameplay_object_display_start.cpp -- AEGameplayObjectDisplay: what the screen shows at the start
#include "gameplay_object_display.h"

// AEGameplayObjectDisplay::PostBeginPlay: overrides the virtual function in slot 81. Keeps the skin of the screen.
void AEGameplayObjectDisplay::PostBeginPlay()
{
    AEGameplayObjectLight::PostBeginPlay();
    DefaultScreenMaterial = 0;
    if (ScreenMaterialIndex < Skins.Num())
        DefaultScreenMaterial = Skins(ScreenMaterialIndex);
}

// AEGameplayObjectDisplay::HasAdvertisement: overrides the virtual function in slot 162.
bool AEGameplayObjectDisplay::HasAdvertisement()
{
    if (AdSystemData && bAdTexActive)
        return true;
    return false;
}
