// versus_gui_scroll_text_layout.h -- the classes behind the scrolling text of the GUI
//
// The part of the GUI package that UGUIScrollText::PreDraw needs. Member names, types and offsets
// are those the retail script packages record for each class; class sizes are checked at the end.
// The destructor of FGUIListElem and eventAlignThumb are open to expansion here, as that function
// expands both; versus_gui_script_layout.h keeps them out of line. Never include both.
#ifndef VERSUS_GUI_SCROLL_TEXT_LAYOUT_H
#define VERSUS_GUI_SCROLL_TEXT_LAYOUT_H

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
    virtual void VirtualSlot15();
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

class UCanvas;
class UFont;
class UGUIComponent;
class UGUIController;
class UGUIFont;
class UGUILabel;
class UGUIList;
class UGUIListBase;
class UGUIScrollBarBase;
class UGUIScrollText;
class UGUIStyles;
class UMaterial;
class UViewport;

struct FGUIListElem {
    FString Item;
    UObject *ExtraData;
    FString ExtraStrData;

    ~FGUIListElem() {}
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

// GUI.GUI: 0x2c bytes
class UGUI : public UObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UGUIController *Controller;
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
    virtual void VirtualSlot43();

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

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    TArray<UGUIComponent *> Controls;
    UGUIComponent *FocusedControl;
};

// GUI.GUIFont: 0x58 bytes
class UGUIFont : public UGUI {
public:
    __declspec(noinline) UFont *eventGetFont(INT XRes);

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

// GUI.GUIScrollBarBase: 0x1a4 bytes
class UGUIScrollBarBase : public UGUIMultiComponent {
public:
    void eventAlignThumb() { ProcessEvent(FindFunctionChecked(FName(0xcf6c), 0), 0, 0); }

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UGUIListBase *MyList;
};

// GUI.GUIScrollText: 0x244 bytes
class UGUIScrollText : public UGUIList {
public:
    virtual void PreDraw(UCanvas *Canvas);
    virtual void Draw(UCanvas *Canvas);
    virtual void DrawItem(UCanvas *Canvas, INT Item, FLOAT X, FLOAT Y, FLOAT Width, FLOAT Height);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FString Content;
    FString Separator;
    INT VisibleLines;
    INT VisibleChars;
    INT oldWidth;
    BYTE ScrollState;
    BITFIELD bNewContent : 1;
    BITFIELD bStopped : 1;
    INT MaxHistory;
    FString NewText;
    BITFIELD bRepeat : 1;
    BITFIELD bNoTeletype : 1;
    FLOAT InitialDelay;
    FLOAT CharDelay;
    FLOAT EOLDelay;
    FLOAT RepeatDelay;
    FScriptDelegate __OnEndOfLine__Delegate;
};

// Fails to compile when a class does not have the size its package records.
#define GUI_SIZE(Class, Size) typedef char SizeOf_##Class[sizeof(Class) == Size ? 1 : -1];
GUI_SIZE(UCanvas, 0x80)
GUI_SIZE(UGUI, 0x2c)
GUI_SIZE(UGUIComponent, 0x190)
GUI_SIZE(UGUIMultiComponent, 0x1a0)
GUI_SIZE(UGUIFont, 0x58)
GUI_SIZE(UGUIStyles, 0xf8)
GUI_SIZE(UGUIListBase, 0x1d0)
GUI_SIZE(UGUIVertList, 0x1d0)
GUI_SIZE(UGUIList, 0x1ec)
GUI_SIZE(UGUIScrollBarBase, 0x1a4)
GUI_SIZE(UGUIScrollText, 0x244)
#undef GUI_SIZE

#endif // VERSUS_GUI_SCROLL_TEXT_LAYOUT_H
