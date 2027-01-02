// property_captions.cpp -- the captions and colours of material properties in a property window
//
// The properties of the SCX materials and of texture transforms show a caption of their own in the colour of their
// group. The names of the structures, tables and colours are invented.
#include "tree_item.h"
#include "window_resources.h"

#define RGB(Red, Green, Blue) ((DWORD)((Red) | ((Green) << 8) | ((Blue) << 16)))

#define CAPTION_SpecularSource  RGB(0x16, 0x57, 0x75)
#define CAPTION_Gloss           RGB(0x43, 0x21, 0x9c)
#define CAPTION_SpecularMask    RGB(0x96, 0x00, 0xd5)
#define CAPTION_Fresnel         RGB(0x02, 0x02, 0xc4)
#define CAPTION_SpecularColor   RGB(0x4e, 0x12, 0x5c)
#define CAPTION_DiffuseColor    RGB(0x9f, 0x0b, 0x00)
#define CAPTION_CubeMapColor    RGB(0x2f, 0x80, 0x00)
#define CAPTION_Wrap            RGB(0xe5, 0x5a, 0x5a)
#define CAPTION_Switch          RGB(0x54, 0x54, 0x54)
#define CAPTION_Alpha           RGB(0xc0, 0x01, 0x6b)
#define CAPTION_Mode            RGB(0x00, 0x56, 0x95)

// What one property is called, and the colour of that text
struct FPropertyCaption {
    const TCHAR *Name;
    const TCHAR *Caption;
    DWORD        Color;

    FPropertyCaption(const TCHAR *InName, const TCHAR *InCaption, DWORD InColor)
        : Name(InName), Caption(InCaption), Color(InColor)
    {
    }
};

// The captions for the properties of one category
struct FCategoryCaptions {
    const TCHAR      *Category;
    FPropertyCaption *Captions;
    UINT              Count;

    FCategoryCaptions(const TCHAR *InCategory, FPropertyCaption *InCaptions, UINT InCount)
        : Category(InCategory), Captions(InCaptions), Count(InCount)
    {
    }
};

// FPropertyItem::GetCaptionText: the caption of a property, or its name when the tables have none. Sets the colour of
// the text as well.
void FPropertyItem::GetCaptionText(TCHAR *Text, const TCHAR *InName, HDC DC)
{
    static FPropertyCaption BasicCaptions[] = {
        FPropertyCaption(L"Base", L"Diffuse", 0),
        FPropertyCaption(L"SpecularMask", L"Specular", 0),
        FPropertyCaption(L"Environment", L"CubeMap", 0),
        FPropertyCaption(L"SpecularSource", L"Spec Source", CAPTION_SpecularSource),
        FPropertyCaption(L"SpecularExponentMapFactor", L"Gloss Strength", CAPTION_Gloss),
        FPropertyCaption(L"SpecularExponentLevel", L"Gloss Level", CAPTION_Gloss),
        FPropertyCaption(L"SpecularMaskMapFactor", L"Spec Strength", CAPTION_SpecularMask),
        FPropertyCaption(L"SpecularMaskLevel", L"Spec Level", CAPTION_SpecularMask),
        FPropertyCaption(L"HDRMaskMapFactor", L"HDR Strength", 0),
        FPropertyCaption(L"HDRMaskLevel", L"HDR Level", 0),
        FPropertyCaption(L"SpecularFresnelTerm", L"Spec Fresnel", CAPTION_Fresnel),
        FPropertyCaption(L"SpecularBrightness", L"Spec Brightness", CAPTION_SpecularColor),
        FPropertyCaption(L"SpecularHue", L"Spec Hue", CAPTION_SpecularColor),
        FPropertyCaption(L"SpecularSaturation", L"Spec Saturation", CAPTION_SpecularColor),
        FPropertyCaption(L"SpecularBoost", L"Spec Boost", 0),
        FPropertyCaption(L"DiffuseBrightness", L"Diff Brightness", CAPTION_DiffuseColor),
        FPropertyCaption(L"DiffuseHue", L"Diff Hue", CAPTION_DiffuseColor),
        FPropertyCaption(L"DiffuseSaturation", L"Diff Saturation", CAPTION_DiffuseColor),
        FPropertyCaption(L"EnvironmentBrightness", L"CubeMap Brightness", CAPTION_CubeMapColor),
        FPropertyCaption(L"EnvironmentHue", L"CubeMap Hue", CAPTION_CubeMapColor),
        FPropertyCaption(L"EnvironmentSaturation", L"CubeMap Saturation", CAPTION_CubeMapColor),
        FPropertyCaption(L"WrapBrightness", L"Wrap Brightness", CAPTION_Wrap),
        FPropertyCaption(L"WrapHue", L"Wrap Hue", CAPTION_Wrap),
        FPropertyCaption(L"WrapSaturation", L"Wrap Saturation", CAPTION_Wrap),
        FPropertyCaption(L"WrapLevel", L"Wrap Level", CAPTION_Wrap),
        FPropertyCaption(L"LightingTranslucency", L"Lighting Translucency", CAPTION_Switch),
    };
    static FPropertyCaption GlassCaptions[] = {
        FPropertyCaption(L"Base", L"Diffuse", 0),
        FPropertyCaption(L"Environment", L"CubeMap", 0),
        FPropertyCaption(L"Alpha", L"Alpha", CAPTION_Alpha),
        FPropertyCaption(L"bEnableZWrite", L"bEnableZWrite", CAPTION_Alpha),
        FPropertyCaption(L"LightingTranslucency", L"Lighting Translucency", CAPTION_Switch),
        FPropertyCaption(L"SpecularExponentMapFactor", L"Gloss Strength", CAPTION_Gloss),
        FPropertyCaption(L"SpecularExponentLevel", L"Gloss Level", CAPTION_Gloss),
        FPropertyCaption(L"SpecularMaskMapFactor", L"Spec Strength", CAPTION_SpecularMask),
        FPropertyCaption(L"SpecularMaskLevel", L"Spec Level", CAPTION_SpecularMask),
        FPropertyCaption(L"SpecularFresnelTerm", L"Spec Fresnel", CAPTION_Fresnel),
        FPropertyCaption(L"SpecularBoost", L"Spec Boost", 0),
        FPropertyCaption(L"DiffuseBrightness", L"Diff Brightness", CAPTION_DiffuseColor),
        FPropertyCaption(L"DiffuseHue", L"Diff Hue", CAPTION_DiffuseColor),
        FPropertyCaption(L"DiffuseSaturation", L"Diff Saturation", CAPTION_DiffuseColor),
        FPropertyCaption(L"EnvironmentBrightness", L"CubeMap Brightness", CAPTION_CubeMapColor),
        FPropertyCaption(L"EnvironmentHue", L"CubeMap Hue", CAPTION_CubeMapColor),
        FPropertyCaption(L"EnvironmentSaturation", L"CubeMap Saturation", CAPTION_CubeMapColor),
    };
    static FPropertyCaption UnlitCaptions[] = {
        FPropertyCaption(L"Base", L"Diffuse", 0),
        FPropertyCaption(L"Alpha", L"Alpha", CAPTION_Alpha),
        FPropertyCaption(L"BlendingMode", L"Blending Mode", CAPTION_Mode),
        FPropertyCaption(L"LightingMode", L"Lighting Mode", CAPTION_Mode),
        FPropertyCaption(L"Brightness", L"Diff Brightness", CAPTION_DiffuseColor),
        FPropertyCaption(L"Hue", L"Diff Hue", CAPTION_DiffuseColor),
        FPropertyCaption(L"Saturation", L"Diff Saturation", CAPTION_DiffuseColor),
    };
    static FPropertyCaption GlowCaptions[] = {
        FPropertyCaption(L"Base", L"Glow", 0),
        FPropertyCaption(L"Volume", L"Volume", 0),
        FPropertyCaption(L"bRenderBase", L"bRenderBackground", CAPTION_Switch),
        FPropertyCaption(L"bDistanceAmplify", L"bDistanceAmplify", CAPTION_Switch),
        FPropertyCaption(L"Brightness", L"Glow Brightness", CAPTION_CubeMapColor),
        FPropertyCaption(L"Hue", L"Glow Hue", CAPTION_CubeMapColor),
        FPropertyCaption(L"Saturation", L"Glow Saturation", CAPTION_CubeMapColor),
    };
    static FPropertyCaption WaterCaptions[] = {
        FPropertyCaption(L"Environment", L"CubeMap", 0),
        FPropertyCaption(L"WaterBrightness", L"Water Brightness", CAPTION_DiffuseColor),
        FPropertyCaption(L"WaterHue", L"Water Hue", CAPTION_DiffuseColor),
        FPropertyCaption(L"WaterSaturation", L"Water Saturation", CAPTION_DiffuseColor),
        FPropertyCaption(L"RefrBrightness", L"Refraction Brightness", CAPTION_SpecularColor),
        FPropertyCaption(L"RefrHue", L"Refraction Hue", CAPTION_SpecularColor),
        FPropertyCaption(L"RefrSaturation", L"Refraction Saturation", CAPTION_SpecularColor),
        FPropertyCaption(L"EnvBrightness", L"CubeMap Brightness", CAPTION_CubeMapColor),
        FPropertyCaption(L"EnvHue", L"CubeMap Hue", CAPTION_CubeMapColor),
        FPropertyCaption(L"EnvSaturation", L"CubeMap Saturation", CAPTION_CubeMapColor),
        FPropertyCaption(L"Fresnel", L"Fresnel", CAPTION_Fresnel),
        FPropertyCaption(L"RefrDepth", L"Refraction Depth", CAPTION_SpecularMask),
        FPropertyCaption(L"RefrAttenuation", L"Refraction Attenuation", CAPTION_SpecularMask),
        FPropertyCaption(L"RefrTexSize", L"Refraction Tex Size", CAPTION_SpecularMask),
    };
    static FPropertyCaption TransformCaptions[] = {
        FPropertyCaption(L"BaseTransform", L"Diffuse", 0),
        FPropertyCaption(L"NormalTransform", L"Normal", 0),
        FPropertyCaption(L"SpecularTransform", L"Specular", 0),
        FPropertyCaption(L"GlowTransform", L"Glow", 0),
        FPropertyCaption(L"VolumeTransform", L"Volume", 0),
    };
    static FPropertyCaption BasicStateCaptions[] = {
        FPropertyCaption(L"SpecularExponentMapFactor", L"Gloss Strength", CAPTION_Gloss),
        FPropertyCaption(L"SpecularExponentLevel", L"Gloss Level", CAPTION_Gloss),
        FPropertyCaption(L"SpecularMaskMapFactor", L"Spec Strength", CAPTION_SpecularMask),
        FPropertyCaption(L"SpecularMaskLevel", L"Spec Level", CAPTION_SpecularMask),
        FPropertyCaption(L"SpecularFresnelTerm", L"Spec Fresnel", CAPTION_Fresnel),
        FPropertyCaption(L"SpecularBrightness", L"Spec Brightness", CAPTION_SpecularColor),
        FPropertyCaption(L"SpecularHue", L"Spec Hue", CAPTION_SpecularColor),
        FPropertyCaption(L"SpecularSaturation", L"Spec Saturation", CAPTION_SpecularColor),
        FPropertyCaption(L"DiffuseBrightness", L"Diff Brightness", CAPTION_DiffuseColor),
        FPropertyCaption(L"DiffuseHue", L"Diff Hue", CAPTION_DiffuseColor),
        FPropertyCaption(L"DiffuseSaturation", L"Diff Saturation", CAPTION_DiffuseColor),
        FPropertyCaption(L"EnvironmentBrightness", L"CubeMap Brightness", CAPTION_CubeMapColor),
        FPropertyCaption(L"EnvironmentHue", L"CubeMap Hue", CAPTION_CubeMapColor),
        FPropertyCaption(L"EnvironmentSaturation", L"CubeMap Saturation", CAPTION_CubeMapColor),
        FPropertyCaption(L"LightingTranslucency", L"Lighting Translucency", CAPTION_Switch),
    };
    static FPropertyCaption GlassStateCaptions[] = {
        FPropertyCaption(L"Alpha", L"Alpha", CAPTION_Alpha),
        FPropertyCaption(L"LightingTranslucency", L"Lighting Translucency", CAPTION_Switch),
        FPropertyCaption(L"SpecularExponentMapFactor", L"Gloss Strength", CAPTION_Gloss),
        FPropertyCaption(L"SpecularExponentLevel", L"Gloss Level", CAPTION_Gloss),
        FPropertyCaption(L"SpecularMaskMapFactor", L"Spec Strength", CAPTION_SpecularMask),
        FPropertyCaption(L"SpecularMaskLevel", L"Spec Level", CAPTION_SpecularMask),
        FPropertyCaption(L"SpecularFresnelTerm", L"Spec Fresnel", CAPTION_Fresnel),
        FPropertyCaption(L"DiffuseBrightness", L"Diff Brightness", CAPTION_DiffuseColor),
        FPropertyCaption(L"DiffuseHue", L"Diff Hue", CAPTION_DiffuseColor),
        FPropertyCaption(L"DiffuseSaturation", L"Diff Saturation", CAPTION_DiffuseColor),
        FPropertyCaption(L"EnvironmentBrightness", L"CubeMap Brightness", CAPTION_CubeMapColor),
        FPropertyCaption(L"EnvironmentHue", L"CubeMap Hue", CAPTION_CubeMapColor),
        FPropertyCaption(L"EnvironmentSaturation", L"CubeMap Saturation", CAPTION_CubeMapColor),
    };
    static FCategoryCaptions Categories[] = {
        FCategoryCaptions(L"SCX_basic_material", BasicCaptions, ARRAY_COUNT(BasicCaptions)),
        FCategoryCaptions(L"SCX_glass_material", GlassCaptions, ARRAY_COUNT(GlassCaptions)),
        FCategoryCaptions(L"SCX_unlit_material", UnlitCaptions, ARRAY_COUNT(UnlitCaptions)),
        FCategoryCaptions(L"SCX_glow_material", GlowCaptions, ARRAY_COUNT(GlowCaptions)),
        FCategoryCaptions(L"SCX_water_material", WaterCaptions, ARRAY_COUNT(WaterCaptions)),
        FCategoryCaptions(L"TextureTransform", TransformCaptions, ARRAY_COUNT(TransformCaptions)),
        FCategoryCaptions(L"SCX_basic_material_state", BasicStateCaptions, ARRAY_COUNT(BasicStateCaptions)),
        FCategoryCaptions(L"SCX_glass_material_state", GlassStateCaptions, ARRAY_COUNT(GlassStateCaptions)),
    };

    const TCHAR *Category = *Property->Category;
    for (UINT i = 0; i < ARRAY_COUNT(Categories); i++) {
        if (appStrcmp(Categories[i].Category, Category) == 0) {
            FPropertyCaption *Captions = Categories[i].Captions;
            UINT Count = Categories[i].Count;
            for (UINT j = 0; j < Count; j++) {
                if (appStrcmp(Captions[j].Name, InName) == 0) {
                    SetTextColor(DC, GetSelected() ? GetTextColor(1) : Captions[j].Color);
                    appStrcpy(Text, Captions[j].Caption);
                    return;
                }
            }
        }
    }
    SetTextColor(DC, GetTextColor(GetSelected()));
    appStrcpy(Text, InName);
}
