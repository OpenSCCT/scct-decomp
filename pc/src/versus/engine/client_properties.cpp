// client_properties.cpp -- UEnum::UEnum, UClient::StaticConstructor, UByteProperty::UByteProperty

#include "../object/native_properties.h"

UEnum::UEnum(UField *InSuper) : UField(InSuper) {}

UByteProperty::UByteProperty(ECppProperty, INT InOffset, FName InCategory, DWORD InFlags, UEnum *InEnum)
    : UProperty(EC_CppProperty, InOffset, InCategory, InFlags), Enum(InEnum) {}

static const DWORD CPF_Config = 0x4000;
#define STRUCT_OFFSET(type, member) ((INT)&((type *)0)->member)

template<class T> inline void *operator new(unsigned int, TArray<T> &Array)
{
    INT Index = Array.FArray::Add(1, sizeof(T));
    return &Array(Index);
}

#include "client_types.h"
#include "../object/object_flags.h"

void UClient::StaticConstructor()
{
    TextureDetailEnum = new (GetClass(), NAME_ETextureDetail) UEnum(0);
    new (TextureDetailEnum->Names) FName(NAME_UltraHigh);
    new (TextureDetailEnum->Names) FName(NAME_VeryHigh);
    new (TextureDetailEnum->Names) FName(NAME_High);
    new (TextureDetailEnum->Names) FName(NAME_Higher);
    new (TextureDetailEnum->Names) FName(NAME_Normal);
    new (TextureDetailEnum->Names) FName(NAME_Lower);
    new (TextureDetailEnum->Names) FName(NAME_Low);
    new (TextureDetailEnum->Names) FName(NAME_VeryLow);
    new (TextureDetailEnum->Names) FName(NAME_UltraLow);

    new (GetClass(), NAME_WindowedViewportX, RF_Public) UIntProperty(EC_CppProperty,
        STRUCT_OFFSET(UClient, WindowedViewportX), NAME_Client, CPF_Config);
    new (GetClass(), NAME_WindowedViewportY, RF_Public) UIntProperty(EC_CppProperty,
        STRUCT_OFFSET(UClient, WindowedViewportY), NAME_Client, CPF_Config);
    new (GetClass(), NAME_FullscreenViewportX, RF_Public) UIntProperty(EC_CppProperty,
        STRUCT_OFFSET(UClient, FullscreenViewportX), NAME_Client, CPF_Config);
    new (GetClass(), NAME_FullscreenViewportY, RF_Public) UIntProperty(EC_CppProperty,
        STRUCT_OFFSET(UClient, FullscreenViewportY), NAME_Client, CPF_Config);
    new (GetClass(), NAME_Brightness, RF_Public) UFloatProperty(EC_CppProperty,
        STRUCT_OFFSET(UClient, Brightness), NAME_Display, CPF_Config);
    new (GetClass(), NAME_Contrast, RF_Public) UFloatProperty(EC_CppProperty,
        STRUCT_OFFSET(UClient, Contrast), NAME_Display, CPF_Config);
    new (GetClass(), NAME_Gamma, RF_Public) UFloatProperty(EC_CppProperty,
        STRUCT_OFFSET(UClient, Gamma), NAME_Display, CPF_Config);
    new (GetClass(), NAME_CaptureMouse, RF_Public) UBoolProperty(EC_CppProperty,
        STRUCT_OFFSET(UClient, CaptureMouse), NAME_Display, CPF_Config);
    new (GetClass(), NAME_TextureDetailWorld, RF_Public) UByteProperty(EC_CppProperty,
        STRUCT_OFFSET(UClient, TextureDetailWorld), NAME_Display, CPF_Config, TextureDetailEnum);
    new (GetClass(), NAME_TextureDetailPlayerSkin, RF_Public) UByteProperty(EC_CppProperty,
        STRUCT_OFFSET(UClient, TextureDetailPlayerSkin), NAME_Display, CPF_Config, TextureDetailEnum);
    new (GetClass(), NAME_TextureDetailWeaponSkin, RF_Public) UByteProperty(EC_CppProperty,
        STRUCT_OFFSET(UClient, TextureDetailWeaponSkin), NAME_Display, CPF_Config, TextureDetailEnum);
    new (GetClass(), NAME_TextureDetailTerrain, RF_Public) UByteProperty(EC_CppProperty,
        STRUCT_OFFSET(UClient, TextureDetailTerrain), NAME_Display, CPF_Config, TextureDetailEnum);
    new (GetClass(), NAME_TextureDetailInterface, RF_Public) UByteProperty(EC_CppProperty,
        STRUCT_OFFSET(UClient, TextureDetailInterface), NAME_Display, CPF_Config, TextureDetailEnum);
    new (GetClass(), NAME_TextureDetailRenderMap, RF_Public) UByteProperty(EC_CppProperty,
        STRUCT_OFFSET(UClient, TextureDetailRenderMap), NAME_Display, CPF_Config, TextureDetailEnum);
    new (GetClass(), NAME_TextureDetailLightmap, RF_Public) UByteProperty(EC_CppProperty,
        STRUCT_OFFSET(UClient, TextureDetailLightmap), NAME_Display, CPF_Config, TextureDetailEnum);
    new (GetClass(), NAME_ScreenFlashes, RF_Public) UBoolProperty(EC_CppProperty,
        STRUCT_OFFSET(UClient, ScreenFlashes), NAME_Display, CPF_Config);
    new (GetClass(), NAME_NoLighting, RF_Public) UBoolProperty(EC_CppProperty,
        STRUCT_OFFSET(UClient, NoLighting), NAME_Display, CPF_Config);
    new (GetClass(), NAME_MinDesiredFrameRate, RF_Public) UFloatProperty(EC_CppProperty,
        STRUCT_OFFSET(UClient, MinDesiredFrameRate), NAME_Display, CPF_Config);
    new (GetClass(), NAME_Decals, RF_Public) UBoolProperty(EC_CppProperty,
        STRUCT_OFFSET(UClient, Decals), NAME_Display, CPF_Config);
    new (GetClass(), NAME_NoFractalAnim, RF_Public) UBoolProperty(EC_CppProperty,
        STRUCT_OFFSET(UClient, NoFractalAnim), NAME_Display, CPF_Config);
    new (GetClass(), NAME_Coronas, RF_Public) UBoolProperty(EC_CppProperty,
        STRUCT_OFFSET(UClient, Coronas), NAME_Display, CPF_Config);
    new (GetClass(), NAME_DecoLayers, RF_Public) UBoolProperty(EC_CppProperty,
        STRUCT_OFFSET(UClient, DecoLayers), NAME_Display, CPF_Config);
    new (GetClass(), NAME_Projectors, RF_Public) UBoolProperty(EC_CppProperty,
        STRUCT_OFFSET(UClient, Projectors), NAME_Display, CPF_Config);
    new (GetClass(), NAME_ReportDynamicUploads, RF_Public) UBoolProperty(EC_CppProperty,
        STRUCT_OFFSET(UClient, ReportDynamicUploads), NAME_Display, CPF_Config);
}
