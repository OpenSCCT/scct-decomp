// script_layout.h -- the classes of the GUI package, complete
//
// Member names, types and offsets are those the retail script packages record for each class;
// class sizes are checked at the end. A virtual function is named only where it is identified,
// otherwise by its slot. The header stands alone: never include unreal_object.h or
// gui/gui_classes.h beside it.
#ifndef VERSUS_GUI_SCRIPT_LAYOUT_H
#define VERSUS_GUI_SCRIPT_LAYOUT_H

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/name.h"
#include "../object/property_globals.h"
#include "../math/core_math.h"
#include "../object/field.h"
#include "../core/containers.h"
#include "multi_column_sort_data.h"
#include "../core/array_insert.h"
#include "../materials/material.h"
#include "gui_controls.h"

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

class UClass;
class UFunction;
class UProperty;
class FArchive;
struct FFrame;
struct FStateFrame;

#define RESULT_DECL void *const Result
#define DECLARE_NATIVE(Name) void Name(FFrame &Stack, RESULT_DECL);

typedef void (UObject::*Native)(FFrame &Stack, RESULT_DECL);
extern Native GNatives[];       // indexed by bytecode token

// What the last variable expression addressed.

template<class T> inline T Min(const T A, const T B) { return A <= B ? A : B; }
template<class T> inline T Max(const T A, const T B) { return A >= B ? A : B; }
template<class T> inline T Clamp(const T Value, const T Low, const T High)
{
    return Value < Low ? Low : Value < High ? Value : High;
}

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

// Engine.Texture, as far as the GUI uses it
class UTexture : public UMaterial {
};

class APlayerController;
class UCanvas;
class UFont;
class UGUIComboButton;
class UInteractionMaster;
class UPlayer;
class USound;
class UTexture;
class UViewport;
class UmoNumericEdit;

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

#include "../canvas/canvas.h"

// GUI.Browser_Keys: 0x1178 bytes

// Engine.Viewport, as far as the GUI reads it
class UViewport : public UPlayer {
public:
    BYTE unk_68[0xa0 - 0x68];
    INT  SizeX, SizeY;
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
GUI_SIZE(UGUIImage, 0x1ac)
GUI_SIZE(UGUILabel, 0x1c4)
GUI_SIZE(UGUILabelPad, 0x1c8)
GUI_SIZE(UGUIButton, 0x1b0)
GUI_SIZE(UGUIGFXButton, 0x1cc)
GUI_SIZE(UGUISpinnerButton, 0x1d0)
GUI_SIZE(UGUICheckBox, 0x1b4)
GUI_SIZE(UGUIEditBox, 0x208)
GUI_SIZE(UGUINumericEdit, 0x1c4)
GUI_SIZE(UGUIListBase, 0x1d0)
GUI_SIZE(UGUIVertList, 0x1d0)
GUI_SIZE(UGUIList, 0x1ec)
GUI_SIZE(UGUIListFriends, 0x1f8)
GUI_SIZE(UGUIMultiColumnList, 0x27c)
GUI_SIZE(UGUIMultiColumnListHeader, 0x19c)
GUI_SIZE(UGUIScrollBarBase, 0x1a4)
GUI_SIZE(UGUIVertScrollBar, 0x1b0)
GUI_SIZE(UGUIHorzScrollBar, 0x1ac)
GUI_SIZE(UGUIListBoxBase, 0x1a8)
GUI_SIZE(UGUIListBox, 0x1ac)
GUI_SIZE(UGUIMultiColumnListBox, 0x1b0)
GUI_SIZE(UGUICircularList, 0x1d8)
GUI_SIZE(UGUIHorzList, 0x1d0)
GUI_SIZE(UGUIPanel, 0x1a8)
GUI_SIZE(UGUITabPanel, 0x1b0)
GUI_SIZE(UGUITabButton, 0x1b8)
GUI_SIZE(UGUITabControl, 0x1d0)
GUI_SIZE(UGUIScrollText, 0x244)
GUI_SIZE(UGUIScrollTextBox, 0x1c4)
GUI_SIZE(UGUIMultiPageLabel, 0x1cc)
GUI_SIZE(UGUIMultiPageLabelBox, 0x1ac)
GUI_SIZE(UGUIVertScrollBarLabel, 0x1b4)
GUI_SIZE(UGUIChatBox, 0x1f0)
GUI_SIZE(UGUIComboBox, 0x1c8)
GUI_SIZE(UGUISlider, 0x1b8)
GUI_SIZE(UGUIMenuOption, 0x1e4)
GUI_SIZE(UmoEditBox, 0x1ec)
GUI_SIZE(UmoListEditBox, 0x200)
GUI_SIZE(UmoListEditBox_GameMode, 0x200)
GUI_SIZE(UGUIPageWaitLaunch, 0x2f0)
GUI_SIZE(UStrategicMap, 0x31c)
GUI_SIZE(UBrowser_Keys, 0x1178)
#undef GUI_SIZE

#endif // VERSUS_GUI_SCRIPT_LAYOUT_H
