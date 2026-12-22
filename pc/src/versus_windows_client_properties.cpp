// versus_windows_client_properties.cpp -- UWindowsClient registers its script properties
#include "versus_build.h"
#include "versus_native_properties.h"

// WinDrv.WindowsClient, as far as its properties go.
class UWindowsClient : public UObject {
public:
    BYTE unk_28[0xac - 0x28];
    UBOOL UseJoystick;
    UBOOL StartupFullscreen;

    void StaticConstructor();
};

static const DWORD RF_Public = 4;
static const DWORD CPF_Config = 0x4000;
#define STRUCT_OFFSET(type, member) ((INT)&((type *)0)->member)

// UWindowsClient::StaticConstructor
void UWindowsClient::StaticConstructor()
{
    new (GetClass(), L"UseJoystick", RF_Public) UBoolProperty(EC_CppProperty,
        STRUCT_OFFSET(UWindowsClient, UseJoystick), L"Display", CPF_Config);
    new (GetClass(), L"StartupFullscreen", RF_Public) UBoolProperty(EC_CppProperty,
        STRUCT_OFFSET(UWindowsClient, StartupFullscreen), L"Display", CPF_Config);
}

// Scaffolding for the link, not part of the unit: UWindowsClient's class registration takes the
// callback's address.
typedef void (UWindowsClient::*StaticConstructorCallback)();
void Driver_WindowsClientProperties(StaticConstructorCallback *Out)
{
    *Out = &UWindowsClient::StaticConstructor;
}
