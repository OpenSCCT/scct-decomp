// gui_controller_layout.h -- the GUI controller and the classes it works on
//
// Member names, types and offsets are those the retail script packages record for each class.
// gui/script_layout.h declares the same package for the controls; this header has the
// controller's own virtual functions and the engine objects behind its viewport. Never include
// both, or unreal_object.h beside either.
#ifndef VERSUS_GUI_GUI_CONTROLLER_LAYOUT_H
#define VERSUS_GUI_GUI_CONTROLLER_LAYOUT_H

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/name.h"
#include "../object/property_globals.h"
#include "../math/core_math.h"
#include "../object/field.h"
#include "../core/containers.h"
#include "multi_column_sort_data.h"
#include "../core/array_insert.h"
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

#include "../core/name_table.h"
#include "../materials/material.h"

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
class UGUIButton;
class UGUIComboButton;
class UGUIEditBox;
class UGUIImage;
class UGUILabel;
class UGUIListBox;
class UGUIMultiColumnList;
class UGUIMultiColumnListHeader;
class UGUIMultiPageLabel;
class UGUIScrollBarBase;
class UGUIScrollText;
class UGUITabButton;
class UGUITabPanel;
class UGUIVertScrollBar;
class UGUIVertScrollBarLabel;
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

// The window the game draws into. Members past Engine.Player's are native: the names of the two
// scales are invented.
class UViewport : public UPlayer {
public:
    BYTE  unk_68[0xa0 - 0x68];
    INT   SizeX;
    INT   SizeY;
    BYTE  unk_a8[0xb0 - 0xa8];
    FLOAT ScaleX;
    FLOAT ScaleY;
};

class UClient : public UObject {
public:
    BYTE                 unk_28[0x2c - 0x28];
    TArray<UViewport *>  Viewports;
};

#include "../canvas/canvas.h"

#endif
