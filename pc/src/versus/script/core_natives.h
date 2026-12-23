// core_natives.h -- the script natives of Core.Object and what they read
//
// Shared by the versus_core_natives_*.cpp files. The layouts are the ones the natives' own bytes
// show; members no native reads are named by offset.
#ifndef VERSUS_SCRIPT_CORE_NATIVES_H
#define VERSUS_SCRIPT_CORE_NATIVES_H

#include "../build.h"
#include "../../unreal_types.h"
#include "../object/field_hash.h"
#include "../core/core_globals.h"
#include "../core/localize_globals.h"
#include "../classes/object_globals.h"
#include "../core/name.h"
#include "../object/class_flags.h"
#include "../object/property_globals.h"
#include "../object/field.h"

class UClass;
class UFunction;
class UProperty;
struct FFrame;
struct FStateFrame;

#define RESULT_DECL void *const Result
#define DECLARE_NATIVE(Name) void Name(FFrame &Stack, RESULT_DECL);

typedef unsigned __int64 QWORD;

typedef void (UObject::*Native)(FFrame &Stack, RESULT_DECL);
extern Native GNatives[];       // indexed by bytecode token

// What the last variable expression addressed.

ANSICHAR *appToAnsi(const TCHAR *Text, ANSICHAR *Buffer = 0);
TCHAR *appFromAnsi(const ANSICHAR *Text, TCHAR *Buffer = 0);

extern "C" __declspec(dllimport) int __cdecl _wtoi(const TCHAR *Text);
extern "C" __declspec(dllimport) double __cdecl atof(const char *Text);
extern "C" __declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *A, const TCHAR *B);
extern "C" __declspec(dllimport) TCHAR *__cdecl wcsstr(const TCHAR *Text, const TCHAR *Find);

inline INT appAtoi(const TCHAR *Text) { return _wtoi(Text); }
inline FLOAT appAtof(const TCHAR *Text) { return (FLOAT)atof(appToAnsi(Text)); }
inline INT appStricmp(const TCHAR *A, const TCHAR *B) { return _wcsicmp(A, B); }
inline const TCHAR *appStrstr(const TCHAR *Text, const TCHAR *Find) { return wcsstr(Text, Find); }

template <class T> inline T Abs(const T A) { return A >= (T)0 ? A : -A; }
template <class T> inline T Clamp(const T X, const T Min, const T Max)
{
    return X < Min ? Min : X < Max ? X : Max;
}
template <class T> inline T Min(const T A, const T B) { return A <= B ? A : B; }

// The untyped storage of every dynamic array.
class FArray {
public:
    void *Data;
    INT   ArrayNum;
    INT   ArrayMax;

    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    INT Add(INT Count, INT ElementSize);
    INT AddZeroed(INT ElementSize, INT Count);
    void Remove(INT Index, INT Count, INT ElementSize);
};

template <class T> class TArray : public FArray {
public:
    T &operator()(INT Index) { return ((T *)Data)[Index]; }
    const T &operator()(INT Index) const { return ((T *)Data)[Index]; }
    INT Num() const { return ArrayNum; }
};

#include "../core/name_table.h"
#include "../core/output_device.h"
#include "../math/core_math.h"


// A dynamic string: an array of TCHAR that includes the terminating zero.
class FString : public FArray {
public:
    FString() {}
    FString(const FString &Other);
    FString(const TCHAR *Text);
    FString(INT Count, const TCHAR *Text);
    ~FString();
    FString &operator=(const FString &Other);
    FString &operator=(const TCHAR *Other);
    FString &operator+=(const TCHAR *Text);
    FString operator+(const TCHAR *Text) const;
    FString operator+(const FString &Other) const;
    UBOOL operator!=(const FString &Other) const;
    FString Mid(INT Start, INT Count) const;
    INT InStr(const TCHAR *Text, UBOOL bRight = 0) const;
    const TCHAR *operator*() const { return ArrayNum ? (const TCHAR *)Data : L""; }
    INT Len() const { return ArrayNum ? ArrayNum - 1 : 0; }
    static FString __cdecl Printf(const TCHAR *Format, ...);
};

FVector VRand();

void ASMTransformVector(const FCoords &Coords, const FVector &InVector, FVector &OutVector);

inline FVector FVector::TransformVectorBy(const FCoords &Coords) const
{
    FVector Temp;
    ASMTransformVector(Coords, *this, Temp);
    return Temp;
}

// A script delegate: a function name and the object it is called on.
struct FScriptDelegate {
    UObject *Object;
    FName    FunctionName;
};

class UStruct;

extern BYTE  GLetScratch[];     // what an assignment through None writes to; name invented
extern DWORD GRuntimeUCFlags;   // name invented
enum { RUC_ArrayLengthSet = 1 };    // the variable is the length of a dynamic array

class UStruct : public UField {
public:
    virtual UStruct *GetInheritanceSuper();
UField    *Children;        // +0x30
    INT        PropertiesSize;  // +0x34: bytes of one instance
    BYTE       unk_38[0x30];
    QWORD      ProbeMask;       // +0x68: probe functions the state or class implements
    QWORD      IgnoreMask;      // +0x70: probe functions the state lets through
    BYTE       unk_78[0x8];
    FFieldHash FieldHash;       // +0x80

    UBOOL StructCompare(const void *A, const void *B);
};

UProperty *FindObjectProperty(UStruct *Struct, const TCHAR *Name);  // name invented
UObject *__stdcall FindFieldInHash(UStruct *Struct, FFieldHash *Hash, FName InName);

class UProperty : public UField {
public:
    virtual UStruct *GetInheritanceSuper();
virtual void VirtualSlot28();
    virtual UBOOL Identical(const void *A, const void *B);                      // +0x74
    virtual void VirtualSlot30(); virtual void VirtualSlot31(); virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual UBOOL ExportText(INT Index, TCHAR *Text, BYTE *Data, BYTE *DefaultData,
                             INT PortFlags);                                    // +0x88
    virtual void CopySingleValue(void *Dest, void *Src, UObject *Owner = 0);    // +0x8c
    virtual void CopyCompleteValue(void *Dest, void *Src, UObject *Owner = 0);  // +0x90
    virtual void DestroyValue(void *Dest);                                      // +0x94

    short ArrayDim;             // +0x30: elements of a fixed array
    short ElementSize;          // +0x32: bytes of one element
    BYTE  unk_34[0x8];
    INT   Offset;               // +0x3c: of the value in its owner
    BYTE  unk_40[0x18];
};

class UBoolProperty : public UProperty {
public:
    DWORD BitMask;              // +0x58: the property's bit in its word
};

class UArrayProperty : public UProperty {
public:
    UProperty *Inner;           // +0x58: the element's property
};

class UClass : public UStruct {
public:
    virtual UStruct *GetInheritanceSuper();
DWORD  ClassFlags;          // +0x88
    BYTE   unk_8c[0x20];
    FArray Defaults;            // +0xac: the default property values
};

// The state of one executing script function.
struct FFrame : public FOutputDevice {
    void    *Node;              // the function or state being executed
    UObject *Object;            // the object it executes on
    BYTE    *Code;              // next bytecode to read

    // Executes one bytecode expression and stores its value in Result.
    void Step(UObject *Context, RESULT_DECL)
    {
        INT B = *Code++;
        (Context->*GNatives[B])(*this, Result);
    }
    INT ReadInt()
    {
        INT Value = *(INT *)Code;
        Code += sizeof(INT);
        return Value;
    }
    INT ReadWord()
    {
        INT Value = *(_WORD *)Code;
        Code += sizeof(_WORD);
        return Value;
    }
    FName ReadName()
    {
        FName Value = *(FName *)Code;
        Code += sizeof(FName);
        return Value;
    }
    UObject *ReadObject()
    {
        UObject *Value = *(UObject **)Code;
        Code += sizeof(INT);
        return Value;
    }
};

#pragma pack(push, 4)
// The frame of an object that runs state code.
struct FStateFrame : public FFrame {
    BYTE    *Locals;
    BYTE     unk_14[0x4];
    UStruct *StateNode;         // +0x18: the state the object is in
    QWORD    ProbeMask;         // +0x1c
};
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

// Parameter readers of a script native. P_FINISH steps over the end-of-parameters token.
#define P_GET_UBOOL(Var) UBOOL Var = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_BYTE(Var) BYTE Var = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_INT(Var) INT Var = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_FLOAT(Var) FLOAT Var = 0.0f; Stack.Step(Stack.Object, &Var)
#define P_GET_OBJECT(Class, Var) Class *Var = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_NAME(Var) FName Var; Var.Index = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_STR(Var) FString Var; Stack.Step(Stack.Object, &Var)
#define P_GET_VECTOR(Var) FVector Var; Stack.Step(Stack.Object, &Var)
#define P_GET_ROTATOR(Var) FRotator Var; Stack.Step(Stack.Object, &Var)
#define P_GET_STRUCT(Type, Var) Type Var; Stack.Step(Stack.Object, &Var)

// An out parameter: Var points at the script variable, or at a local when the expression was not
// a variable. The variable's owner hears that a network client may need the new value.
#define P_GET_REF(Type, Var) \
    GPropAddr = 0; Stack.Step(Stack.Object, &Var##T); \
    if (GPropObject) GPropObject->NetDirty(GProperty); \
    Type *Var = GPropAddr ? (Type *)GPropAddr : &Var##T
#define P_GET_BYTE_REF(Var) BYTE Var##T = 0; P_GET_REF(BYTE, Var)
#define P_GET_INT_REF(Var) INT Var##T = 0; P_GET_REF(INT, Var)
#define P_GET_FLOAT_REF(Var) FLOAT Var##T = 0.0f; P_GET_REF(FLOAT, Var)
#define P_GET_STRUCT_REF(Type, Var) Type Var##T; P_GET_REF(Type, Var)

#define P_FINISH Stack.Code++

// Scaffolding for the link, not part of any unit: the natives are reached through GNatives, whose
// address escapes. Whether the property globals' addresses escape too differs between retail's
// object files, which shows in where the stores to them stand.
void Escape(void *);

#endif // VERSUS_CORE_NATIVES_H
