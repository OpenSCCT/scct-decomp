// versus_package_classes.cpp -- the driver and support packages construct their UClass objects
#include "versus_registered_classes.h"

DECLARE_BASE_CLASS(AActor, UObject);
DECLARE_BASE_CLASS(AESoftBodyActor, AActor);
DECLARE_BASE_CLASS(AInfo, AActor);
DECLARE_BASE_CLASS(AInternetInfo, AInfo);
DECLARE_BASE_CLASS(UClient, UObject);
DECLARE_BASE_CLASS(UPlayer, UObject);
DECLARE_BASE_CLASS(UPrimitive, UObject);

class FString;
template<class T> class TArray;
#include "versus_matchmaking_subsystem.h"
DECLARE_BASE_CLASS(UViewport, UPlayer);
DECLARE_BASE_CLASS(UAudioSubsystem, USubsystem);
DECLARE_BASE_CLASS(UESoftBody, UPrimitive);
DECLARE_BASE_CLASS(UNetConnection, UPlayer);
DECLARE_BASE_CLASS(UNetDriver, USubsystem);
DECLARE_BASE_CLASS(URenderDevice, USubsystem);
DECLARE_BASE_CLASS(USaveGameDevice, USubsystem);

class UD3DRenderDevice : public URenderDevice
{
public:
    static UClass PrivateStaticClass;
    static void InternalConstructor(void *Storage);
    void StaticConstructor();
};

DECLARE_REGISTERED_CLASS(AInternetLink, AInternetInfo);
DECLARE_REGISTERED_CLASS(ATcpLink, AInternetLink);
DECLARE_REGISTERED_CLASS(UTcpipConnection, UNetConnection);

class UTcpNetDriver : public UNetDriver
{
public:
    static UClass PrivateStaticClass;
    static void InternalConstructor(void *Storage);
    void StaticConstructor();
};

DECLARE_REGISTERED_CLASS(AUdpLink, AInternetLink);
DECLARE_REGISTERED_CLASS(AESBPatchActor, AESoftBodyActor);
DECLARE_REGISTERED_CLASS(AESBRopeActor, AESoftBodyActor);
DECLARE_REGISTERED_CLASS(AESBStripDoorActor, AESBPatchActor);
DECLARE_REGISTERED_CLASS(UESBPatch, UESoftBody);
DECLARE_REGISTERED_CLASS(UESBRope, UESoftBody);
DECLARE_REGISTERED_CLASS(UESBStripDoor, UESBPatch);

class UUNIAudioSubsystem : public UAudioSubsystem
{
public:
    static UClass PrivateStaticClass;
    static void InternalConstructor(void *Storage);
    void StaticConstructor();
};

class UWindowsClient : public UClient
{
public:
    static UClass PrivateStaticClass;
    static void InternalConstructor(void *Storage);
    void StaticConstructor();
};

DECLARE_REGISTERED_CLASS(UWindowsViewport, UViewport);
DECLARE_REGISTERED_CLASS(UPCSaveGameDevice, USaveGameDevice);
DECLARE_REGISTERED_CLASS(UGameServiceSubsystem, UMatchmakingSubsystem);
DECLARE_REGISTERED_CLASS(UWindowManager, UObject);
DECLARE_REGISTERED_CLASS(AESBChainActor, AESBRopeActor);
DECLARE_REGISTERED_CLASS(UESBChain, UESBRope);

void RegisterD3DDrvClasses()
{
    REGISTER_CLASS(UD3DRenderDevice, 0x30fc0, 0x4, URenderDevice, UObject,
                   NAME_D3DRenderDevice, NAME_D3DDrv);
}

void RegisterIpDrvClasses()
{
    REGISTER_CLASS(AInternetLink, 0x314, 0x8, AInternetInfo, UObject,
                   NAME_InternetLink, NAME_IpDrv);
    REGISTER_CLASS(ATcpLink, 0x330, 0x8, AInternetLink, UObject,
                   NAME_TcpLink, NAME_IpDrv);
    REGISTER_CLASS(UTcpipConnection, 0x4a04, 0xc, UNetConnection, UObject,
                   NAME_TcpipConnection, NAME_IpDrv);
    REGISTER_CLASS(UTcpNetDriver, 0x52c, 0xc, UNetDriver, UObject,
                   NAME_TcpNetDriver, NAME_IpDrv);
    REGISTER_CLASS(AUdpLink, 0x32c, 0x8, AInternetLink, UObject,
                   NAME_UdpLink, NAME_IpDrv);
}

void RegisterSoftBodyClasses()
{
    REGISTER_CLASS(AESBChainActor, 0x3bc, 0x0, AESBRopeActor, UObject,
                   NAME_ESBChainActor, NAME_SoftBody);
    REGISTER_CLASS(AESBPatchActor, 0x3c0, 0x0, AESoftBodyActor, UObject,
                   NAME_ESBPatchActor, NAME_SoftBody);
    REGISTER_CLASS(AESBRopeActor, 0x3b8, 0x0, AESoftBodyActor, UObject,
                   NAME_ESBRopeActor, NAME_SoftBody);
    REGISTER_CLASS(AESBStripDoorActor, 0x3c0, 0x0, AESBPatchActor, UObject,
                   NAME_ESBStripDoorActor, NAME_SoftBody);
    REGISTER_CLASS(UESBChain, 0x19c, 0x0, UESBRope, UObject,
                   NAME_ESBChain, NAME_SoftBody);
    REGISTER_CLASS(UESBPatch, 0x1a4, 0x0, UESoftBody, UObject,
                   NAME_ESBPatch, NAME_SoftBody);
    REGISTER_CLASS(UESBRope, 0x19c, 0x0, UESoftBody, UObject,
                   NAME_ESBRope, NAME_SoftBody);
    REGISTER_CLASS(UESBStripDoor, 0x1a4, 0x0, UESBPatch, UObject,
                   NAME_ESBStripDoor, NAME_SoftBody);
}

void RegisterUNIAudioClasses()
{
    REGISTER_CLASS(UUNIAudioSubsystem, 0x1e0, 0x4, UAudioSubsystem, UObject,
                   NAME_UNIAudioSubsystem, NAME_UNIAudio);
}

void RegisterWinDrvClasses()
{
    REGISTER_CLASS(UWindowsClient, 0xec, 0xc, UClient, UObject,
                   NAME_WindowsClient, NAME_WinDrv);
    REGISTER_CLASS(UWindowsViewport, 0x1fc, 0x8, UViewport, UWindowsClient,
                   NAME_WindowsViewport, NAME_WinDrv);
    REGISTER_CLASS(UPCSaveGameDevice, 0x144, 0x0, USaveGameDevice, UObject,
                   NAME_PCSaveGameDevice, NAME_WinDrv);
}

void RegisterGameServiceClasses()
{
    REGISTER_CLASS(UGameServiceSubsystem, 0xa0, 0xc, UMatchmakingSubsystem, UObject,
                   NAME_GameServiceSubsystem, NAME_GameService);
}

void RegisterWindowClasses()
{
    REGISTER_CLASS(UWindowManager, 0x28, 0x8, UObject, UObject,
                   NAME_WindowManager, NAME_Window);
}
