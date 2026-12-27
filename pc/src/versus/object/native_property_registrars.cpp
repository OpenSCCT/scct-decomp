// Register reflected native configuration fields and defaults for the three device classes.
#include "../build.h"
#include "native_properties.h"


#include "../d3d/d3d_render_device.h"
#include "object_flags.h"
#include "../net/net_driver.h"
static const DWORD CPF_Config = 0x4000;
#define STRUCT_OFFSET(type, member) ((INT)&((type *)0)->member)


void UNetDriver::StaticConstructor()
{
    new (GetClass(), NAME_ConnectionTimeout, RF_Public) UFloatProperty(EC_CppProperty,
        STRUCT_OFFSET(UNetDriver, ConnectionTimeout), NAME_Client, CPF_Config);
    new (GetClass(), NAME_InitialConnectTimeout, RF_Public) UFloatProperty(EC_CppProperty,
        STRUCT_OFFSET(UNetDriver, InitialConnectTimeout), NAME_Client, CPF_Config);
    new (GetClass(), NAME_KeepAliveTime, RF_Public) UFloatProperty(EC_CppProperty,
        STRUCT_OFFSET(UNetDriver, KeepAliveTime), NAME_Client, CPF_Config);
    new (GetClass(), NAME_RelevantTimeout, RF_Public) UFloatProperty(EC_CppProperty,
        STRUCT_OFFSET(UNetDriver, RelevantTimeout), NAME_Client, CPF_Config);
    new (GetClass(), NAME_SpawnPrioritySeconds, RF_Public) UFloatProperty(EC_CppProperty,
        STRUCT_OFFSET(UNetDriver, SpawnPrioritySeconds), NAME_Client, CPF_Config);
    new (GetClass(), NAME_ServerTravelPause, RF_Public) UFloatProperty(EC_CppProperty,
        STRUCT_OFFSET(UNetDriver, ServerTravelPause), NAME_Client, CPF_Config);
    new (GetClass(), NAME_MaxClientRate, RF_Public) UIntProperty(EC_CppProperty,
        STRUCT_OFFSET(UNetDriver, MaxClientRate), NAME_Client, CPF_Config);
    new (GetClass(), NAME_NetServerMaxTickRate, RF_Public) UIntProperty(EC_CppProperty,
        STRUCT_OFFSET(UNetDriver, NetServerMaxTickRate), NAME_Client, CPF_Config);
    new (GetClass(), NAME_LanServerMaxTickRate, RF_Public) UIntProperty(EC_CppProperty,
        STRUCT_OFFSET(UNetDriver, LanServerMaxTickRate), NAME_Client, CPF_Config);
    new (GetClass(), NAME_AllowDownloads, RF_Public) UBoolProperty(EC_CppProperty,
        STRUCT_OFFSET(UNetDriver, AllowDownloads), NAME_Client, CPF_Config);
    new (GetClass(), NAME_MaxDownloadSize, RF_Public) UIntProperty(EC_CppProperty,
        STRUCT_OFFSET(UNetDriver, MaxDownloadSize), NAME_Client, CPF_Config);
    new (GetClass(), NAME_CONFClientNetSpeedStepUp, RF_Public) UIntProperty(EC_CppProperty,
        STRUCT_OFFSET(UNetDriver, CONFClientNetSpeedStepUp), NAME_Client, CPF_Config);
    new (GetClass(), NAME_CONFClientInternetMinNetSpeed, RF_Public) UIntProperty(EC_CppProperty,
        STRUCT_OFFSET(UNetDriver, CONFClientInternetMinNetSpeed), NAME_Client, CPF_Config);
    new (GetClass(), NAME_CONFClientInternetMaxNetSpeed, RF_Public) UIntProperty(EC_CppProperty,
        STRUCT_OFFSET(UNetDriver, CONFClientInternetMaxNetSpeed), NAME_Client, CPF_Config);
    new (GetClass(), NAME_CONFClientLanMinNetSpeed, RF_Public) UIntProperty(EC_CppProperty,
        STRUCT_OFFSET(UNetDriver, CONFClientLanMinNetSpeed), NAME_Client, CPF_Config);
    new (GetClass(), NAME_CONFClientLanMaxNetSpeed, RF_Public) UIntProperty(EC_CppProperty,
        STRUCT_OFFSET(UNetDriver, CONFClientLanMaxNetSpeed), NAME_Client, CPF_Config);
    new (GetClass(), NAME_CONFClientLagToTakeAction, RF_Public) UFloatProperty(EC_CppProperty,
        STRUCT_OFFSET(UNetDriver, CONFClientLagToTakeAction), NAME_Client, CPF_Config);
    new (GetClass(), NAME_CONFClientMaxAllowedLag, RF_Public) UFloatProperty(EC_CppProperty,
        STRUCT_OFFSET(UNetDriver, CONFClientMaxAllowedLag), NAME_Client, CPF_Config);
    new (GetClass(), NAME_CONFListenServerNetSpeedStepUp, RF_Public) UIntProperty(EC_CppProperty,
        STRUCT_OFFSET(UNetDriver, CONFListenServerNetSpeedStepUp), NAME_Client, CPF_Config);
    new (GetClass(), NAME_CONFListenServerInternetMinNetSpeed, RF_Public) UIntProperty(EC_CppProperty,
        STRUCT_OFFSET(UNetDriver, CONFListenServerInternetMinNetSpeed), NAME_Client, CPF_Config);
    new (GetClass(), NAME_CONFListenServerInternetMaxNetSpeed, RF_Public) UIntProperty(EC_CppProperty,
        STRUCT_OFFSET(UNetDriver, CONFListenServerInternetMaxNetSpeed), NAME_Client, CPF_Config);
    new (GetClass(), NAME_CONFListenServerLanMinNetSpeed, RF_Public) UIntProperty(EC_CppProperty,
        STRUCT_OFFSET(UNetDriver, CONFListenServerLanMinNetSpeed), NAME_Client, CPF_Config);
    new (GetClass(), NAME_CONFListenServerLanMaxNetSpeed, RF_Public) UIntProperty(EC_CppProperty,
        STRUCT_OFFSET(UNetDriver, CONFListenServerLanMaxNetSpeed), NAME_Client, CPF_Config);
    new (GetClass(), NAME_CONFListenServerLagToTakeAction, RF_Public) UFloatProperty(EC_CppProperty,
        STRUCT_OFFSET(UNetDriver, CONFListenServerLagToTakeAction), NAME_Client, CPF_Config);
    new (GetClass(), NAME_CONFListenServerMaxAllowedLag, RF_Public) UFloatProperty(EC_CppProperty,
        STRUCT_OFFSET(UNetDriver, CONFListenServerMaxAllowedLag), NAME_Client, CPF_Config);
    new (GetClass(), NAME_CONFDedicatedServerNetSpeedStepUp, RF_Public) UIntProperty(EC_CppProperty,
        STRUCT_OFFSET(UNetDriver, CONFDedicatedServerNetSpeedStepUp), NAME_Client, CPF_Config);
    new (GetClass(), NAME_CONFDedicatedServerInternetMinNetSpeed, RF_Public) UIntProperty(EC_CppProperty,
        STRUCT_OFFSET(UNetDriver, CONFDedicatedServerInternetMinNetSpeed), NAME_Client, CPF_Config);
    new (GetClass(), NAME_CONFDedicatedServerInternetMaxNetSpeed, RF_Public) UIntProperty(EC_CppProperty,
        STRUCT_OFFSET(UNetDriver, CONFDedicatedServerInternetMaxNetSpeed), NAME_Client, CPF_Config);
    new (GetClass(), NAME_CONFDedicatedServerLanMinNetSpeed, RF_Public) UIntProperty(EC_CppProperty,
        STRUCT_OFFSET(UNetDriver, CONFDedicatedServerLanMinNetSpeed), NAME_Client, CPF_Config);
    new (GetClass(), NAME_CONFDedicatedServerLanMaxNetSpeed, RF_Public) UIntProperty(EC_CppProperty,
        STRUCT_OFFSET(UNetDriver, CONFDedicatedServerLanMaxNetSpeed), NAME_Client, CPF_Config);
    new (GetClass(), NAME_CONFDedicatedServerLagToTakeAction, RF_Public) UFloatProperty(EC_CppProperty,
        STRUCT_OFFSET(UNetDriver, CONFDedicatedServerLagToTakeAction), NAME_Client, CPF_Config);
    new (GetClass(), NAME_CONFDedicatedServerMaxAllowedLag, RF_Public) UFloatProperty(EC_CppProperty,
        STRUCT_OFFSET(UNetDriver, CONFDedicatedServerMaxAllowedLag), NAME_Client, CPF_Config);
    new (GetClass(), NAME_maxAcceptableUnAckBunch, RF_Public) UIntProperty(EC_CppProperty,
        STRUCT_OFFSET(UNetDriver, maxAcceptableUnAckBunch), NAME_Client, CPF_Config);

    MaxClientRate = 25000;
    VoiceCount = 0;
    VoiceHead = 0;
}

void URenderDevice::StaticConstructor()
{
    new (GetClass(), NAME_HighDetailActors, RF_Public) UBoolProperty(EC_CppProperty,
        STRUCT_OFFSET(URenderDevice, HighDetailActors), NAME_Client, CPF_Config);
    new (GetClass(), NAME_SuperHighDetailActors, RF_Public) UBoolProperty(EC_CppProperty,
        STRUCT_OFFSET(URenderDevice, SuperHighDetailActors), NAME_Client, CPF_Config);
    new (GetClass(), NAME_Description, RF_Public) UStrProperty(EC_CppProperty,
        STRUCT_OFFSET(URenderDevice, Description), NAME_Client, CPF_Config);
    new (GetClass(), NAME_DescFlags, RF_Public) UIntProperty(EC_CppProperty,
        STRUCT_OFFSET(URenderDevice, DescFlags), NAME_Client, CPF_Config);
    new (GetClass(), NAME_DetailTextures, RF_Public) UBoolProperty(EC_CppProperty,
        STRUCT_OFFSET(URenderDevice, DetailTextures), NAME_Client, CPF_Config);
    new (GetClass(), NAME_UseStencil, RF_Public) UBoolProperty(EC_CppProperty,
        STRUCT_OFFSET(URenderDevice, UseStencil), NAME_Client, CPF_Config);
    new (GetClass(), NAME_Use16bit, RF_Public) UBoolProperty(EC_CppProperty,
        STRUCT_OFFSET(URenderDevice, Use16bit), NAME_Client, CPF_Config);
    new (GetClass(), NAME_Use16bitTextures, RF_Public) UBoolProperty(EC_CppProperty,
        STRUCT_OFFSET(URenderDevice, Use16bitTextures), NAME_Client, CPF_Config);

    unk_2c = 0;
}

void UD3DRenderDevice::StaticConstructor()
{
    new (GetClass(), NAME_UseHardwareTL, RF_Public) UBoolProperty(EC_CppProperty,
        STRUCT_OFFSET(UD3DRenderDevice, UseHardwareTL), NAME_Options, CPF_Config);
    new (GetClass(), NAME_UseHardwareVS, RF_Public) UBoolProperty(EC_CppProperty,
        STRUCT_OFFSET(UD3DRenderDevice, UseHardwareVS), NAME_Options, CPF_Config);
    new (GetClass(), NAME_UsePrecaching, RF_Public) UBoolProperty(EC_CppProperty,
        STRUCT_OFFSET(UD3DRenderDevice, UsePrecaching), NAME_Options, CPF_Config);
    new (GetClass(), NAME_UseTrilinear, RF_Public) UBoolProperty(EC_CppProperty,
        STRUCT_OFFSET(UD3DRenderDevice, UseTrilinear), NAME_Options, CPF_Config);
    new (GetClass(), NAME_UseVSync, RF_Public) UBoolProperty(EC_CppProperty,
        STRUCT_OFFSET(UD3DRenderDevice, UseVSync), NAME_Options, CPF_Config);
    new (GetClass(), NAME_UseTripleBuffering, RF_Public) UBoolProperty(EC_CppProperty,
        STRUCT_OFFSET(UD3DRenderDevice, UseTripleBuffering), NAME_Options, CPF_Config);
    new (GetClass(), NAME_UseCubemaps, RF_Public) UBoolProperty(EC_CppProperty,
        STRUCT_OFFSET(UD3DRenderDevice, UseCubemaps), NAME_Options, CPF_Config);
    new (GetClass(), NAME_ReduceMouseLag, RF_Public) UBoolProperty(EC_CppProperty,
        STRUCT_OFFSET(UD3DRenderDevice, ReduceMouseLag), NAME_Options, CPF_Config);
    new (GetClass(), NAME_UseNPatches, RF_Public) UBoolProperty(EC_CppProperty,
        STRUCT_OFFSET(UD3DRenderDevice, UseNPatches), NAME_Options, CPF_Config);
    new (GetClass(), NAME_CheckForOverflow, RF_Public) UBoolProperty(EC_CppProperty,
        STRUCT_OFFSET(UD3DRenderDevice, CheckForOverflow), NAME_Options, CPF_Config);
    new (GetClass(), NAME_DecompressTextures, RF_Public) UBoolProperty(EC_CppProperty,
        STRUCT_OFFSET(UD3DRenderDevice, DecompressTextures), NAME_Options, CPF_Config);
    new (GetClass(), NAME_AdapterNumber, RF_Public) UIntProperty(EC_CppProperty,
        STRUCT_OFFSET(UD3DRenderDevice, AdapterNumber), NAME_Options, CPF_Config);
    new (GetClass(), NAME_MaxPixelShaderVersion, RF_Public) UIntProperty(EC_CppProperty,
        STRUCT_OFFSET(UD3DRenderDevice, MaxPixelShaderVersion), NAME_Options, CPF_Config);
    new (GetClass(), NAME_DesiredRefreshRate, RF_Public) UIntProperty(EC_CppProperty,
        STRUCT_OFFSET(UD3DRenderDevice, DesiredRefreshRate), NAME_Options, CPF_Config);
    new (GetClass(), NAME_LevelOfAnisotropy, RF_Public) UIntProperty(EC_CppProperty,
        STRUCT_OFFSET(UD3DRenderDevice, LevelOfAnisotropy), NAME_Options, CPF_Config);
    new (GetClass(), NAME_DetailTexMipBias, RF_Public) UFloatProperty(EC_CppProperty,
        STRUCT_OFFSET(UD3DRenderDevice, DetailTexMipBias), NAME_Options, CPF_Config);
    new (GetClass(), NAME_DefaultTexMipBias, RF_Public) UFloatProperty(EC_CppProperty,
        STRUCT_OFFSET(UD3DRenderDevice, DefaultTexMipBias), NAME_Options, CPF_Config);
    new (GetClass(), NAME_TesselationFactor, RF_Public) UFloatProperty(EC_CppProperty,
        STRUCT_OFFSET(UD3DRenderDevice, TesselationFactor), NAME_Options, CPF_Config);

    unk_58 = 1;
}
