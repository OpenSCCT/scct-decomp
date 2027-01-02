// driver_client.h -- the window driver: UWindowsClient, UWindowsViewport and the window of a viewport
//
// Class names come from the registrations and from the name of the window class. Names of functions and members
// that Versus has too are taken over from there. The other names are invented.
#ifndef CAMPAIGN_WINDRV_DRIVER_CLIENT_H
#define CAMPAIGN_WINDRV_DRIVER_CLIENT_H

#include "driver_api.h"
#include "joysticks.h"
#include "../actor/controllers.h"
#include "../core/notify_hook.h"
#include "../engine/client.h"
#include "../engine/editor_globals.h"
#include "../engine/engine.h"
#include "../engine/viewport.h"
#include "../input/input.h"
#include "../window/window.h"

class UWindowsClient;
class UWindowsViewport;
class WConfigProperties;

const TCHAR *appCmdLine();                                          // 0x3ccbd0
UBOOL ParseParam(const TCHAR *Stream, const TCHAR *Param);          // 0x3cbae0

// Bits of APlayerController::ShowFlags. SHOW_ChildWindow is the name of Versus, the other two are invented: a view
// with one of them changes by itself, in the editor and in the game.
enum {
    SHOW_ChildWindow   = 0x200,
    SHOW_EditorRunning = 0x800,
    SHOW_GameRunning   = 0x2000
};

// The states of a viewport's window. The names are invented.
enum EViewportStatus {
    VIEWPORT_Closed,
    VIEWPORT_Open,
    VIEWPORT_Closing
};

// How a viewport shows its picture. The names are those of Versus.
enum EBlitFlags {
    BLIT_Fullscreen     = 0x01,
    BLIT_Temporary      = 0x02,
    BLIT_Direct3D       = 0x10,
    BLIT_NoWindowChange = 0x20
};

// The window of a viewport: 0x3c bytes
class WWindowsViewportWindow : public WWindow {
public:
    WWindowsViewportWindow(UWindowsViewport *InViewport) : Viewport(InViewport) {}
    virtual ~WWindowsViewportWindow();
    virtual const TCHAR *GetPackageName();
    virtual void GetWindowClassName(TCHAR *Result);
    virtual LONG WndProc(UINT Message, UINT wParam, LONG lParam);

    UWindowsViewport *Viewport;                 // 0x38
};

// WinDrv.WindowsViewport: 0x29c bytes, 72 virtual functions
class UWindowsViewport : public UViewport {
public:
    UWindowsViewport(INT PlayerCount = 0);                              // 0x3c6910
    virtual ~UWindowsViewport() { ConditionalDestroy(); }
    virtual void Destroy();                                         // 0x3c1f60
    virtual void ShutdownAfterError();                              // 0x3c1650
    virtual void VirtualSlot25(INT Option1, INT Option2);
    virtual UBOOL VirtualSlot26();
    virtual UBOOL VirtualSlot27(INT Option1, INT Option2, INT Option3);
    virtual UBOOL VirtualSlot28(INT Option1, INT Option2, INT Option3, INT Option4, INT Option5);
    virtual UBOOL VirtualSlot30(INT Key, INT Action, FLOAT Delta);  // 0x3c28b0
    virtual void VirtualSlot31(INT Option);                         // 0x3c1ac0, drops waiting messages
    virtual void Unlock();                                          // 0x3c1a80
    virtual UBOOL IsFullscreen();                                   // 0x3c1700
    virtual UBOOL VirtualSlot37(DWORD BlitFlags, INT NewX, INT NewY);   // 0x3c5b40
    virtual UBOOL VirtualSlot38(DWORD BlitFlags, INT NewX, INT NewY);   // 0x3c52c0
    virtual void SetModeCursor();                                   // 0x3c20d0
    virtual void UpdateWindowFrame();                               // 0x3c2670
    virtual void OpenWindow(DWORD ParentWindow, UBOOL bTemporary, INT NewX, INT NewY, INT OpenX, INT OpenY);
    virtual void CloseWindow();                                     // 0x3c1670
    virtual void UpdateInput(UBOOL bReset);                         // 0x3c6330
    virtual UBOOL IsKeyDown(INT Key);                               // 0x3c1710
    virtual void *GetWindow();                                      // 0x3c1730
    virtual INT VirtualSlot46(INT Command);                         // 0x3c1740, shows the window
    virtual INT VirtualSlot47();
    virtual void VirtualSlot48(INT New);
    virtual INT VirtualSlot49();
    virtual void VirtualSlot50(INT New);
    virtual INT VirtualSlot51();
    virtual void VirtualSlot52(INT New);
    virtual INT VirtualSlot53();
    virtual void VirtualSlot54(INT New);
    virtual INT VirtualSlot55();
    virtual INT VirtualSlot56();
    virtual INT VirtualSlot57();
    virtual void SetMouseCapture(UBOOL bCapture, UBOOL bClip, UBOOL bFocusOnly);    // 0x3c2930
    virtual void Repaint(UBOOL bBlit);                              // 0x3c2030
    virtual void TryRenderDevice(const TCHAR *ClassName, INT NewX, INT NewY, UBOOL bFullscreen);   // 0x3c2c50
    virtual void VirtualSlot62();                                   // 0x3c2f80
    virtual void VirtualSlot63();                                   // 0x3c57b0
    virtual INT VirtualSlot69(INT Key, INT Option2);                // 0x3c1a90
    virtual void VirtualSlot70();                                   // 0x3c8850
    virtual void StartJoysticks(DWORD CooperativeFlags);            // slot 71, 0x3c1f50

    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar);        // 0x3c3210

    void DisableAccessibilityKeys();                                // 0x3c14d0
    void RestoreAccessibilityKeys();                                // 0x3c15d0
    void SetTopness();                                              // 0x3c16a0
    void SendJoystickAxis(FLOAT Value, INT Key, FLOAT Scale, UBOOL bDeadZone);  // 0x3c1810
    void ReadMouse();                                               // 0x3c1880
    UBOOL SendStickAngle(FLOAT Forward, FLOAT Strafe);               // 0x3c2b50
    void SendStickAsPad(FLOAT Forward, FLOAT Strafe, BYTE *ProcessedKeys, DOUBLE Time);     // 0x3c3380
    void SendKey(INT Key, UBOOL bDown, BYTE *ProcessedKeys, DOUBLE Time);                   // 0x3c3500
    void SendKeys(UBOOL bReset, BYTE *ProcessedKeys);               // 0x3c3610
    void SendJoystickButtons(FJoystick *Joystick, FInputJoystickState *State, BYTE *ProcessedKeys, DOUBLE Time);  // 0x3c58a0
    void SetDisplaySize();                                          // 0x3c2e30
    void ToggleFullscreen();                                        // 0x3c2eb0
    // The buttons of the mouse and the shift keys as the editor counts them. The name is invented.
    DWORD GetMouseButtons(BYTE Keys) const;                         // 0x3c3740
    LONG ViewportWndProc(UINT Message, UINT wParam, LONG lParam);   // 0x3c37b0
    // Whether its picture changes by itself: in the game, or in the editor on demand.
    UBOOL IsRealtime() { return Actor && (Actor->ShowFlags & (SHOW_EditorRunning | SHOW_GameRunning)); }      // 0x3c09b0
    UWindowsClient *GetClient() const { return (UWindowsClient *)GetOuter(); }

    WWindowsViewportWindow *Window;             // 0x1f0
    INT                  Status;                // 0x1f4, EViewportStatus
    HWND                 ParentWindow;          // 0x1f8
    BYTE                 unk_1fc[0x4];
    INT                  HoldCount;             // 0x200, above 0 while the driver itself moves the window
    DWORD                BlitFlags;             // 0x204, EBlitFlags; 0x80 is not identified
    UBOOL                bBorderRemoved;        // 0x208
    UBOOL                unk_20c;               // 1 once the full screen has been minimized
    UBOOL                Captured;              // 0x210
    UBOOL                bUseMouseDevice;       // 0x214, "UseDIMouse" of the ini file
    POINT                SavedCursor;           // 0x218, or -1 while the mouse is free
    FRect                SavedWindowRect;       // 0x220
    INT                  SavedCaps;             // 0x230
    HCURSOR              Cursors[7];            // 0x234
    BYTE                 unk_250[0xc];
    FAccessibilityKeys   StickyKeys;            // 0x25c, as the user has set them
    FAccessibilityFilter FilterKeys;            // 0x264
    FAccessibilityKeys   ToggleKeys;            // 0x27c
    bool                 bKeysDisabled;         // 0x284
    INT                  unk_288;
    INT                  unk_28c;
    INT                  unk_290;
    INT                  unk_294;
    UBOOL                unk_298;

    DECLARE_LAZY_CLASS_IN(UWindowsViewport, L"WinDrv")
};

// WinDrv.WindowsClient: 0x108 bytes
class UWindowsClient : public UClient, public FNotifyHook {
public:
    UWindowsClient();                                               // 0x3c1310
    virtual ~UWindowsClient() { ConditionalDestroy(); }
    virtual void Destroy();
    virtual void Serialize(FArchive &Ar);
    virtual void ShutdownAfterError();
    virtual void PostEditChange();
    virtual void Init(UEngine *InEngine);
    virtual void ShowViewportWindows(DWORD ShowFlags, INT DoShow);
    virtual void EnableViewportWindows(DWORD ShowFlags, INT DoEnable);
    virtual void Tick();
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar);
    virtual UViewport *NewViewport(const FName Name);
    virtual void MakeCurrent(UViewport *Viewport);
    virtual UViewport *GetCurrentViewport();
    virtual UBOOL GetJoystickNames(TArray<FString> &Names);
    virtual INT GetCurrentJoystick();
    virtual UBOOL GetCurrentJoystickName(FString &Name);
    virtual UBOOL IsJoystickUsed();
    virtual void UseJoystick(UBOOL bUse);
    virtual void SetCurrentJoystick(INT Index);
    virtual UBOOL GetJoystickBindings(INT Index, TArray<FString> &Bindings);
    virtual void SetJoystickBindings(INT Index, const TArray<FString> &Bindings);
    virtual void RestoreJoystickDefaults(INT Index);
    virtual UBOOL GetDefaultJoystickBindings(INT Index, TArray<FString> &Bindings);
    virtual void SaveJoystickConfig();
    virtual UBOOL VirtualSlot46();
    virtual UBOOL VirtualSlot47();
    virtual UBOOL VirtualSlot48();
    // FNotifyHook
    virtual void NotifyDestroy(void *Source);

    void StaticConstructor();                                       // 0x3c0ba0

    UWinJoystickMgr   *JoystickMgr;             // 0xd4
    UBOOL              StartupFullscreen;       // 0xd8
    UBOOL              bInMenuLoop;             // 0xdc, name taken over from Versus
    UBOOL              ConfigReturnFullscreen;  // 0xe0
    BYTE               unk_e4[0x18];
    WConfigProperties *ConfigProperties;        // 0xfc
    ATOM               HotKeyAltEsc;            // 0x100
    ATOM               HotKeyAltTab;            // 0x102
    ATOM               HotKeyCtrlEsc;           // 0x104
    ATOM               HotKeyCtrlTab;           // 0x106

    DECLARE_LAZY_CLASS_IN(UWindowsClient, L"WinDrv")
};

extern FInputDevice *GMouseDevice;              // 0x1123050c, the mouse of the window
extern FInputDevice *GKeyboardDevice;           // 0x11230510; the name is invented, its data format has 256 keys

#endif // CAMPAIGN_WINDRV_DRIVER_CLIENT_H
