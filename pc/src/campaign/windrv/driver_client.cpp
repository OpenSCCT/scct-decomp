// driver_client.cpp -- UWindowsClient, the owner of the viewports on Windows
#include "driver_client.h"
#include "../core/app_strings.h"
#include "../core/output_device.h"
#include "../object/checked_cast.h"
#include "../object/property.h"
#include "../sound/audio_subsystem.h"
#include "../window/window_resources.h"

// UWindowsClient::Destroy (0x3c0840)
void UWindowsClient::Destroy()
{
    SetCapture(0);
    ClipCursor(0);
    UClient::Destroy();
}

// UWindowsClient::Exec (0x3c0860)
UBOOL UWindowsClient::Exec(const TCHAR *Cmd, FOutputDevice &Ar)
{
    if (UClient::Exec(Cmd, Ar))
        return 1;
    return 0;
}

// UWindowsClient::PostEditChange (0x3c0880)
void UWindowsClient::PostEditChange()
{
    UClient::PostEditChange();
}

// UWindowsClient::GetCurrentViewport (0x3c0890)
UViewport *UWindowsClient::GetCurrentViewport()
{
    return CurrentViewport;
}

// UWindowsClient::GetJoystickNames (0x3c08a0)
UBOOL UWindowsClient::GetJoystickNames(TArray<FString> &Names)
{
    return JoystickMgr->GetNames(Names);
}

// UWindowsClient::GetCurrentJoystick (0x3c08b0)
INT UWindowsClient::GetCurrentJoystick()
{
    return JoystickMgr->GetCurrentJoystick();
}

// UWindowsClient::GetCurrentJoystickName (0x3c08c0)
UBOOL UWindowsClient::GetCurrentJoystickName(FString &Name)
{
    return JoystickMgr->GetCurrentName(Name);
}

// UWindowsClient::IsJoystickUsed (0x3c08d0)
UBOOL UWindowsClient::IsJoystickUsed()
{
    return JoystickMgr->HasCurrentJoystick() && JoystickMgr->UseJoystick;
}

// UWindowsClient::UseJoystick (0x3c0900)
void UWindowsClient::UseJoystick(UBOOL bUse)
{
    if (JoystickMgr->HasCurrentJoystick())
        JoystickMgr->UseJoystick = bUse;
}

// UWindowsClient::SetCurrentJoystick (0x3c0930)
void UWindowsClient::SetCurrentJoystick(INT Index)
{
    JoystickMgr->SetCurrentJoystick(Index);
}

// UWindowsClient::GetJoystickBindings (0x3c0940)
UBOOL UWindowsClient::GetJoystickBindings(INT Index, TArray<FString> &Bindings)
{
    return JoystickMgr->GetBindings(Index, Bindings);
}

// UWindowsClient::SetJoystickBindings (0x3c0950)
void UWindowsClient::SetJoystickBindings(INT Index, const TArray<FString> &Bindings)
{
    JoystickMgr->SetBindings(Index, Bindings);
}

// UWindowsClient::RestoreJoystickDefaults (0x3c0960)
void UWindowsClient::RestoreJoystickDefaults(INT Index)
{
    JoystickMgr->RestoreDefaults(Index);
}

// UWindowsClient::GetDefaultJoystickBindings (0x3c0970)
UBOOL UWindowsClient::GetDefaultJoystickBindings(INT Index, TArray<FString> &Bindings)
{
    return JoystickMgr->GetDefaultBindings(Index, Bindings);
}

// UWindowsClient::SaveJoystickConfig (0x3c0980)
void UWindowsClient::SaveJoystickConfig()
{
    JoystickMgr->SaveConfig();
}

// UWindowsClient::StaticConstructor (0x3c0ba0)
void UWindowsClient::StaticConstructor()
{
    new (GetClass(), L"StartupFullscreen", RF_Public)
        UBoolProperty(CPP_PROPERTY(StartupFullscreen), L"Display", CPF_Config);
}

// UWindowsClient::Serialize (0x3c0c30)
void UWindowsClient::Serialize(FArchive &Ar)
{
    UClient::Serialize(Ar);
    Ar << JoystickMgr;
}

// UWindowsClient::ShutdownAfterError (0x3c0c60)
//
// Gives the mouse back, silences the sound and closes the window of every viewport.
void UWindowsClient::ShutdownAfterError()
{
    SetCapture(0);
    ClipCursor(0);
    while (ShowCursor(1) < 0)
        ;
    if (Engine && Engine->Audio)
        Engine->Audio->ConditionalShutdownAfterError();
    for (INT i = Viewports.Num() - 1; i >= 0; i--)
        Viewports(i)->ConditionalShutdownAfterError();
    UObject::ShutdownAfterError();
}

// UWindowsClient::NotifyDestroy (0x3c0cc0)
//
// When the window of the preferences closes, the first viewport goes back to the full screen it has left for it.
void UWindowsClient::NotifyDestroy(void *Source)
{
    if (Source == ConfigProperties) {
        ConfigProperties = 0;
        if (ConfigReturnFullscreen && Viewports.Num())
            Viewports(0)->Exec(L"ToggleFullscreen", *GLog);
    }
}

// UWindowsClient::NewViewport (0x3c0d00)
UViewport *UWindowsClient::NewViewport(const FName Name)
{
    return new (this, Name) UWindowsViewport(2);
}

// UWindowsClient::EnableViewportWindows (0x3c0d60)
void UWindowsClient::EnableViewportWindows(DWORD ShowFlags, INT DoEnable)
{
    for (INT i = 0; i < Viewports.Num(); i++) {
        UWindowsViewport *Viewport = (UWindowsViewport *)Viewports(i);
        if ((Viewport->Actor->ShowFlags & ShowFlags) == ShowFlags)
            EnableWindow(Viewport->Window->hWnd, DoEnable);
    }
}

// UWindowsClient::ShowViewportWindows (0x3c0db0)
void UWindowsClient::ShowViewportWindows(DWORD ShowFlags, INT DoShow)
{
    for (INT i = 0; i < Viewports.Num(); i++) {
        UWindowsViewport *Viewport = (UWindowsViewport *)Viewports(i);
        if ((Viewport->Actor->ShowFlags & ShowFlags) == ShowFlags)
            Viewport->Window->Show(DoShow);
    }
}

// UWindowsClient::MakeCurrent (0x3c0e00)
//
// Makes one viewport the current one. The keys that are held down go over to it.
void UWindowsClient::MakeCurrent(UViewport *Viewport)
{
    UViewport *Previous = 0;
    for (INT i = 0; i < Viewports.Num(); i++) {
        UViewport *OldViewport = Viewports(i);
        if (OldViewport->bCurrent && OldViewport != Viewport) {
            Previous = OldViewport;
            OldViewport->bCurrent = 0;
            OldViewport->UpdateWindowFrame();
        }
    }
    if (Viewport) {
        CurrentViewport = Viewport;
        Viewport->bCurrent = 1;
        Viewport->UpdateWindowFrame();
        if (Viewport->Input && Previous && Previous->Input)
            appMemcpy(Viewport->Input->KeyState, Previous->Input->KeyState, INPUT_KEY_COUNT);
    }
}

// UWindowsClient::Tick (0x3c10c0)
//
// Redraws every viewport. The first one whose window is gone is deleted, which ends the pass.
void UWindowsClient::Tick()
{
    for (INT i = 0; i < Viewports.Num(); i++) {
        UWindowsViewport *Viewport = CastChecked<UWindowsViewport>(Viewports(i));
        if (!IsWindow(Viewport->Window->hWnd) && Viewport->Window->hWnd) {
            delete Viewport;
            return;
        }
        if ((Viewport->IsRealtime() || Viewport->unk_88) && Viewport->VirtualSlot47()) {
            if (Engine->bMultiplayer && !Engine->bOnline)
                Viewport->Repaint(i == 1);
            else
                Viewport->Repaint(1);
        }
    }
}

// UWindowsClient::Init (0x3c11d0)
//
// Registers the window class of the viewports and opens DirectInput.
void UWindowsClient::Init(UEngine *InEngine)
{
    UClient::Init(InEngine);

    TCHAR ClassName[256];
    MAKE_WINDOW_CLASS_NAME(ClassName, L"WWindowsViewportWindow");
    WWindow::RegisterWindowClass(ClassName, GIsEditor ? CS_OWNDC | CS_DBLCLKS : CS_OWNDC);

    if (!GUnk_11232798) {
        HRESULT Result = DirectInput8Create(hInstanceWindow, 0x800, IID_IDirectInput8W, &GDirectInput, 0);
        if (FAILED(Result))
            DirectInputError(L"Couldn't create input device", Result, 1);
    }

    PostEditChange();

    if (ParseParam(appCmdLine(), L"defaultres")) {
        WindowedViewportX = FullscreenViewportX = 640;
        WindowedViewportY = FullscreenViewportY = 480;
    }
}

// UWindowsClient::UWindowsClient (0x3c1310)
//
// Reserves the numbers of the hot keys that switch between programs, and makes the joystick manager.
UWindowsClient::UWindowsClient()
{
    HotKeyAltEsc = GlobalAddAtomW(L"UnrealAltEsc");
    HotKeyAltTab = GlobalAddAtomW(L"UnrealAltTab");
    HotKeyCtrlEsc = GlobalAddAtomW(L"UnrealCtrlEsc");
    HotKeyCtrlTab = GlobalAddAtomW(L"UnrealCtrlTab");
    JoystickMgr = new (this) UWinJoystickMgr;
}

// UWindowsClient::VirtualSlot46 (0x3c13e0)
UBOOL UWindowsClient::VirtualSlot46()
{
    return 1;
}

// UWindowsClient::VirtualSlot47 (0x3c13f0)
UBOOL UWindowsClient::VirtualSlot47()
{
    return 1;
}

// UWindowsClient::VirtualSlot48 (0x3c1400)
UBOOL UWindowsClient::VirtualSlot48()
{
    return 1;
}
