// core_token_natives.h -- what the bytecode token natives of Core.Object read
//
// Shared by the versus_core_token_*.cpp files. The layouts are the
// ones the natives' own bytes show; members no native reads are named by offset.
#ifndef VERSUS_SCRIPT_CORE_TOKEN_NATIVES_H
#define VERSUS_SCRIPT_CORE_TOKEN_NATIVES_H

#include "../build.h"
#include "../../unreal_types.h"
#include "../object/field_hash.h"
#include "../core/name.h"
#include "../core/core_globals.h"
#include "../object/class_flags.h"
#include "../object/property_globals.h"
#include "../object/field.h"
#include "../core/containers.h"
#include "../core/string_compare.h"
#include "frame.h"
#include "../object/property_types.h"
#include "../object/uclass.h"
#include "../object/struct_is_child_of.h"

class UFunction;


// What the last variable expression addressed.

extern DWORD GRuntimeUCFlags;       // name invented
enum { RUC_ArrayLengthSet = 1 };    // the variable is the length of a dynamic array

extern "C" __declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *A, const TCHAR *B);
inline INT appStricmp(const TCHAR *A, const TCHAR *B) { return _wcsicmp(A, B); }

#include "../core/name_table.h"
#include "../core/output_device.h"

extern UObject *GObjTransientPkg;           // the package of objects that are never saved

// The bytecode of a function or state: UClass's constructor clears a pointer and a count here.
struct FScriptCode {        // name invented
    BYTE *Data;
    INT   Count;

    BYTE &operator()(INT Index) { return Data[Index]; }
};

inline UBOOL UObject::IsA(UClass *Base) const
{
    if (!Base)
        return 1;
    for (const UClass *Test = Class; Test; Test = Test->GetSuperClass())
        if (Test == Base)
            return 1;
    return 0;
}

template <class T> inline T *Cast(UObject *Object)
{
    return Object && Object->IsA(&T::PrivateStaticClass) ? (T *)Object : 0;
}

UObject *__stdcall FindFieldInHash(UState *Struct, FFieldHash *Hash, FName InName);

#pragma pack(push, 4)
#pragma pack(pop)

// Finds a field in the object's state, then in its class.
inline UObject *UObject::FindObjectField(FName InName, UBOOL bGlobal)
{
    if (StateFrame && StateFrame->StateNode && !bGlobal) {
        UObject *Found = FindFieldInHash(StateFrame->StateNode, &StateFrame->StateNode->FieldHash,
                                         InName);
        if (Found)
            return Found;
    }
    return FindFieldInHash(Class, &Class->FieldHash, InName);
}

inline UFunction *CastFunction(UObject *Found)
{
    return Found && (Found->Class->ClassFlags & CLASS_IsAUFunction) ? (UFunction *)Found : 0;
}

// Finds a function in the object's state, then in its class.
inline UFunction *UObject::FindFunction(FName InName, UBOOL bGlobal)
{
    if (!GIsScriptable)
        return 0;
    return CastFunction(FindObjectField(InName, bGlobal));
}

template <class T> inline T Clamp(const T X, const T Min, const T Max)
{
    return X < Min ? Min : X < Max ? X : Max;
}

// Parameter readers of a script native.
#define P_GET_INT(Var) INT Var = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_OBJECT(Class, Var) Class *Var = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_OBJECT_OPTX(Class, Var, Default) \
    Class *Var = Default; Stack.Step(Stack.Object, &Var)
#define P_GET_NAME(Var) FName Var = NAME_None; Stack.Step(Stack.Object, &Var)
#define P_FINISH Stack.Code++

// Scaffolding for the link, not part of any unit: the natives are reached through GNatives, whose
// address escapes.
void Escape(void *);

#endif // VERSUS_CORE_TOKEN_NATIVES_H
