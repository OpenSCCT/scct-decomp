// joysticks.cpp -- UWinJoystickMgr, the joysticks of this machine
#include "joysticks.h"
#include "driver_client.h"
#include "windrv_globals.h"
#include "../core/app_strings.h"
#include "../core/array_iterator.h"
#include "../core/config_cache.h"
#include "../object/property.h"

void appCommonDataFolder(TCHAR *Folder);        // 0x3d2320, the folder of the program in the data of all users; name invented

// Whether an ini file has a section.
inline UBOOL HasSection(const TCHAR *Section, const TCHAR *Filename)
{
    TCHAR Buffer[2];
    return GConfig->GetSection(Section, Buffer, 2, Filename);
}

// The small functions of the containers that this file leaves in the program.
template class TArrayIterator<FJoystick>;
template FJoystick &TArray<FJoystick>::operator()(INT);

// UWinJoystickMgr::Destroy (0x3c7240)
void UWinJoystickMgr::Destroy()
{
    UObject::Destroy();
}

// UWinJoystickMgr::ShutdownAfterError (0x3c7250)
void UWinJoystickMgr::ShutdownAfterError()
{
    UObject::ShutdownAfterError();
}

// UWinJoystickMgr::PostEditChange (0x3c7260)
void UWinJoystickMgr::PostEditChange()
{
    UObject::PostEditChange();
}

// UWinJoystickMgr::GetCurrentJoystick (0x3c7270)
INT UWinJoystickMgr::GetCurrentJoystick()
{
    return CurrentJoystick;
}

// UWinJoystickMgr::StaticConstructor (0x3c74d0)
//
// Declares the settings that are read from the configuration files.
void UWinJoystickMgr::StaticConstructor()
{
    new (GetClass(), L"UseJoystick", RF_Public)
        UBoolProperty(CPP_PROPERTY(UseJoystick), L"Joystick", CPF_Config);
    new (GetClass(), L"CurrentJoyVendorID", RF_Public)
        UIntProperty(CPP_PROPERTY(CurrentJoyVendorID), L"Joystick", CPF_Config);
    new (GetClass(), L"CurrentJoyProductID", RF_Public)
        UIntProperty(CPP_PROPERTY(CurrentJoyProductID), L"Joystick", CPF_Config);
}

// UWinJoystickMgr::SetCurrentJoystick (0x3c7650)
void UWinJoystickMgr::SetCurrentJoystick(INT Index)
{
    if (Index >= 0 && Index < Joysticks.Num()) {
        CurrentJoystick = Index;
        FJoystick &Joystick = Joysticks(Index);
        CurrentJoyVendorID = Joystick.VendorID;
        CurrentJoyProductID = Joystick.ProductID;
        SaveConfig();
    }
}

// UWinJoystickMgr::HasCurrentJoystick (0x3c7690)
UBOOL UWinJoystickMgr::HasCurrentJoystick()
{
    return Joysticks.Num() > 0 && CurrentJoystick >= 0 && CurrentJoystick < Joysticks.Num();
}

// UWinJoystickMgr::GetCurrent (0x3c76b0)
FJoystick &UWinJoystickMgr::GetCurrent()
{
    return Joysticks(CurrentJoystick);
}

// UWinJoystickMgr::GetCurrentPointer (0x3c76c0)
FJoystick *UWinJoystickMgr::GetCurrentPointer()
{
    return &Joysticks(CurrentJoystick);
}

// UWinJoystickMgr::SetBindings (0x3c76d0)
void UWinJoystickMgr::SetBindings(INT Index, const TArray<FString> &Bindings)
{
    if (Index >= 0 && Index < Joysticks.Num())
        Joysticks(Index).SetBindings(Bindings);
}

// UWinJoystickMgr::Acquire (0x3c7700)
//
// Takes all joysticks for this program.
void UWinJoystickMgr::Acquire()
{
    for (INT i = 0; i < Joysticks.Num(); i++) {
        Joysticks(i).bAcquired = 1;
        Joysticks(i).Device->Acquire();
    }
}

// UWinJoystickMgr::Unacquire (0x3c7740)
void UWinJoystickMgr::Unacquire()
{
    for (INT i = 0; i < Joysticks.Num(); i++) {
        Joysticks(i).bAcquired = 0;
        Joysticks(i).Device->Unacquire();
    }
}

// UWinJoystickMgr::GetCurrentName (0x3c7910)
UBOOL UWinJoystickMgr::GetCurrentName(FString &Name)
{
    if (CurrentJoystick >= 0 && CurrentJoystick < Joysticks.Num()) {
        Name = Joysticks(CurrentJoystick).ProductName;
        return 1;
    }
    return 0;
}

// UWinJoystickMgr::RestoreDefaults (0x3c79a0)
//
// Gives a joystick the commands of the game's own ini file.
void UWinJoystickMgr::RestoreDefaults(INT Index)
{
    if (Index >= 0 && Index < Joysticks.Num()) {
        FJoystick &Joystick = Joysticks(Index);
        FString Section = FString::Printf(JoystickSectionFormat, Joystick.SectionIndex);
        if (HasSection(*Section, GJoysticksDefaultIni))
            Joystick.ReloadBindings(*Section, GJoysticksDefaultIni);
    }
}

// UWinJoystickMgr::OpenDevice (0x3c7a50)
//
// Prepares a joystick for the window of the first viewport.
UBOOL UWinJoystickMgr::OpenDevice(FInputDevice *Device, DWORD CooperativeFlags)
{
    UWindowsViewport *Viewport = (UWindowsViewport *)((UWindowsClient *)GetOuter())->Viewports(0);
    HRESULT Result = Device->SetDataFormat(&c_dfDIJoystick2);
    if (FAILED(Result)) {
        DirectInputError(L"Could not set joystick data format", Result, 0);
        return 0;
    }
    Result = Device->SetCooperativeLevel(Viewport->Window->hWnd, CooperativeFlags);
    if (FAILED(Result)) {
        DirectInputError(L"Could not set joystick cooperative level", Result, 0);
        return 0;
    }
    return 1;
}

// UWinJoystickMgr::ReadIdentity (0x3c7ae0)
//
// Asks a joystick for the numbers of its maker and model and for its name.
UBOOL UWinJoystickMgr::ReadIdentity(FJoystick *Joystick)
{
    FInputPropertyNumber Identity;
    Identity.Header.Size = sizeof(FInputPropertyNumber);
    Identity.Header.HeaderSize = sizeof(FInputPropertyHeader);
    Identity.Header.Object = 0;
    Identity.Header.How = 0;
    HRESULT Result = Joystick->Device->GetProperty(INPUT_PROPERTY_VENDOR_AND_PRODUCT, &Identity.Header);
    if (FAILED(Result)) {
        DirectInputError(L"Could not get joystick ID", Result, 0);
        return 0;
    }
    Joystick->VendorID = LOWORD(Identity.Data);
    Joystick->ProductID = HIWORD(Identity.Data);

    FInputPropertyText Name;
    appMemzero(&Name, sizeof(Name));
    Name.Header.Size = sizeof(FInputPropertyText);
    Name.Header.HeaderSize = sizeof(FInputPropertyHeader);
    Name.Header.Object = 0;
    Name.Header.How = 0;
    Result = Joystick->Device->GetProperty(INPUT_PROPERTY_PRODUCTNAME, &Name.Header);
    if (FAILED(Result)) {
        DirectInputError(L"Could not get joystick name", Result, 0);
        return 0;
    }
    Joystick->ProductName = Name.Text;
    return 1;
}

// UWinJoystickMgr::SaveJoystick (0x3c7e80)
//
// Writes a joystick to the ini file of the user, on demand only when the file does not know it.
void UWinJoystickMgr::SaveJoystick(FJoystick *Joystick, bool bOnlyNew)
{
    if (Joystick->SectionIndex != -1) {
        FString Section = FString::Printf(JoystickSectionFormat, Joystick->SectionIndex);
        if (!bOnlyNew || !HasSection(*Section, GJoysticksIni))
            Joystick->Save(*Section, GJoysticksIni);
    }
}

// UWinJoystickMgr::SaveCurrent (0x3c7f10)
void UWinJoystickMgr::SaveCurrent()
{
    if (HasCurrentJoystick())
        SaveJoystick(&GetCurrent(), false);
}

// UWinJoystickMgr::GetNames (0x3c7f80)
//
// The names of all joysticks. Returns whether there are any.
UBOOL UWinJoystickMgr::GetNames(TArray<FString> &Names)
{
    Names.Reset();
    for (INT i = 0; i < Joysticks.Num(); i++)
        new (Names) FString(Joysticks(i).ProductName);
    return Joysticks.Num() > 0;
}

// UWinJoystickMgr::GetBindings (0x3c8090)
UBOOL UWinJoystickMgr::GetBindings(INT Index, TArray<FString> &Bindings)
{
    if (Index >= 0 && Index < Joysticks.Num()) {
        Bindings.Reset();
        Joysticks(Index).GetBindings(Bindings);
        return 1;
    }
    return 0;
}

// UWinJoystickMgr::GetDefaultBindings (0x3c80e0)
//
// The commands that the game's own ini file has for a joystick.
UBOOL UWinJoystickMgr::GetDefaultBindings(INT Index, TArray<FString> &Bindings)
{
    if (Index >= 0 && Index < Joysticks.Num()) {
        FJoystick &Joystick = Joysticks(Index);
        FString Section = FString::Printf(JoystickSectionFormat, Joystick.SectionIndex);
        if (HasSection(*Section, GJoysticksDefaultIni)) {
            Bindings.Reset();
            Joystick.ReadBindings(Bindings, *Section, GJoysticksDefaultIni);
            return 1;
        }
    }
    return 0;
}

// UWinJoystickMgr::ReadCapabilities (0x3c81b0)
UBOOL UWinJoystickMgr::ReadCapabilities(FJoystick *Joystick)
{
    Joystick->Capabilities.Size = sizeof(FInputCapabilities);
    HRESULT Result = Joystick->Device->GetCapabilities(&Joystick->Capabilities);
    if (FAILED(Result)) {
        DirectInputError(L"Could not get joystick caps", Result, 0);
        return 0;
    }
    Result = Joystick->Device->EnumObjects(SetAxisRange, Joystick->Device, INPUT_AXES);
    if (FAILED(Result)) {
        DirectInputError(L"Could not enumerate joystick axis", Result, 0);
        return 0;
    }
    return ReadIdentity(Joystick);
}

// UWinJoystickMgr::AddJoystick (0x3c83a0)
//
// Called for every joystick of the machine.
BOOL __stdcall UWinJoystickMgr::AddJoystick(const FInputDeviceInstance *Instance, void *Manager)
{
    FInputDevice *Device;
    if (SUCCEEDED(GDirectInput->CreateDevice(Instance->Instance, &Device, 0))) {
        FJoystick Joystick(Device);
        new (((UWinJoystickMgr *)Manager)->Joysticks) FJoystick(Joystick);
    }
    return 1;
}

// UWinJoystickMgr::ReleaseDevices (0x3c84d0)
void UWinJoystickMgr::ReleaseDevices()
{
    Unacquire();
    for (INT i = 0; i < Joysticks.Num(); i++) {
        Joysticks(i).Device->Release();
        Joysticks(i).Device = 0;
    }
    Joysticks.Empty();
    CurrentJoystick = -1;
}

// UWinJoystickMgr::UWinJoystickMgr (0x3c8580)
UWinJoystickMgr::UWinJoystickMgr() : CurrentJoystick(-1)
{
    TCHAR Folder[256] = L"";
    appCommonDataFolder(Folder);
    appSprintf(GJoysticksIni, L"%s\\%s", Folder, L"Joysticks");
}
