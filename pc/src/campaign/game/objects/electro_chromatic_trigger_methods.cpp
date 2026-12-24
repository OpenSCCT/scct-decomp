// electro_chromatic_trigger_methods.cpp -- AEElectroChromaticTrigger: makes glass clear or opaque
#include "electro_chromatic_glass.h"
#include "electro_chromatic_trigger.h"

// AEElectroChromaticTrigger::PostBeginPlay: overrides the virtual function in slot 81. The glass
// starts in the state that belongs to the state of the switch.
void AEElectroChromaticTrigger::PostBeginPlay()
{
    AESwitchObject::PostBeginPlay();

    static FName s_On(L"s_On", FNAME_Intrinsic);
    static FName s_Off(L"s_Off", FNAME_Intrinsic);
    static FName s_Translucent(L"s_Translucent", FNAME_Intrinsic);
    static FName s_Opaque(L"s_Opaque", FNAME_Intrinsic);
    FName GlassState;
    if (InitialState == s_On)
        GlassState = s_Translucent;
    else
        GlassState = s_Opaque;
    for (INT i = 0; i < GlassSet.Num(); i++) {
        FsDelayedActor &Set = GlassSet(i);
        for (INT j = 0; j < Set.Glass.Num(); j++) {
            AEElectroChromaticGlass *Glass = Set.Glass(j);
            if (Glass) {
                Glass->InitialState = GlassState;
                Glass->ElectroTrigger = this;
                iTotalGlasses++;
            }
        }
    }
}
