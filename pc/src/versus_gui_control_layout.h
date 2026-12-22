// versus_gui_control_layout.h -- the classes of the GUI controls that draw and place themselves
//
// The part of the GUI package that the controls, the lists and the page need, with the overrides
// they declare. Member names, types and offsets are those the retail script packages record for
// each class; class sizes are checked at the end. A virtual function is named only where it is
// identified, otherwise by its slot. versus_gui_script_layout.h declares the package for the units
// that came before: never include both.
#ifndef VERSUS_GUI_CONTROL_LAYOUT_H
#define VERSUS_GUI_CONTROL_LAYOUT_H

#include "versus_build.h"
#include "unreal_types.h"

extern "C" {
__declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *Text);
__declspec(dllimport) TCHAR *__cdecl wcscpy(TCHAR *Dest, const TCHAR *Src);
__declspec(dllimport) TCHAR *__cdecl wcscat(TCHAR *Dest, const TCHAR *Src);
__declspec(dllimport) TCHAR *__cdecl wcschr(const TCHAR *Text, TCHAR Find);
__declspec(dllimport) TCHAR *__cdecl wcsstr(const TCHAR *Text, const TCHAR *Find);
__declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *A, const TCHAR *B);
__declspec(dllimport) double __cdecl floor(double Value);
}

DOUBLE __cdecl appSeconds();
INT __cdecl appRound(FLOAT Value);
INT __cdecl appFloor(FLOAT Value);
INT __cdecl appSprintf(TCHAR *Dest, const TCHAR *Format, ...);
void __cdecl appMemcpy(void *Dest, const void *Src, INT Count);

inline INT appStrlen(const TCHAR *Text) { return (INT)wcslen(Text); }
inline INT appStricmp(const TCHAR *A, const TCHAR *B) { return _wcsicmp(A, B); }
inline TCHAR *appStrcpy(TCHAR *Dest, const TCHAR *Src) { return wcscpy(Dest, Src); }

class UObject;
class UClass;
class UFunction;
class UProperty;
class UGUIFont;
class FArchive;
struct FFrame;
struct FStateFrame;

#define RESULT_DECL void *const Result
#define DECLARE_NATIVE(Name) void Name(FFrame &Stack, RESULT_DECL);

typedef void (UObject::*Native)(FFrame &Stack, RESULT_DECL);
extern Native GNatives[];       // indexed by bytecode token

// What the last variable expression addressed.
extern BYTE      *GPropAddr;
extern UObject   *GPropObject;
extern UProperty *GProperty;

template<class T> inline T Min(const T A, const T B) { return A <= B ? A : B; }
template<class T> inline T Max(const T A, const T B) { return A >= B ? A : B; }
template<class T> inline T Clamp(const T Value, const T Low, const T High)
{
    return Value < Low ? Low : Value < High ? Value : High;
}

// Names of the GUI package, by their index in the name table: the executable registers them
// before it loads packages.
enum EName {
    NAME_None                      = 0,
    NAME_CloseMenu                 = 0x13d3,
    NAME_SetFocus                  = 0xabaa,
    NAME_OnPreDraw                 = 0xce72,
    NAME_OnDraw                    = 0xce74,
    NAME_OnHitTest                 = 0xce7c,
    NAME_OnClick                   = 0xce86,
    NAME_OnDblClick                = 0xce88,
    NAME_OnMousePressed            = 0xce8c,
    NAME_OnMouseRelease            = 0xce8f,
    NAME_OnChange                  = 0xce91,
    NAME_OnKeyType                 = 0xce93,
    NAME_OnKeyEvent                = 0xce95,
    NAME_OnCapturedMouseMove       = 0xce97,
    NAME_MenuStateChange           = 0xcea4,
    NAME_NextControl               = 0xceae,
    NAME_PrevControl               = 0xceaf,
    NAME_NextPage                  = 0xceb0,
    NAME_PrevPage                  = 0xceb1,
    NAME_OnCanClose                = 0xcfab,
    NAME_CompareItem               = 0xd0d9,
    NAME_GetSortString             = 0xd115,
    NAME_OnColumnSized             = 0xd116,
    NAME_OnSortChanged             = 0xd118,
    NAME_OnDrawCaption             = 0xd13f,
    NAME_OnDrawText                = 0xd196,
    NAME_GetFont                   = 0xd19c,
    NAME_GetMenuFont               = 0xd1db,
    NAME_AddItem                   = 0x10afd5,
    NAME_GetStringGameMode         = 0x10b2cd
};

// An index into the global name table.
class FName {
public:
    INT Index;

    FName() {}
    FName(INT N) : Index(N) {}
    FName(const FName &Other) : Index(Other.Index) {}
    UBOOL operator==(const FName &Other) const { return Index == Other.Index; }
    UBOOL operator!=(const FName &Other) const { return Index != Other.Index; }
};

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
};

struct FColor {
    union {
        struct { BYTE B, G, R, A; };
        DWORD Value;
    };

    FColor() {}
    FColor(BYTE InR, BYTE InG, BYTE InB, BYTE InA = 255) : B(InB), G(InG), R(InR), A(InA) {}
};

struct FScriptDelegate {
    UObject *Object;
    FName    FunctionName;
};

// The untyped storage of every dynamic array.
class FArray {
public:
    void *Data;
    INT   ArrayNum;
    INT   ArrayMax;

    INT Add(INT Count, INT ElementSize);
    INT AddZeroed(INT ElementSize, INT Count);
    void Insert(INT Index, INT Count, INT ElementSize);
    void Remove(INT Index, INT Count, INT ElementSize);
    void Empty(INT ElementSize, INT Slack);
    INT Num() const { return ArrayNum; }
};

// A dynamic array of T.
template<class T> class TArray : public FArray {
public:
    TArray() { Data = 0; ArrayNum = 0; ArrayMax = 0; }
    ~TArray();
    T &operator()(INT Index) { return ((T *)Data)[Index]; }
    INT Add(INT Count = 1) { return FArray::Add(Count, sizeof(T)); }
    INT AddZeroed(INT Count = 1) { return FArray::AddZeroed(sizeof(T), Count); }
    void Insert(INT Index, INT Count = 1) { FArray::Insert(Index, Count, sizeof(T)); }
    void Remove(INT Index, INT Count = 1);
    void Empty(INT Slack = 0);
};

template<class T> TArray<T>::~TArray() { Remove(0, ArrayNum); }

template<class T> void TArray<T>::Remove(INT Index, INT Count)
{
    for (INT i = Index; i < Index + Count; i++)
        (&(*this)(i))->~T();
    FArray::Remove(Index, Count, sizeof(T));
}

template<class T> void TArray<T>::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~T();
    FArray::Empty(sizeof(T), Slack);
}

// A dynamic string: an array of TCHAR that includes the terminating zero.
class FString : public FArray {
public:
    FString() { Data = 0; ArrayNum = 0; ArrayMax = 0; }
    FString(const FString &Other);
    FString(const TCHAR *Text);
    FString(const ANSICHAR *Text);
    ~FString();
    FString &operator=(const FString &Other);
    FString &operator=(const TCHAR *Text);
    FString &operator+=(const TCHAR *Text);
    FString operator*(const TCHAR *Text) const;
    FString operator*(const FString &Other) const;
    FString operator+(const TCHAR *Text) const;
    FString operator+(const FString &Other) const;
    UBOOL operator!=(const FString &Other) const;
    FString Left(INT Count) const;
    FString Mid(INT Start, INT Count = 0x7fffffff) const;
    static FString __cdecl Printf(const TCHAR *Format, ...);

    const TCHAR *operator*() const { return Num() ? (const TCHAR *)Data : L""; }
    INT Len() const { return Num() ? Num() - 1 : 0; }
};

struct FGUIController_GetMenuFont_Parms {
    FString   FontName;
    UGUIFont *ReturnValue;
};

struct FBaseGUIController_CloseMenu_Parms {
    BITFIELD bCanceled;
    FName    fnameParam;
    FString  Param1;
    FString  Param2;
    BITFIELD ReturnValue;

    __declspec(noinline) ~FBaseGUIController_CloseMenu_Parms() {}  // out of line in retail
};

struct FGUIPage_OnCanClose_Parms {
    BITFIELD bCanceled;
    BITFIELD ReturnValue;
};

struct FGUISlider_OnDrawCaption_Parms {
    FString ReturnValue;
};

// Core.Object: 0x28 bytes, 22 virtual functions
class UObject {
public:
    virtual DWORD __stdcall QueryInterface(const struct FGuid &RefIID, void **InterfacePtr);
    virtual DWORD __stdcall AddRef();
    virtual DWORD __stdcall Release();
    virtual ~UObject();
    virtual void ProcessEvent(UFunction *Function, void *Parms, void *Result = 0);
    virtual void ProcessDelegate(FName DelegateName, FScriptDelegate *Delegate, void *Parms,
        void *Result = 0);
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void Destroy();
    virtual void Serialize(FArchive &Ar);
    virtual UBOOL IsPendingKill();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void ProcessState(FLOAT DeltaSeconds);      // slot 15, name invented
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void NetDirty(UProperty *Property);

    INT          Index;
    BYTE         unk_8[0x4];
    FStateFrame *StateFrame;    // set while the object runs state code
    BYTE         unk_10[0x8];
    UObject     *Outer;
    DWORD        ObjectFlags;
    FName        Name;
    UClass      *Class;

    FName GetFName() const { return Name; }
    UClass *GetClass() const { return Class; }
    UBOOL IsA(UClass *SomeBase) const;
    UFunction *FindFunctionChecked(FName InName, INT Global = 0);
};

class UField : public UObject {
public:
    UField *SuperField;
    UField *Next;
};

class UStruct : public UField {
public:
    BYTE unk_30[0x68 - 0x30];

    UStruct *GetSuperStruct() const { return (UStruct *)SuperField; }
};

class UClass : public UStruct {
public:
    BYTE unk_68[0x114 - 0x68];
};

// The state of one executing script function.
struct FFrame {
    void    *VTable;
    UStruct *Node;              // the function or state being executed
    UObject *Object;            // the object it executes on
    BYTE    *Code;              // next bytecode to read
    BYTE    *Locals;

    // Executes one bytecode expression and stores its value in Result.
    void Step(UObject *Context, RESULT_DECL)
    {
        INT B = *Code++;
        (Context->*GNatives[B])(*this, Result);
    }
};

// The state an object is in.
struct FStateFrame : public FFrame {
    BYTE     unk_14[0x4];
    UStruct *StateNode;         // 0x18
    BYTE     unk_1c[0x8];
    INT      LatentAction;      // 0x24: the latent native that is waiting
};

// Parameter readers of a script native. P_FINISH steps over the end-of-parameters token.
#define P_GET_UBOOL(Var) UBOOL Var = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_BYTE(Var) BYTE Var = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_INT(Var) INT Var = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_FLOAT(Var) FLOAT Var = 0.0f; Stack.Step(Stack.Object, &Var)
#define P_GET_OBJECT(Cls, Var) Cls *Var = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_VECTOR(Var) FVector Var; Stack.Step(Stack.Object, &Var)
#define P_GET_ROTATOR(Var) FRotator Var; Stack.Step(Stack.Object, &Var)
#define P_GET_STR(Var) FString Var; Stack.Step(Stack.Object, &Var)
#define P_FINISH Stack.Code++

// Object, if it is of class T or of a class made from it.
template<class T> inline T *Cast(UObject *Object)
{
    if (Object)
        for (UStruct *C = Object->Class; C; C = C->GetSuperStruct())
            if (C == T::StaticClass())
                return (T *)Object;
    return 0;
}

// Engine.Material, as far as the GUI calls it
class UMaterial : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual INT MaterialUSize();
    virtual INT MaterialVSize();
};

// Engine.Texture, as far as the GUI uses it
class UTexture : public UMaterial {
};

class APlayerController;
class UBaseGUIController;
class UCanvas;
class UFont;
class UGUIButton;
class UGUIComboButton;
class UGUIComponent;
class UGUIController;
class UGUIEditBox;
class UGUIFont;
class UGUILabel;
class UGUIList;
class UGUIListBase;
class UGUIListBox;
class UGUIPage;
class UGUIScrollBarBase;
class UGUIStyles;
class UGUITabButton;
class UGUITabPanel;
class UInteraction;
class UInteractionMaster;
class UMaterial;
class UPlayer;
class USound;
class UTexture;
class UViewport;
class UmoNumericEdit;

struct FMultiColumnSortData {
    FString SortString;
    INT SortItem;
};

struct FGUIListElem {
    FString Item;
    UObject *ExtraData;
    FString ExtraStrData;

    __declspec(noinline) ~FGUIListElem() {}     // out of line in retail
};

// Engine.Player: 0x68 bytes
class UPlayer : public UObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    INT vfOut;
    INT vfExec;
    APlayerController *Actor;
    UInteraction *Console;
    BITFIELD bWindowsMouseAvailable : 1;
    BITFIELD bShowWindowsMouse : 1;
    BITFIELD bSuspendPrecaching : 1;
    BITFIELD bIsChattingInLobby : 1;
    FLOAT WindowsMouseX;
    FLOAT WindowsMouseY;
    INT CurrentNetSpeed;
    INT ConfiguredInternetSpeed;
    INT ConfiguredLanSpeed;
    BYTE SelectedCursor;
    UInteractionMaster *InteractionMaster;
    TArray<UInteraction *> LocalInteractions;
    UBaseGUIController *GUIController;
};

// Engine.Canvas: 0x80 bytes
class UCanvas : public UObject {
public:
    void StrLen(UFont *InFont, FLOAT ScaleX, FLOAT ScaleY, INT &XL, INT &YL, const TCHAR *Text);
    void DrawTile(UMaterial *Material, FLOAT X, FLOAT Y, FLOAT XL, FLOAT YL, FLOAT U, FLOAT V,
        FLOAT UL, FLOAT VL, FLOAT Z, FColor Color);
    void DrawTileStretched(UMaterial *Material, FLOAT X, FLOAT Y, FLOAT Width, FLOAT Height);
    void DrawTileRect_102550(UMaterial *Material, FLOAT X, FLOAT Y, FLOAT Width, FLOAT Height);
    void DrawTileFull_102590(UMaterial *Material, FLOAT X, FLOAT Y, FLOAT Width, FLOAT Height);
    void DrawTileAspect_102600(UMaterial *Material, FLOAT X, FLOAT Y, FLOAT Width, FLOAT Height,
        BYTE Align);
    void __cdecl DrawTextJustified(BYTE Justification, FLOAT X1, FLOAT Y1, FLOAT X2, FLOAT Y2,
        const TCHAR *Format, ...);
    // Expands the key tokens of a text in place. The name is invented.
    void ReplaceTextTokens(TCHAR *Text);
    static void __stdcall WrapStringToArray(UCanvas *Canvas, const TCHAR *Text,
        TArray<FString> *OutArray, FLOAT Width, UFont *Font, TCHAR EOL);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UFont *Font;
    FLOAT OrgX;
    FLOAT OrgY;
    FLOAT ClipX;
    FLOAT ClipY;
    FLOAT CurX;
    FLOAT CurY;
    FLOAT Z;
    BYTE Style;
    FLOAT CurYL;
    FColor DrawColor;
    BITFIELD bCenter : 1;
    BITFIELD bNoSmooth : 1;
    INT SizeX;
    INT SizeY;
    UFont *TinyFont;
    UFont *SmallFont;
    UFont *MedFont;
    FName TinyFontName;
    FName SmallFontName;
    FName MedFontName;
    UViewport *Viewport;
    INT pCanvasUtil;
};

// Engine.Interactions: 0x28 bytes
class UInteractions : public UObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

};

// Engine.Interaction: 0x34 bytes
class UInteraction : public UInteractions {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    BITFIELD bActive : 1;
    BITFIELD bVisible : 1;
    BITFIELD bRequiresTick : 1;
    BITFIELD bNativeEvents : 1;
    UPlayer *ViewportOwner;
    UInteractionMaster *Master;
};

// Engine.BaseGUIController: 0xc50 bytes
class UBaseGUIController : public UInteraction {
public:
    BITFIELD eventCloseMenu(BITFIELD bCanceled, FName fnameParam, const FString &Param1,
        const FString &Param2);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FString LocalizedKeyName[256];
    UMaterial *DefaultPens[3];
    INT SaveOfOldPage;
    BITFIELD bFirstTime : 1;
    BITFIELD bInGame : 1;
    BITFIELD bInMatch : 1;
    BITFIELD bNewProfile : 1;
    FScriptDelegate __OnAdminReply__Delegate;
};

// GUI.GUI: 0x2c bytes
class UGUI : public UObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UGUIController *Controller;
};

// The parameters of the script functions and delegates a component calls.
struct FGUIComponent_SetFocus_Parms {
    UGUIComponent *Who;
};

struct FGUIComponent_MenuStateChange_Parms {
    BYTE NewState;
};

struct FGUIComponent_OnClick_Parms {
    UGUIComponent *Sender;
    BITFIELD ReturnValue;
};

struct FGUIComponent_OnDraw_Parms {
    UCanvas *Canvas;
    BITFIELD ReturnValue;
};

// GUI.GUIComponent: 0x190 bytes
class UGUIComponent : public UGUI {
public:
    virtual void PreDraw(UCanvas *Canvas);
    virtual void Draw(UCanvas *Canvas);
    virtual UBOOL PerformInBounds(INT MouseX, INT MouseY);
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
    virtual void SetPosition(FLOAT Width, FLOAT Height, FLOAT Left, FLOAT Top);  // slot 39
    virtual void VirtualSlot40();
    virtual UBOOL VirtualSlot41();
    virtual void VirtualSlot42();
    virtual INT VirtualSlot43(UCanvas *Canvas);         // the width of the text shown

    void eventSetFocus(UGUIComponent *Who)
    {
        FGUIComponent_SetFocus_Parms Parms;
        Parms.Who = Who;
        ProcessEvent(FindFunctionChecked(FName(NAME_SetFocus), 0), &Parms, 0);
    }

    void eventMenuStateChange(BYTE NewState)
    {
        FGUIComponent_MenuStateChange_Parms Parms;
        Parms.NewState = NewState;
        ProcessEvent(FindFunctionChecked(FName(NAME_MenuStateChange), 0), &Parms, 0);
    }

    BITFIELD delegateOnClick(UGUIComponent *Sender)
    {
        FGUIComponent_OnClick_Parms Parms;
        Parms.ReturnValue = 0;
        Parms.Sender = Sender;
        ProcessDelegate(FName(NAME_OnClick), &__OnClick__Delegate, &Parms, 0);
        return Parms.ReturnValue;
    }

    BITFIELD delegateOnDraw(UCanvas *Canvas)
    {
        FGUIComponent_OnDraw_Parms Parms;
        Parms.ReturnValue = 0;
        Parms.Canvas = Canvas;
        ProcessDelegate(FName(NAME_OnDraw), &__OnDraw__Delegate, &Parms, 0);
        return Parms.ReturnValue;
    }

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UGUIComponent *MenuOwner;
    BYTE MenuState;
    FString IniDefault;
    FString StyleName;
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
    FString Hint;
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
    virtual void PreDraw(UCanvas *Canvas);
    virtual void Draw(UCanvas *Canvas);
    virtual UBOOL PerformInBounds(INT MouseX, INT MouseY);
    virtual UBOOL NativeKeyEvent(BYTE &iKey, BYTE &State, FLOAT Delta);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    TArray<UGUIComponent *> Controls;
    UGUIComponent *FocusedControl;
};

// GUI.GUIPage: 0x2e0 bytes
class UGUIPage : public UGUIMultiComponent {
public:
    virtual void ProcessState(FLOAT DeltaSeconds);
    virtual void Draw(UCanvas *Canvas);
    virtual UBOOL NativeKeyEvent(BYTE &iKey, BYTE &State, FLOAT Delta);

    BITFIELD delegateOnCanClose(BITFIELD bCanceled);

    DECLARE_NATIVE(execPollSleep)

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UMaterial *TexButton;
    FColor BackgroundBlockColor;
    UMaterial *BackgroundBlock;
    UMaterial *OnlineTex;
    INT BackgroundBlockLeft;
    INT BackgroundBlockTop;
    FString ButtonA;
    FString ButtonB;
    FString ButtonY;
    FString ButtonX;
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
    TArray<UGUIComponent *> Timers;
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
    FString TitlePage;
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
    UFont *eventGetFont(INT XRes);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FString KeyName;
    BITFIELD bFixedSize : 1;
    TArray<FName> FontArrayNames;
    TArray<UFont *> FontArrayFonts;
    FName FontPackage;
};

// GUI.GUIStyles: 0xf8 bytes
class UGUIStyles : public UGUI {
public:
    UBOOL delegateOnDraw(UCanvas *Canvas, BYTE State, FLOAT Left, FLOAT Top, FLOAT Width,
        FLOAT Height);
    UBOOL delegateOnDrawText(UCanvas *Canvas, BYTE State, FLOAT Left, FLOAT Top, FLOAT Width,
        FLOAT Height, BYTE Align, const FString &Text);
    void Draw(UCanvas *Canvas, BYTE State, FLOAT Left, FLOAT Top, FLOAT Width, FLOAT Height);
    void DrawText(UCanvas *Canvas, BYTE State, FLOAT Left, FLOAT Top, FLOAT Width, FLOAT Height,
        BYTE Just, const TCHAR *Text);
    void TextSize(UCanvas *Canvas, BYTE State, const TCHAR *Text, INT &XL, INT &YL);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FString KeyName;
    BYTE RStyles[5];
    UMaterial *Images[5];
    BYTE ImgStyle[5];
    FColor FontColors[5];
    FColor ImgColors[5];
    UGUIFont *Fonts[5];
    INT BorderOffsets[4];
    FString FontNames[5];
    BITFIELD CatchCorners : 1;
    BITFIELD CheckTRCButton : 1;
    BITFIELD bRegistered : 1;
    FScriptDelegate __OnDraw__Delegate;
    FScriptDelegate __OnDrawText__Delegate;
};

// GUI.GUIController: 0xe9c bytes
class UGUIController : public UBaseGUIController {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void SetMoveTarget(UGUIComponent *Target, UBOOL bFlag);     // slot 28, name invented

    void PlaySound(USound *Sound);
    void PlayInterfaceSound(BYTE SoundNum);
    UBOOL HasMouseMoved();              // name invented

    // Out of line in retail.
    __declspec(noinline) UGUIFont *eventGetMenuFont(const FString &FontName)
    {
        FGUIController_GetMenuFont_Parms Parms;
        Parms.ReturnValue = 0;
        Parms.FontName = FontName;
        ProcessEvent(FindFunctionChecked(FName(NAME_GetMenuFont), 0), &Parms, 0);
        return Parms.ReturnValue;
    }

    DECLARE_NATIVE(execLANParty_MatchFinished)

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FString serverSaidInvalidCdKey;
    FString portAlreadyUsed1;
    FString portAlreadyUsed2;
    TArray<UGUIPage *> MenuStack;
    UGUIPage *ActivePage;
    TArray<UGUIFont *> FontStack;
    TArray<UGUIStyles *> StyleStack;
    TArray<FName> StyleNames;
    TArray<UMaterial *> MouseCursors;
    TArray<FVector> MouseCursorOffset;
    TArray<UGUIPage *> PersistentStack;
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
    FString GameResolution;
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
    TArray<FString> StateGame;
    INT iLastLobby;
    FString CorruptedMap;
    FString CorruptedLegend;
    FString MissingMap;
    FString ServerFull;
    FString Kicked;
    FString Banned;
    FString NeedPassword;
    FString WrongPassword;
    TArray<FString> NameMode;
    TArray<FString> TextSpy;
    TArray<FString> TextSentry;
    TArray<UMaterial *> ImageMode;
    FString ErrVersionMisMatch;
    FString ErrPunkMisMatch;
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
    FString CreateMatchWantedPassWord;
    FString CreateMatchWantedName;
    FScriptDelegate __OnNeedRawKeyPress__Delegate;
    FScriptDelegate __OnGetMessage__Delegate;
};

// GUI.GUIButton: 0x1b0 bytes
class UGUIButton : public UGUIComponent {
public:
    virtual void Draw(UCanvas *Canvas);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FLOAT CaptionLeft;
    FString Caption;
    BYTE CaptionJustification;
    BITFIELD bHorizontal : 1;
    BITFIELD bGetTextSize : 1;
    BITFIELD bCenter : 1;
    BITFIELD bRight : 1;
    FLOAT TextWidth;
    FLOAT TextHeight;
};

// GUI.GUINumericEdit: 0x1c4 bytes
class UGUINumericEdit : public UGUIMultiComponent {
public:
    virtual void Draw(UCanvas *Canvas);
    virtual INT VirtualSlot43(UCanvas *Canvas);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FString Value;
    BYTE Justified;
    INT MinValue;
    INT MaxValue;
    INT Step;
    BITFIELD bZeroInfinit : 1;
    BITFIELD bNegInfinit : 1;
    BITFIELD bMaxInfinit : 1;
    UmoNumericEdit *MyMoNumericEdit;
};

// GUI.GUIListBase: 0x1d0 bytes
class UGUIListBase : public UGUIComponent {
public:
    // Slot 44: draws one item.
    virtual void DrawItem(UCanvas *Canvas, INT Item, FLOAT X, FLOAT Y, FLOAT Width, FLOAT Height);

    void delegateOnDrawItem(UCanvas *Canvas, INT Item, FLOAT X, FLOAT Y, FLOAT W, FLOAT H,
        UBOOL bSelected);
    void delegateOnAdjustTop(UGUIComponent *Sender);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    BITFIELD bSorted : 1;
    FColor SelectedBKColor;
    UMaterial *SelectedImage;
    INT Top;
    INT Index;
    INT OldIndex;
    INT ItemsPerPage;
    INT ItemHeight;
    INT ItemWidth;
    INT ItemCount;
    BITFIELD bHotTrack : 1;
    BITFIELD bVisibleWhenEmpty : 1;
    BITFIELD bCanUnselect : 1;
    UGUIScrollBarBase *MyScrollBar;
    FScriptDelegate __OnDrawItem__Delegate;
    FScriptDelegate __OnAdjustTop__Delegate;
};

// GUI.GUIVertList: 0x1d0 bytes
class UGUIVertList : public UGUIListBase {
public:
    virtual void Draw(UCanvas *Canvas);
    virtual UBOOL MouseReleased();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

};

struct FGUIList_CompareItem_Parms {
    FGUIListElem ElemA;
    FGUIListElem ElemB;
    INT          ReturnValue;

    __declspec(noinline) ~FGUIList_CompareItem_Parms() {}   // out of line in retail
};

// GUI.GUIList: 0x1ec bytes
class UGUIList : public UGUIVertList {
public:
    virtual void PreDraw(UCanvas *Canvas);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    BYTE TextAlign;
    TArray<FGUIListElem> Elements;
    BITFIELD bInComboBox : 1;
    FScriptDelegate __CompareItem__Delegate;
};

// GUI.GUIListFriends: 0x1f8 bytes
class UGUIListFriends : public UGUIList {
public:
    virtual void DrawItem(UCanvas *Canvas, INT Item, FLOAT X, FLOAT Y, FLOAT Width, FLOAT Height);
    virtual UBOOL MouseReleased();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UTexture *TexOnline;
    UTexture *TexInvited;
    UTexture *TexPlaying;
};

// GUI.GUICircularList: 0x1d8 bytes
class UGUICircularList : public UGUIListBase {
public:
    virtual void Draw(UCanvas *Canvas);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    BITFIELD bCenterInBounds : 1;
    BITFIELD bFillBounds : 1;
    BITFIELD bIgnoreBackClick : 1;
    BITFIELD bAllowSelectEmpty : 1;
    INT FixedItemsPerPage;
};

// GUI.GUIHorzList: 0x1d0 bytes
class UGUIHorzList : public UGUIListBase {
public:
    virtual void Draw(UCanvas *Canvas);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

};

// GUI.GUIPanel: 0x1a8 bytes
class UGUIPanel : public UGUIMultiComponent {
public:
    virtual void Draw(UCanvas *Canvas);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UMaterial *Background;
    BITFIELD bDrawBoundingBox : 1;
};

// GUI.GUITabPanel: 0x1b0 bytes
class UGUITabPanel : public UGUIPanel {
public:
    virtual void PreDraw(UCanvas *Canvas);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    BITFIELD bFillHeight : 1;
    UGUITabButton *MyButton;
};

// GUI.GUITabButton: 0x1b8 bytes
class UGUITabButton : public UGUIButton {
public:
    virtual void Draw(UCanvas *Canvas);
    virtual UBOOL MousePressed(UBOOL IsRepeat);
    virtual UBOOL MouseReleased();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    BITFIELD bForceFlash : 1;
    BITFIELD bActive : 1;
    UGUITabPanel *MyPanel;
};

// GUI.GUITabControl: 0x1d0 bytes
class UGUITabControl : public UGUIMultiComponent {
public:
    virtual void PreDraw(UCanvas *Canvas);
    virtual UBOOL VirtualSlot41();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    BITFIELD bDockPanels : 1;
    TArray<UGUITabButton *> TabStack;
    UGUITabButton *ActiveTab;
    FString BackgroundStyleName;
    UGUIStyles *BackgroundStyle;
    UMaterial *BackgroundImage;
    FLOAT TabHeight;
    BITFIELD bFillSpace : 1;
};

// GUI.GUIComboBox: 0x1c8 bytes
class UGUIComboBox : public UGUIMultiComponent {
public:
    virtual void PreDraw(UCanvas *Canvas);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    INT MaxVisibleItems;
    BITFIELD bListItemsOnly : 1;
    BITFIELD bShowListOnFocus : 1;
    BITFIELD bReadOnly : 1;
    INT Index;
    FString TextStr;
    UGUIList *List;
    UGUIEditBox *Edit;
    UGUIListBox *ListBox;
    UGUIComboButton *DownButton;
};

// GUI.GUISlider: 0x1b8 bytes
class UGUISlider : public UGUIComponent {
public:
    virtual void Draw(UCanvas *Canvas);

    FString delegateOnDrawCaption()
    {
        FGUISlider_OnDrawCaption_Parms Parms;
        ProcessDelegate(FName(NAME_OnDrawCaption), &__OnDrawCaption__Delegate, &Parms, 0);
        return Parms.ReturnValue;
    }

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FLOAT MinValue;
    FLOAT MaxValue;
    FString CaptionStyleName;
    FLOAT Value;
    UGUIStyles *CaptionStyle;
    BITFIELD bIntSlider : 1;
    FScriptDelegate __OnDrawCaption__Delegate;
};

// GUI.GUIMenuOption: 0x1e4 bytes
class UGUIMenuOption : public UGUIMultiComponent {
public:
    virtual void PreDraw(UCanvas *Canvas);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UGUILabel *MyLabel;
    UGUIComponent *MyComponent;
    FName ComponentClassName;
    FString Caption;
    FString LabelFont;
    FColor LabelColor;
    FString LabelStyle;
    BYTE LabelJustification;
    BYTE ComponentJustification;
    FLOAT CaptionWidth;
    FLOAT ComponentWidth;
    BITFIELD bHeightFromComponent : 1;
    BITFIELD bHeightToComponent : 1;
    BITFIELD bFlipped : 1;
    BITFIELD bSquare : 1;
    BITFIELD bVerticalLayout : 1;
    BITFIELD bLabelMultiline : 1;
    BITFIELD bLabelOnBottom : 1;
};

// GUI.GUISplitter: 0x1b8 bytes
class UGUISplitter : public UGUIPanel {
public:
    virtual void PreDraw(UCanvas *Canvas);
    virtual UBOOL MousePressed(UBOOL IsRepeat);
    virtual UBOOL MouseHover();

    void SplitterUpdatePositions();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    BYTE SplitOrientation;
    FLOAT SplitPosition;
    BITFIELD bFixedSplitter : 1;
    BITFIELD bDrawSplitter : 1;
    FLOAT SplitAreaSize;
};

// GUI.GUITitleBar: 0x1a8 bytes
class UGUITitleBar : public UGUIComponent {
public:
    virtual void PreDraw(UCanvas *Canvas);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FString Caption;
    BYTE Justification;
    BITFIELD bDockTop : 1;
    BITFIELD bUseTextHeight : 1;
    UMaterial *Effect;
};

// GUI.moImageListMap: 0x1f0 bytes
class UmoImageListMap : public UGUIMenuOption {
public:
    virtual void PreDraw(UCanvas *Canvas);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FColor SelectedColor;
    FColor UnSelectedColor;
    UObject *MapSetting;
};

// Engine.Viewport, as far as the GUI reads it
class UViewport : public UPlayer {
public:
    BYTE unk_68[0xa0 - 0x68];
    INT  SizeX, SizeY;
};

// Engine.Client, as far as the GUI reads it
class UClient : public UObject {
public:
    BYTE                unk_28[0x4];
    TArray<UViewport *> Viewports;
};

// Engine.InteractionMaster, as far as the GUI reads it
class UInteractionMaster : public UInteractions {
public:
    UClient *Client;
};

// Fails to compile when a class does not have the size its package records.
#define GUI_SIZE(Class, Size) typedef char SizeOf_##Class[sizeof(Class) == Size ? 1 : -1];
GUI_SIZE(UPlayer, 0x68)
GUI_SIZE(UCanvas, 0x80)
GUI_SIZE(UInteractions, 0x28)
GUI_SIZE(UInteraction, 0x34)
GUI_SIZE(UBaseGUIController, 0xc50)
GUI_SIZE(UGUI, 0x2c)
GUI_SIZE(UGUIComponent, 0x190)
GUI_SIZE(UGUIMultiComponent, 0x1a0)
GUI_SIZE(UGUIPage, 0x2e0)
GUI_SIZE(UGUIFont, 0x58)
GUI_SIZE(UGUIStyles, 0xf8)
GUI_SIZE(UGUIController, 0xe9c)
GUI_SIZE(UGUIButton, 0x1b0)
GUI_SIZE(UGUINumericEdit, 0x1c4)
GUI_SIZE(UGUIListBase, 0x1d0)
GUI_SIZE(UGUIVertList, 0x1d0)
GUI_SIZE(UGUIList, 0x1ec)
GUI_SIZE(UGUIListFriends, 0x1f8)
GUI_SIZE(UGUICircularList, 0x1d8)
GUI_SIZE(UGUIHorzList, 0x1d0)
GUI_SIZE(UGUIPanel, 0x1a8)
GUI_SIZE(UGUITabPanel, 0x1b0)
GUI_SIZE(UGUITabButton, 0x1b8)
GUI_SIZE(UGUITabControl, 0x1d0)
GUI_SIZE(UGUIComboBox, 0x1c8)
GUI_SIZE(UGUISlider, 0x1b8)
GUI_SIZE(UGUIMenuOption, 0x1e4)
GUI_SIZE(UGUISplitter, 0x1b8)
GUI_SIZE(UGUITitleBar, 0x1a8)
GUI_SIZE(UmoImageListMap, 0x1f0)
#undef GUI_SIZE

#endif // VERSUS_GUI_CONTROL_LAYOUT_H
