// gui/gui_core.h -- the GUI package: controls, pages, fonts, styles and the controller
//
// Member names, types and offsets are those that the retail script packages record, sizes and bases
// those of the class registrations. The virtual functions and their parameters come from the C++
// blocks that the packages keep, their order from the retail tables. HasMouseMoved,
// PlayInterfaceSound and PlayClickSound have invented names.
// No text of the game, its scripts or its editor has these names, and a unit that uses one has to
// record it as invented:
// delegateOnInvalidate, delegateOnMousePressed, delegateOnMouseRelease, delegateOnClick,
// delegateOnDblClick, delegateOnPreDraw, delegateOnDraw, delegateOnHitTest,
// delegateOnCapturedMouseMove, delegateOnKeyEvent, delegateOnKeyType, delegateOnDrawText,
// delegateOnNeedRawKeyPress.
#ifndef VERSUS_GUI_GUI_CORE_H
#define VERSUS_GUI_GUI_CORE_H

#include "../core/containers.h"
#include "../math/core_math.h"
#include "../script/script_delegate.h"
#include "../engine/interactions.h"

class UCanvas;
class UClass;
class UFont;
class UGUI;
class UGUIButton;
class UGUIComponent;
class UGUIController;
class UGUIFont;
class UGUILabel;
class UGUIMultiComponent;
class UGUIPage;
class UGUIStyles;
class UMaterial;
class USound;

// The parameters of the script functions and delegates that the program calls.
struct FGUIComponent_SetFocus_Parms {
    UGUIComponent *Who;
};

struct FGUIComponent_MenuStateChange_Parms {
    BYTE NewState;
};

struct FGUIComponent_NextPage_Parms {
    BITFIELD ReturnValue;
};

struct FGUIComponent_PrevPage_Parms {
    BITFIELD ReturnValue;
};

struct FGUIComponent_NextControl_Parms {
    UGUIComponent *Sender;
    BITFIELD ReturnValue;
};

struct FGUIComponent_PrevControl_Parms {
    UGUIComponent *Sender;
    BITFIELD ReturnValue;
};

struct FGUIComponent_OnMousePressed_Parms {
    UGUIComponent *Sender;
    BITFIELD bRepeat;
};

struct FGUIComponent_OnMouseRelease_Parms {
    UGUIComponent *Sender;
};

struct FGUIComponent_OnClick_Parms {
    UGUIComponent *Sender;
    BITFIELD ReturnValue;
};

struct FGUIComponent_OnDblClick_Parms {
    UGUIComponent *Sender;
    BITFIELD ReturnValue;
};

struct FGUIComponent_OnChange_Parms {
    UGUIComponent *Sender;
};

struct FGUIComponent_OnPreDraw_Parms {
    UCanvas *Canvas;
    BITFIELD ReturnValue;
};

struct FGUIComponent_OnDraw_Parms {
    UCanvas *Canvas;
    BITFIELD ReturnValue;
};

struct FGUIComponent_OnHitTest_Parms {
    FLOAT MouseX;
    FLOAT MouseY;
};

struct FGUIComponent_OnCapturedMouseMove_Parms {
    FLOAT DeltaX;
    FLOAT DeltaY;
    BITFIELD ReturnValue;
};

struct FGUIComponent_OnKeyEvent_Parms {
    BYTE Key;
    BYTE State;
    FLOAT Delta;
    BITFIELD ReturnValue;
};

struct FGUIComponent_OnKeyType_Parms {
    BYTE Key;
    FString Unicode;
    BITFIELD ReturnValue;
};

struct FGUIPage_OnCanClose_Parms {
    BITFIELD bCanceled;
    BITFIELD ReturnValue;
};

struct FGUIController_LoadMenuClasses_Parms {
    UBOOL bReload;
};

struct FGUIController_GetStringGameMode_Parms {
    INT     idMode;
    FString ReturnValue;
};

struct FGUIController_GetMenuFont_Parms {
    FString   FontName;
    UGUIFont *ReturnValue;
};

struct UGUIStyles_eventOnDraw_Parms {
    UCanvas *Canvas;
    BYTE MenuState;
    FLOAT Left;
    FLOAT Top;
    FLOAT Width;
    FLOAT Height;
    UBOOL ReturnValue;
};

struct UGUIStyles_eventOnDrawText_Parms {
    UCanvas *Canvas;
    BYTE MenuState;
    FLOAT Left;
    FLOAT Top;
    FLOAT Width;
    FLOAT Height;
    BYTE Align;
    FString Text;
    UBOOL ReturnValue;
};

// GUI.GUI: 0x2c bytes
class UGUI : public UObject {
public:
    virtual ~UGUI();
    static void InternalConstructor(void *Mem);
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UGUIController *Controller;
};

// GUI.GUIComponent: 0x190 bytes
class UGUIComponent : public UGUI {
public:
    virtual ~UGUIComponent();
    static void InternalConstructor(void *Mem);

    virtual void PreDraw(UCanvas *Canvas);
    virtual void Draw(UCanvas *Canvas);
    virtual UBOOL PerformHitTest(INT MouseX, INT MouseY);
    virtual void UpdateBounds();
    virtual FLOAT ActualWidth();
    virtual FLOAT ActualHeight();
    virtual FLOAT ActualLeft();
    virtual FLOAT ActualTop();
    virtual void SaveCanvasState(UCanvas *Canvas);
    virtual void RestoreCanvasState(UCanvas *Canvas);
    virtual UGUIComponent *UnderCursor(FLOAT MouseX, FLOAT MouseY);
    virtual UBOOL MouseMove(INT XDelta, INT YDelta);
    virtual UBOOL MousePressed(UBOOL IsRepeat);
    virtual UBOOL MouseReleased();
    virtual UBOOL MouseHover();
    virtual UBOOL NativeKeyType(BYTE &iKey, TCHAR Unicode);
    virtual UBOOL NativeKeyEvent(BYTE &iKey, BYTE &State, FLOAT Delta);
    virtual void SetDims(FLOAT Width, FLOAT Height, FLOAT Left, FLOAT Top);
    virtual void CloneDims(UGUIComponent *From);
    virtual UBOOL SpecialHit();
    virtual void NativeInvalidate();
    virtual INT MyTextLength(UCanvas *Canvas);
    void eventTimer();

    void delegateOnInvalidate()
    {
        ProcessDelegate(NAME_OnInvalidate, &__OnInvalidate__Delegate, 0, 0);
    }

    void eventSetFocus(UGUIComponent *Who)
    {
        FGUIComponent_SetFocus_Parms Parms;
        Parms.Who = Who;
        ProcessEvent(FindFunctionChecked(NAME_SetFocus, 0), &Parms, 0);
    }

    void eventMenuStateChange(BYTE NewState)
    {
        FGUIComponent_MenuStateChange_Parms Parms;
        Parms.NewState = NewState;
        ProcessEvent(FindFunctionChecked(NAME_MenuStateChange, 0), &Parms, 0);
    }

    BITFIELD eventNextPage()
    {
        FGUIComponent_NextPage_Parms Parms;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(NAME_NextPage, 0), &Parms, 0);
        return Parms.ReturnValue;
    }

    BITFIELD eventPrevPage()
    {
        FGUIComponent_PrevPage_Parms Parms;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(NAME_PrevPage, 0), &Parms, 0);
        return Parms.ReturnValue;
    }

    BITFIELD eventNextControl(UGUIComponent *Sender)
    {
        FGUIComponent_NextControl_Parms Parms;
        Parms.Sender = Sender;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(NAME_NextControl, 0), &Parms, 0);
        return Parms.ReturnValue;
    }

    BITFIELD eventPrevControl(UGUIComponent *Sender)
    {
        FGUIComponent_PrevControl_Parms Parms;
        Parms.Sender = Sender;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(NAME_PrevControl, 0), &Parms, 0);
        return Parms.ReturnValue;
    }

    void delegateOnMousePressed(UGUIComponent *Sender, BITFIELD bRepeat)
    {
        FGUIComponent_OnMousePressed_Parms Parms;
        Parms.Sender = Sender;
        Parms.bRepeat = bRepeat;
        ProcessDelegate(NAME_OnMousePressed, &__OnMousePressed__Delegate, &Parms, 0);
    }

    void delegateOnMouseRelease(UGUIComponent *Sender)
    {
        FGUIComponent_OnMouseRelease_Parms Parms;
        Parms.Sender = Sender;
        ProcessDelegate(NAME_OnMouseRelease, &__OnMouseRelease__Delegate, &Parms, 0);
    }

    BITFIELD delegateOnClick(UGUIComponent *Sender);

    BITFIELD delegateOnDblClick(UGUIComponent *Sender)
    {
        FGUIComponent_OnDblClick_Parms Parms;
        Parms.Sender = Sender;
        Parms.ReturnValue = 0;
        ProcessDelegate(NAME_OnDblClick, &__OnDblClick__Delegate, &Parms, 0);
        return Parms.ReturnValue;
    }

    __declspec(noinline) void delegateOnChange(UGUIComponent *Sender)
    {
        FGUIComponent_OnChange_Parms Parms;
        Parms.Sender = Sender;
        ProcessDelegate(NAME_OnChange, &__OnChange__Delegate, &Parms, 0);
    }

    BITFIELD delegateOnPreDraw(UCanvas *Canvas)
    {
        FGUIComponent_OnPreDraw_Parms Parms;
        Parms.ReturnValue = 0;
        Parms.Canvas = Canvas;
        ProcessDelegate(NAME_OnPreDraw, &__OnPreDraw__Delegate, &Parms, 0);
        return Parms.ReturnValue;
    }

    BITFIELD delegateOnDraw(UCanvas *Canvas)
    {
        FGUIComponent_OnDraw_Parms Parms;
        Parms.ReturnValue = 0;
        Parms.Canvas = Canvas;
        ProcessDelegate(NAME_OnDraw, &__OnDraw__Delegate, &Parms, 0);
        return Parms.ReturnValue;
    }

    void delegateOnHitTest(FLOAT MouseX, FLOAT MouseY);

    BITFIELD delegateOnCapturedMouseMove(FLOAT DeltaX, FLOAT DeltaY);

    BITFIELD delegateOnKeyEvent(BYTE &Key, BYTE &State, FLOAT Delta);

    BITFIELD delegateOnKeyType(BYTE &Key, const FString &Unicode)
    {
        FGUIComponent_OnKeyType_Parms Parms;
        Parms.ReturnValue = 0;
        Parms.Key = Key;
        Parms.Unicode = Unicode;
        ProcessDelegate(NAME_OnKeyType, &__OnKeyType__Delegate, &Parms, 0);
        Key = Parms.Key;
        return Parms.ReturnValue;
    }

    void execActualHeight(FFrame &Stack, void *const Result);
    void execActualLeft(FFrame &Stack, void *const Result);
    void execActualTop(FFrame &Stack, void *const Result);
    void execActualWidth(FFrame &Stack, void *const Result);
    void execKillTimer(FFrame &Stack, void *const Result);
    void execSetTimer(FFrame &Stack, void *const Result);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UGUIComponent *MenuOwner;
    BYTE MenuState;
    FStringNoInit IniDefault;
    FStringNoInit StyleName;
    FLOAT SelTop;
    FLOAT SelLeft;
    FLOAT SelWidth;
    FLOAT SelHeight;
    BITFIELD bBoundToParent : 1;
    BITFIELD bScaleToParent : 1;
    BITFIELD bHasFocus : 1;
    BITFIELD bVisible : 1;
    BITFIELD bAcceptsInput : 1;
    BITFIELD bCaptureTabs : 1;
    BITFIELD bCaptureMouse : 1;
    BITFIELD bNeverFocus : 1;
    BITFIELD bRepeatClick : 1;
    BITFIELD bRequireReleaseClick : 1;
    UGUIComponent *FocusInstead;
    FStringNoInit Hint;
    FLOAT WinTop;
    FLOAT WinLeft;
    FLOAT WinWidth;
    FLOAT WinHeight;
    FLOAT ComponentLeft;
    INT MouseCursorIndex;
    BITFIELD bTabStop : 1;
    BITFIELD bFocusOnWatch : 1;
    INT Tag;
    UGUILabel *FriendlyLabel;
    BITFIELD bMouseOverSound : 1;
    BYTE OnClickSound;
    UGUIStyles *Style;
    FLOAT Bounds[4];
    FLOAT ClientBounds[4];
    BITFIELD bPendingFocus : 1;
    INT TimerIndex;
    BITFIELD bTimerRepeat : 1;
    FLOAT TimerCountdown;
    FLOAT TimerInterval;
    FLOAT SaveX;
    FLOAT SaveY;
    FColor SaveColor;
    UFont *SaveFont;
    BYTE SaveStyle;
    FScriptDelegate __OnPreDraw__Delegate;
    FScriptDelegate __OnDraw__Delegate;
    FScriptDelegate __OnActivate__Delegate;
    FScriptDelegate __OnDeActivate__Delegate;
    FScriptDelegate __OnWatch__Delegate;
    FScriptDelegate __OnHitTest__Delegate;
    FScriptDelegate __OnRender__Delegate;
    FScriptDelegate __OnMessage__Delegate;
    FScriptDelegate __OnInvalidate__Delegate;
    FScriptDelegate __OnClick__Delegate;
    FScriptDelegate __OnDblClick__Delegate;
    FScriptDelegate __OnRightClick__Delegate;
    FScriptDelegate __OnMousePressed__Delegate;
    FScriptDelegate __OnMouseRelease__Delegate;
    FScriptDelegate __OnChange__Delegate;
    FScriptDelegate __OnKeyType__Delegate;
    FScriptDelegate __OnKeyEvent__Delegate;
    FScriptDelegate __OnCapturedMouseMove__Delegate;
    FScriptDelegate __OnLoadINI__Delegate;
    FScriptDelegate __OnSaveINI__Delegate;
    FScriptDelegate __OnValidate__Delegate;
};

// GUI.GUIMultiComponent: 0x1a0 bytes
class UGUIMultiComponent : public UGUIComponent {
public:
    virtual ~UGUIMultiComponent();
    static void InternalConstructor(void *Mem);

    virtual void PreDraw(UCanvas *Canvas);
    virtual void Draw(UCanvas *Canvas);
    virtual UBOOL PerformHitTest(INT MouseX, INT MouseY);
    virtual UGUIComponent *UnderCursor(FLOAT MouseX, FLOAT MouseY);
    virtual UBOOL NativeKeyType(BYTE &iKey, TCHAR Unicode);
    virtual UBOOL NativeKeyEvent(BYTE &iKey, BYTE &State, FLOAT Delta);
    virtual UBOOL SpecialHit();
    virtual void NativeInvalidate();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    TArrayNoInit<UGUIComponent *> Controls;
    UGUIComponent *FocusedControl;
};

// GUI.GUIPage: 0x2e0 bytes
class UGUIPage : public UGUIMultiComponent {
public:
    virtual ~UGUIPage();
    static void InternalConstructor(void *Mem);

    virtual void ProcessState(FLOAT DeltaTime);
    virtual void Draw(UCanvas *Canvas);
    virtual UBOOL PerformHitTest(INT MouseX, INT MouseY);
    virtual UBOOL NativeKeyEvent(BYTE &iKey, BYTE &State, FLOAT Delta);
    void UpdateTimers(FLOAT DeltaTime);
    void eventChangeHint(const FString &NewHint);
    void eventOnTick(FLOAT DeltaTime);

    // Out of line in retail.
    __declspec(noinline) BITFIELD delegateOnCanClose(BITFIELD bCanceled)
    {
        FGUIPage_OnCanClose_Parms Parms;
        Parms.bCanceled = bCanceled;
        Parms.ReturnValue = 0;
        ProcessDelegate(NAME_OnCanClose, &__OnCanClose__Delegate, &Parms, 0);
        return Parms.ReturnValue;
    }

    void execInitExecution(FFrame &Stack, void *const Result);
    void execSleep(FFrame &Stack, void *const Result);
    void execPollSleep(FFrame &Stack, void *const Result);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UMaterial *TexButton;
    FColor BackgroundBlockColor;
    UMaterial *BackgroundBlock;
    UMaterial *OnlineTex;
    INT BackgroundBlockLeft;
    INT BackgroundBlockTop;
    FStringNoInit ButtonA;
    FStringNoInit ButtonB;
    FStringNoInit ButtonY;
    FStringNoInit ButtonX;
    BITFIELD bAffBouton : 1;
    BITFIELD bAffBoutonA : 1;
    BITFIELD bAffBoutonB : 1;
    BITFIELD bAffBoutonY : 1;
    BITFIELD bAffBoutonX : 1;
    BITFIELD bBackgroundBlock : 1;
    BITFIELD bGlowButA : 1;
    BITFIELD bGlowButB : 1;
    BITFIELD bGlowButY : 1;
    BITFIELD bGlowButX : 1;
    BITFIELD bValidate : 1;
    BITFIELD bDisplayGameInvite : 1;
    BITFIELD bDisplayFriendRequest : 1;
    FName InitialState;
    FLOAT LatentFloat;
    UGUIComponent *LastFocused;
    UGUIPage *ParentPage;
    TArrayNoInit<UGUIComponent *> Timers;
    USound *OpenSound;
    USound *CloseSound;
    UMaterial *Background;
    UMaterial *BackgroundUBICom;
    FColor BackgroundColor;
    FColor InactiveFadeColor;
    BYTE BackgroundRStyle;
    BITFIELD bAffBalayage : 1;
    BITFIELD bRenderWorld : 1;
    BITFIELD bPauseIfPossible : 1;
    BITFIELD bCheckResolution : 1;
    BITFIELD bRequire640x480 : 1;
    BITFIELD bPersistent : 1;
    BITFIELD bScriptInitialized : 1;
    BITFIELD bAllowedAsLast : 1;
    BITFIELD bRememberFocus : 1;
    UMaterial *MatFlash;
    FLOAT fFlashTime;
    FLOAT fPressTime;
    BITFIELD bPress : 1;
    FLOAT FlashTime;
    FLOAT PressTime;
    FLOAT fDstX1;
    FLOAT fDstY1;
    FLOAT fDstX2;
    FLOAT fDstY2;
    FLOAT fDstX3;
    FLOAT fDstY3;
    FLOAT fDstX4;
    FLOAT fDstY4;
    FLOAT fSrcX1;
    FLOAT fSrcY1;
    FLOAT fSrcX2;
    FLOAT fSrcY2;
    FLOAT fSrcX3;
    FLOAT fSrcY3;
    FLOAT fSrcX4;
    FLOAT fSrcY4;
    FStringNoInit TitlePage;
    FLOAT TimeTitle;
    INT oldTimeTitle;
    FLOAT fDestX;
    FLOAT fDestY;
    FLOAT fSrcX;
    FLOAT fSrcY;
    FLOAT fCurX;
    FLOAT fCurY;
    UGUIButton *GUIButtonA;
    UGUIButton *GUIButtonB;
    UGUIButton *GUIButtonY;
    UGUIButton *GUIButtonX;
    BITFIELD bProcessButtons : 1;
    FScriptDelegate __OnOpen__Delegate;
    FScriptDelegate __OnReOpen__Delegate;
    FScriptDelegate __OnCanClose__Delegate;
    FScriptDelegate __OnClose__Delegate;
};

// GUI.GUIFont: 0x58 bytes
class UGUIFont : public UGUI {
public:
    virtual ~UGUIFont();
    static void InternalConstructor(void *Mem);

    UFont *GetFont(INT XRes);
    UFont *eventGetFont(INT XRes);

    void execGetFont(FFrame &Stack, void *const Result);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FStringNoInit KeyName;
    BITFIELD bFixedSize : 1;
    TArrayNoInit<FName> FontArrayNames;
    TArrayNoInit<UFont *> FontArrayFonts;
    FName FontPackage;
};

// GUI.GUIStyles: 0xf8 bytes
class UGUIStyles : public UGUI {
public:
    virtual ~UGUIStyles();
    static void InternalConstructor(void *Mem);
    UBOOL delegateOnDraw(UCanvas *Canvas, BYTE State, FLOAT Left, FLOAT Top, FLOAT Width,
        FLOAT Height);
    UBOOL delegateOnDrawText(UCanvas *Canvas, BYTE State, FLOAT Left, FLOAT Top, FLOAT Width,
        FLOAT Height, BYTE Align, const FString &Text);
    void Draw(UCanvas *Canvas, BYTE State, FLOAT Left, FLOAT Top, FLOAT Width, FLOAT Height);
    void DrawText(UCanvas *Canvas, BYTE State, FLOAT Left, FLOAT Top, FLOAT Width, FLOAT Height,
        BYTE Just, const TCHAR *Text);
    void TextSize(UCanvas *Canvas, BYTE State, const TCHAR *Text, INT &XL, INT &YL);

    void execDraw(FFrame &Stack, void *const Result);
    void execDrawText(FFrame &Stack, void *const Result);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FStringNoInit KeyName;
    BYTE RStyles[5];
    UMaterial *Images[5];
    BYTE ImgStyle[5];
    FColor FontColors[5];
    FColor ImgColors[5];
    UGUIFont *Fonts[5];
    INT BorderOffsets[4];
    FStringNoInit FontNames[5];
    BITFIELD CatchCorners : 1;
    BITFIELD CheckTRCButton : 1;
    BITFIELD bRegistered : 1;
    FScriptDelegate __OnDraw__Delegate;
    FScriptDelegate __OnDrawText__Delegate;
};

// GUI.GUIController: 0xe9c bytes
class UGUIController : public UBaseGUIController {
public:
    virtual ~UGUIController();
    static void InternalConstructor(void *Mem);

    virtual UBOOL NativeKeyType(BYTE &iKey, TCHAR Unicode);
    virtual UBOOL NativeKeyEvent(BYTE &iKey, BYTE &State, FLOAT Delta);
    virtual void NativeTick(FLOAT DeltaTime);
    virtual void NativePreRender(UCanvas *Canvas);
    virtual void NativePostRender(UCanvas *Canvas);
    virtual void LookUnderCursor(FLOAT dX, FLOAT dY);                  // slot 28
    virtual UBOOL MousePressed(UBOOL IsRepeat);
    virtual UBOOL MouseReleased();

    UGUIComponent *UnderCursor(FLOAT MouseX, FLOAT MouseY);
    UBOOL HasMouseMoved();
    void PlayInterfaceSound(USound *Sound);
    void PlayClickSound(BYTE SoundNum);

    void eventMoveFocused(UGUIComponent *Ctrl, INT bmLeft, INT bmTop, INT bmWidth, INT bmHeight,
        FLOAT ClipX, FLOAT ClipY);
    void eventLoadMenuClasses(UBOOL bReload)
    {
        FGUIController_LoadMenuClasses_Parms Parms;
        Parms.bReload = bReload;
        ProcessEvent(FindFunctionChecked(NAME_LoadMenuClasses, 0), &Parms, 0);
    }
    BITFIELD delegateOnNeedRawKeyPress(BYTE NewKey);

    FString eventGetStringGameMode(INT idMode)
    {
        FGUIController_GetStringGameMode_Parms Parms;
        Parms.idMode = idMode;
        ProcessEvent(FindFunctionChecked(NAME_GetStringGameMode, 0), &Parms, 0);
        return Parms.ReturnValue;
    }

    // Out of line in retail.
    __declspec(noinline) UGUIFont *eventGetMenuFont(const FString &FontName)
    {
        FGUIController_GetMenuFont_Parms Parms;
        Parms.ReturnValue = 0;
        Parms.FontName = FontName;
        ProcessEvent(FindFunctionChecked(NAME_GetMenuFont, 0), &Parms, 0);
        return Parms.ReturnValue;
    }

    void execAutoPatch(FFrame &Stack, void *const Result);
    void execCauseInputEvent(FFrame &Stack, void *const Result);
    void execGetCurrentRes(FFrame &Stack, void *const Result);
    void execGetDedicatedServerGameMode(FFrame &Stack, void *const Result);
    void execGetDedicatedServerLobby(FFrame &Stack, void *const Result);
    void execGetDedicatedServerMapname(FFrame &Stack, void *const Result);
    void execGetDedicatedServerMinPlayer(FFrame &Stack, void *const Result);
    void execGetDedicatedServerName(FFrame &Stack, void *const Result);
    void execGetDedicatedServerPassword(FFrame &Stack, void *const Result);
    void execGetDedicatedServerPort(FFrame &Stack, void *const Result);
    void execGetDedicatedServerRevenge(FFrame &Stack, void *const Result);
    void execGetDedicatedServerUbiAccount(FFrame &Stack, void *const Result);
    void execGetDedicatedServerUbiPassword(FFrame &Stack, void *const Result);
    void execGetDefaultServerPort(FFrame &Stack, void *const Result);
    void execGetEAXStatus(FFrame &Stack, void *const Result);
    void execGetJoinIpIp(FFrame &Stack, void *const Result);
    void execGetJoinIpPort(FFrame &Stack, void *const Result);
    void execGetMapList(FFrame &Stack, void *const Result);
    void execGetMasterVersion(FFrame &Stack, void *const Result);
    void execGetMenuFont(FFrame &Stack, void *const Result);
    void execGetProfileCount(FFrame &Stack, void *const Result);
    void execGetProfileList(FFrame &Stack, void *const Result);
    void execGetProfileName(FFrame &Stack, void *const Result);
    void execGetStyle(FFrame &Stack, void *const Result);
    void execGetTeamSymbolList(FFrame &Stack, void *const Result);
    void execGetVersion(FFrame &Stack, void *const Result);
    void execHasMemoryCardBeenChanged(FFrame &Stack, void *const Result);
    void execIsAmateurMap(FFrame &Stack, void *const Result);
    void execIsAutoValidatePage(FFrame &Stack, void *const Result);
    void execIsBetaVersion(FFrame &Stack, void *const Result);
    void execIsCreateServer(FFrame &Stack, void *const Result);
    void execIsDedicatedServer(FFrame &Stack, void *const Result);
    void execIsDedicatedServerCreateGame(FFrame &Stack, void *const Result);
    void execIsGetAccountListFinished(FFrame &Stack, void *const Result);
    void execIsGetProfileListFinished(FFrame &Stack, void *const Result);
    void execIsLANEnable(FFrame &Stack, void *const Result);
    void execIsMapExists(FFrame &Stack, void *const Result);
    void execIsMemoryCardReady(FFrame &Stack, void *const Result);
    void execIsOnlineAvailable(FFrame &Stack, void *const Result);
    void execIsProfileOnMC(FFrame &Stack, void *const Result);
    void execIsRemoveProfileFinished(FFrame &Stack, void *const Result);
    void execIsRequestJoinIp(FFrame &Stack, void *const Result);
    void execIsSavingMediaAvailable(FFrame &Stack, void *const Result);
    void execIsUseProfileFinished(FFrame &Stack, void *const Result);
    void execIsWriteAccountListFinished(FFrame &Stack, void *const Result);
    void execIsWriteProfileFinished(FFrame &Stack, void *const Result);
    void execLANParty_DumpPlayerInfo(FFrame &Stack, void *const Result);
    void execLANParty_DumpTeamInfo(FFrame &Stack, void *const Result);
    void execLANParty_MatchFinished(FFrame &Stack, void *const Result);
    void execLANParty_MatchStarted(FFrame &Stack, void *const Result);
    void execLaunchDashBoardMemoryPage(FFrame &Stack, void *const Result);
    void execLaunchNewImage(FFrame &Stack, void *const Result);
    void execLaunchURL(FFrame &Stack, void *const Result);
    void execLoadDecoText(FFrame &Stack, void *const Result);
    void execNeededSpaceToSaveProfile(FFrame &Stack, void *const Result);
    void execPlaySound(FFrame &Stack, void *const Result);
    void execRequestGetAccountList(FFrame &Stack, void *const Result);
    void execRequestGetProfileList(FFrame &Stack, void *const Result);
    void execRequestRemoveProfile(FFrame &Stack, void *const Result);
    void execRequestUseProfile(FFrame &Stack, void *const Result);
    void execRequestWriteAccountList(FFrame &Stack, void *const Result);
    void execRequestWriteProfile(FFrame &Stack, void *const Result);
    void execResetAutoValidatePage(FFrame &Stack, void *const Result);
    void execResetCreateServer(FFrame &Stack, void *const Result);
    void execResetDedicatedServerSkipMenus(FFrame &Stack, void *const Result);
    void execResetJoinIpRequest(FFrame &Stack, void *const Result);
    void execSetDefaultServerPort(FFrame &Stack, void *const Result);
    void execSetEAXStatus(FFrame &Stack, void *const Result);
    void execSetMemoryCardActivation(FFrame &Stack, void *const Result);
    void execShutdown(FFrame &Stack, void *const Result);
    void execTryJoinIp(FFrame &Stack, void *const Result);
    void execUpdateDedicatedServerTitle(FFrame &Stack, void *const Result);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FStringNoInit serverSaidInvalidCdKey;
    FStringNoInit portAlreadyUsed1;
    FStringNoInit portAlreadyUsed2;
    TArrayNoInit<UGUIPage *> MenuStack;
    UGUIPage *ActivePage;
    TArrayNoInit<UGUIFont *> FontStack;
    TArrayNoInit<UGUIStyles *> StyleStack;
    TArrayNoInit<FName> StyleNames;
    TArrayNoInit<UMaterial *> MouseCursors;
    TArrayNoInit<FVector> MouseCursorOffset;
    TArrayNoInit<UGUIPage *> PersistentStack;
    INT MouseX;
    INT MouseY;
    INT LastMouseX;
    INT LastMouseY;
    BITFIELD ShiftPressed : 1;
    BITFIELD AltPressed : 1;
    BITFIELD CtrlPressed : 1;
    FLOAT DblClickWindow;
    FLOAT LastClickTime;
    INT LastClickX;
    INT LastClickY;
    FLOAT ButtonRepeatDelay;
    BYTE RepeatKey;
    FLOAT RepeatDelta;
    FLOAT RepeatTime;
    FLOAT CursorFade;
    INT CursorStep;
    FLOAT FastCursorFade;
    INT FastCursorStep;
    UGUIComponent *FocusedControl;
    UGUIComponent *ActiveControl;
    UGUIComponent *SkipControl;
    UGUIComponent *MoveControl;
    BITFIELD bIgnoreNextRelease : 1;
    BITFIELD bModAuthor : 1;
    BITFIELD bDesignMode : 1;
    BITFIELD bHighlightCurrent : 1;
    BITFIELD bCurMenuInitialized : 1;
    FStringNoInit GameResolution;
    FLOAT MenuMouseSens;
    BITFIELD MainNotWanted : 1;
    USound *MouseOverSound;
    USound *ClickSound;
    USound *EditSound;
    USound *UpSound;
    USound *DownSound;
    USound *TicSound;
    BITFIELD bForceMouseCheck : 1;
    BITFIELD bIgnoreUntilPress : 1;
    TArrayNoInit<FString> StateGame;
    INT iLastLobby;
    FStringNoInit CorruptedMap;
    FStringNoInit CorruptedLegend;
    FStringNoInit MissingMap;
    FStringNoInit ServerFull;
    FStringNoInit Kicked;
    FStringNoInit Banned;
    FStringNoInit NeedPassword;
    FStringNoInit WrongPassword;
    TArrayNoInit<FString> NameMode;
    TArrayNoInit<FString> TextSpy;
    TArrayNoInit<FString> TextSentry;
    TArrayNoInit<UMaterial *> ImageMode;
    FStringNoInit ErrVersionMisMatch;
    FStringNoInit ErrPunkMisMatch;
    UMaterial *WhiteBorder;
    INT PadUp;
    INT PadDown;
    INT PadLeft;
    INT PadRight;
    INT PadValidate;
    INT PadCancel;
    INT PadBack;
    INT PadDelete;
    INT PadRefresh;
    INT PadOption;
    INT PadLegend;
    INT PadStart;
    INT OnlineMenuCurrentTab;
    INT Ping;
    INT GameModeMask;
    BITFIELD FullServer : 1;
    BITFIELD PunkServer : 1;
    BITFIELD Locked : 1;
    BITFIELD Version : 1;
    BITFIELD bUseBlackList : 1;
    INT iTutorat;
    INT iAlternate;
    INT LadderGame;
    BITFIELD bGameSettingChanged : 1;
    BITFIELD bAccesToChangeMap : 1;
    INT GamesInRow;
    BITFIELD bDebugMode : 1;
    BITFIELD bLaunched : 1;
    BITFIELD bCanHandleRJ45Events : 1;
    INT minPlayerDedicatedServer;
    BITFIELD bDedicatedServerHidingMatch : 1;
    INT CreateMatchWantedLobby;
    FStringNoInit CreateMatchWantedPassWord;
    FStringNoInit CreateMatchWantedName;
    FScriptDelegate __OnNeedRawKeyPress__Delegate;
    FScriptDelegate __OnGetMessage__Delegate;
};

#endif // VERSUS_GUI_GUI_CORE_H
