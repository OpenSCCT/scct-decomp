// alarm_light_methods.cpp -- AEAlarmLight: lights that pulse
#include "../../script/script_frame.h"
#include "../../sound/sound.h"
#include "../mission/echelon_level_info.h"
#include "echelon_light.h"
#include "alarm_light.h"

// AEAlarmLight::PostBeginPlay: overrides the virtual function in slot 81. One pulse lasts as long
// as the alarm sound.
void AEAlarmLight::PostBeginPlay()
{
    AEGameplayObjectLight::PostBeginPlay();
    for (INT i = 0; i < LinkedLights.Num(); i++) {
        const FsLinkedLight &Linked = LinkedLights(i);
        if (Linked.Light) {
            BYTE Lowest = (BYTE)(Linked.Light->LightBrightness * fMinPercent);
            MinBrightness.AddItem(Lowest);
            MaxBrightness.AddItem(Linked.Light->LightBrightness);
        }
    }
    if (((AEchelonLevelInfo *)Level)->AlertSound)
        fFadeTime = ((AEchelonLevelInfo *)Level)->AlertSound->GetDuration() + 0.5f;
    fFadeTime /= (FLOAT)(2 * PI);
    fIncrementer = appAsin(1.0);
}

// AEAlarmLight::execResetLights: script native. Gives the linked lights their full brightness and
// starts to change it.
void AEAlarmLight::execResetLights(FFrame &Stack, void *const Result)
{
    P_FINISH;
    for (INT i = 0; i < LinkedLights.Num(); i++) {
        const FsLinkedLight &Linked = LinkedLights(i);
        if (Linked.Light)
            Linked.Light->LightBrightness = MaxBrightness(i);
    }
    bTickMe = 1;
    HeatIntensity = 1.0f;
}
