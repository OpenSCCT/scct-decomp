// light_editor_icon.cpp -- ALight: the picture that stands for a light in the editor
#include "../engine/editor_globals.h"
#include "../materials/texture_object.h"
#include "../object/class.h"
#include "lights.h"

#define LIGHT_ICON(Name) \
    Cast<UTexture>(UObject::StaticFindObject(UTexture::StaticClass(), (UObject *)-1, L"Engine." Name))

// ALight::VirtualSlot167: chooses the picture by the effect of the light and by what it lights. The class has no name
// for the function.
void ALight::VirtualSlot167()
{
    if (!GIsEditor)
        return;
    static UTexture *Omni = LIGHT_ICON(L"S_Light");
    static UTexture *Spot = LIGHT_ICON(L"S_LightSpot");
    static UTexture *OmniP = LIGHT_ICON(L"S_LightOmniP");
    static UTexture *SpotP = LIGHT_ICON(L"S_LightSpotP");
    static UTexture *OmniAll = LIGHT_ICON(L"S_LightOmni_ALL");
    static UTexture *SpotAll = LIGHT_ICON(L"S_LightSpot_ALL");
    static UTexture *OmniChr = LIGHT_ICON(L"S_LightOmni_CHR");
    static UTexture *SpotChr = LIGHT_ICON(L"S_LightSpot_CHR");
    static UTexture *OmniPrt = LIGHT_ICON(L"S_LightOmni_PRT");
    static UTexture *SpotPrt = LIGHT_ICON(L"S_LightSpot_PRT");
    static UTexture *OmniNchr = LIGHT_ICON(L"S_LightOmni_NCHR");
    static UTexture *SpotNchr = LIGHT_ICON(L"S_LightSpot_NCHR");
    static UTexture *OmniSS = LIGHT_ICON(L"S_LightOmni_SS");
    static UTexture *SpotSS = LIGHT_ICON(L"S_LightSpot_SS");

    switch (LightEffect) {
    case LE_Omni:
        Texture = Omni;
        break;
    case LE_Spotlight:
        Texture = Spot;
        break;
    case LE_PS2_ShadowSpotlight:
        Texture = Spot;
        break;
    case LE_EPP_Omni:
        switch (LightSet) {
        case LS_All:
            Texture = OmniAll;
            break;
        case LS_Characters:
            Texture = OmniChr;
            break;
        case LS_NonCharacters:
            Texture = OmniNchr;
            break;
        case LS_Particles:
            Texture = OmniPrt;
            break;
        case LS_Selective:
            Texture = OmniSS;
            break;
        default:
            Texture = OmniP;
            break;
        }
        break;
    case LE_EPP_Spotlight:
        switch (LightSet) {
        case LS_All:
            Texture = SpotAll;
            break;
        case LS_Characters:
            Texture = SpotChr;
            break;
        case LS_NonCharacters:
            Texture = SpotNchr;
            break;
        case LS_Particles:
            Texture = SpotPrt;
            break;
        case LS_Selective:
            Texture = SpotSS;
            break;
        default:
            Texture = SpotP;
            break;
        }
        break;
    }
}
