// echelon_light_state.cpp -- AELight: how bright the light is, and the lamps that control it
#include "../mission/echelon_level_info.h"
#include "echelon_light.h"
#include "gameplay_object_light.h"

// VIEW: part of AEAIManager, to be joined with ../ai/ai_manager.h. The name of the class and that of the method are
// invented.
class FShadowLightList {
public:
    void AddShadowDetectLight(AELight *Light);  // 0x2dee00
};

// AELight::PreBeginPlay: a light that flickers starts with that type. The kind of light and its heat are kept as they
// were at the start. The vtable and the C++ block of the script class name it.
void AELight::PreBeginPlay()
{
    ALight::PreBeginPlay();
    if (bFlickers)
        LightType = LT_Flicker;
    InitialLightType = LightType;
    InitialHeatIntensity = HeatIntensity;
}

// AELight::PostBeginPlay: a light whose shadows soldiers can see is given to the AI manager. The vtable and the C++ block
// of the script class name it.
void AELight::PostBeginPlay()
{
    ALight::PostBeginPlay();
    if (bCastShadows && bNPCShadowDetect)
        ((FShadowLightList *)((AEchelonLevelInfo *)Level)->LevelAIManager)->AddShadowDetectLight(this);
}

// AELight::ProcessTurn: switches the light on or off. The C++ block of the script class declares it.
void AELight::ProcessTurn(UBOOL bOn)
{
    LightType = bOn ? LT_Steady : LT_None;
}

// AELight::PreBuild: notes whether a lamp controls the light. The vtable and the C++ block of the script class name it.
void AELight::PreBuild()
{
    bHasController = LightCtrls.Num() > 0;
}

// AELight::CalculateBrightness: adds up the brightness and the heat of the lamps that are on. The C++ block of the
// script class declares it.
void AELight::CalculateBrightness()
{
    bDeadLight = 1;
    LightSpecularBrightness = 0;
    LightBrightness = 0;
    HeatIntensity = 0.0f;
    INT Count = LightCtrls.Num();
    for (INT i = 0; i < LightCtrls.Num(); i++) {
        FstLightCtrlInfo &Info = LightCtrls(i);
        if (Info.Light) {
            if ((Info.bNormal && (Info.Light->iStatusFlags & 1)) || (!Info.bNormal && !(Info.Light->iStatusFlags & 1))) {
                LightBrightness = (BYTE)(LightBrightness + fLightBrightnessDist);
                LightSpecularBrightness = (BYTE)(LightSpecularBrightness + fSpecBrightnessDist);
            }
            FLOAT Heat;
            if (Info.Light->HeatIntensity >= Info.Light->DefaultHeatIntensity)
                Heat = Info.Light->HeatIntensity
                    / (Info.Light->DefaultHeatIntensity > Info.Light->InitialHeatIntensity
                            ? Info.Light->DefaultHeatIntensity : Info.Light->InitialHeatIntensity);
            else
                Heat = Info.Light->HeatIntensity / Info.Light->DefaultHeatIntensity;
            HeatIntensity += Clamp(Heat, 0.0f, 1.0f) * InitialHeatIntensity / Count;
            if (!(Info.Light->iStatusFlags & 4))
                bDeadLight = 0;
        }
    }
}

// AELight::RefreshStatus: switches the light to what its lamps give. The C++ block of the script class declares it.
void AELight::RefreshStatus()
{
    if (bDeadLight)
        return;
    CalculateBrightness();
    if (LightBrightness || LightSpecularBrightness)
        LightType = IsFlickering() ? LT_Flicker : LT_Steady;
    else
        LightType = LT_None;
}

// AELight::Flicker: lets the light flicker or stops it. The C++ block of the script class declares it.
void AELight::Flicker(UBOOL bOn)
{
    if (!bDeadLight) {
        bFlickers = bOn;
        LightType = IsFlickering() ? LT_Flicker : LT_Steady;
    }
}

// AELight::SetController: adds a lamp that controls the light and shares the brightness out among the lamps. The C++
// block of the script class declares it.
void AELight::SetController(AEGameplayObjectLight *goLight, UBOOL bNormal)
{
    FstLightCtrlInfo &Info = LightCtrls(LightCtrls.AddZeroed());
    Info.Light = goLight;
    Info.bNormal = bNormal;
    bHasController = 1;
    fLightBrightnessDist = LightBrightness / LightCtrls.Num();
    fSpecBrightnessDist = LightSpecularBrightness / LightCtrls.Num();
}
