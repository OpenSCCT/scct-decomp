// scroll_text_layout.h -- the classes behind the scrolling text of the GUI
//
// The part of the GUI package that UGUIScrollText::PreDraw needs. Member names, types and offsets
// are those the retail script packages record for each class; class sizes are checked at the end.
// The destructor of FGUIListElem and eventAlignThumb are open to expansion here, as that function
// expands both; gui/script_layout.h keeps them out of line. Never include both.
#ifndef VERSUS_GUI_SCROLL_TEXT_LAYOUT_H
#define VERSUS_GUI_SCROLL_TEXT_LAYOUT_H

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/name.h"
#include "../object/property_globals.h"
#include "../math/core_math.h"
#include "../object/field.h"
#include "../core/containers.h"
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

template<class T> TArray<T>::~TArray() { Remove(0, ArrayNum); }

template<class T> void TArray<T>::Remove(INT Index, INT Count)
{
    for (INT i = Index; i < Index + Count; i++)
        (&(*this)(i))->~T();
    FArray::Remove(Index, Count, sizeof(T));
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
class UGUIController;
class UGUILabel;
class UMaterial;
class UViewport;

#include "../canvas/canvas.h"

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
