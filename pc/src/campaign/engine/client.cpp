// client.cpp -- UClient, the settings of the display and the windows of the players
#include "client.h"
#include "../core/config_cache.h"
#include "../object/property.h"

// UClient::StaticConstructor
//
// Declares the settings that are read from the configuration files.
void UClient::StaticConstructor()
{
    UEnum *Details = new (GetClass(), L"Details") UEnum(0);
    new (Details->Names) FName(L"High");
    new (Details->Names) FName(L"Medium");
    new (Details->Names) FName(L"Low");
    new (Details->Names) FName(L"Ultra Low");

    new (GetClass(), L"WindowedViewportX", RF_Public)
        UIntProperty(CPP_PROPERTY(WindowedViewportX), L"Client", CPF_Config);
    new (GetClass(), L"WindowedViewportY", RF_Public)
        UIntProperty(CPP_PROPERTY(WindowedViewportY), L"Client", CPF_Config);
    new (GetClass(), L"FullscreenViewportX", RF_Public)
        UIntProperty(CPP_PROPERTY(FullscreenViewportX), L"Client", CPF_Config);
    new (GetClass(), L"FullscreenViewportY", RF_Public)
        UIntProperty(CPP_PROPERTY(FullscreenViewportY), L"Client", CPF_Config);
    new (GetClass(), L"MipFactor", RF_Public)
        UFloatProperty(CPP_PROPERTY(MipFactor), L"Client", CPF_Config);
    new (GetClass(), L"Brightness", RF_Public)
        UFloatProperty(CPP_PROPERTY(Brightness), L"Display", CPF_Config);
    new (GetClass(), L"Contrast", RF_Public)
        UFloatProperty(CPP_PROPERTY(Contrast), L"Display", CPF_Config);
    new (GetClass(), L"Gamma", RF_Public)
        UFloatProperty(CPP_PROPERTY(Gamma), L"Display", CPF_Config);
    new (GetClass(), L"CaptureMouse", RF_Public)
        UBoolProperty(CPP_PROPERTY(CaptureMouse), L"Display", CPF_Config);
    new (GetClass(), L"TextureDetail", RF_Public)
        UByteProperty(CPP_PROPERTY(TextureDetail), L"Display", CPF_Config, Details);
    new (GetClass(), L"SkinDetail", RF_Public)
        UByteProperty(CPP_PROPERTY(SkinDetail), L"Display", CPF_Config, Details);
    new (GetClass(), L"ScreenFlashes", RF_Public)
        UBoolProperty(CPP_PROPERTY(ScreenFlashes), L"Display", CPF_Config);
    new (GetClass(), L"NoLighting", RF_Public)
        UBoolProperty(CPP_PROPERTY(NoLighting), L"Display", CPF_Config);
    new (GetClass(), L"MinDesiredFrameRate", RF_Public)
        UFloatProperty(CPP_PROPERTY(MinDesiredFrameRate), L"Display", CPF_Config);
    new (GetClass(), L"Decals", RF_Public)
        UBoolProperty(CPP_PROPERTY(Decals), L"Display", CPF_Config);
    new (GetClass(), L"NoDynamicLights", RF_Public)
        UBoolProperty(CPP_PROPERTY(NoDynamicLights), L"Display", CPF_Config);
    new (GetClass(), L"NoFractalAnim", RF_Public)
        UBoolProperty(CPP_PROPERTY(NoFractalAnim), L"Display", CPF_Config);

    INT Value;
    UBOOL bFound = GConfig->GetInt(L"WinDrv.WindowsClient", L"Specular", Value,
                                   L"SplinterCell3DefaultUser");
    new (GetClass(), L"Specular", RF_Public)
        UIntProperty(CPP_PROPERTY(Specular), L"Client", CPF_Config);
    new (GetClass(), L"Trilinear", RF_Public)
        UIntProperty(CPP_PROPERTY(Trilinear), L"Client", CPF_Config);
    new (GetClass(), L"AntiAliasing", RF_Public)
        UIntProperty(CPP_PROPERTY(AntiAliasing), L"Client", CPF_Config);
    new (GetClass(), L"Anisotropy", RF_Public)
        UIntProperty(CPP_PROPERTY(Anisotropy), L"Client", CPF_Config);
    new (GetClass(), L"ShaderModel", RF_Public)
        UIntProperty(CPP_PROPERTY(ShaderModel), L"Client", CPF_Config);
    new (GetClass(), L"ShadowQuality", RF_Public)
        UIntProperty(CPP_PROPERTY(ShadowQuality), L"Client", CPF_Config);
    new (GetClass(), L"HDR", RF_Public)
        UIntProperty(CPP_PROPERTY(HDR), L"Client", CPF_Config);
    new (GetClass(), L"HQSoftShadows", RF_Public)
        UIntProperty(CPP_PROPERTY(HQSoftShadows), L"Client", CPF_Config);
    new (GetClass(), L"ParallaxMapping", RF_Public)
        UIntProperty(CPP_PROPERTY(ParallaxMapping), L"Client", CPF_Config);
    new (GetClass(), L"ToneMapping", RF_Public)
        UIntProperty(CPP_PROPERTY(ToneMapping), L"Client", CPF_Config);
    new (GetClass(), L"HiResTextures", RF_Public)
        UIntProperty(CPP_PROPERTY(HiResTextures), L"Client", CPF_Config);
    if (!bFound)
        Specular = 1;
}
