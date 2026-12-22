// versus_core_natives.h -- the script natives of Core.Object and what they read
//
// Shared by the versus_core_natives_*.cpp files. The layouts are the ones the natives' own bytes
// show; members no native reads are named by offset.
#ifndef VERSUS_CORE_NATIVES_H
#define VERSUS_CORE_NATIVES_H

#include "versus_build.h"
#include "unreal_types.h"

class UObject;
class UClass;
class UFunction;
class UProperty;
struct FFrame;
struct FStateFrame;
struct FFieldHash;

#define RESULT_DECL void *const Result
#define DECLARE_NATIVE(Name) void Name(FFrame &Stack, RESULT_DECL);

typedef unsigned __int64 QWORD;

typedef void (UObject::*Native)(FFrame &Stack, RESULT_DECL);
extern Native GNatives[];       // indexed by bytecode token

// What the last variable expression addressed.
extern BYTE      *GPropAddr;
extern UObject   *GPropObject;
extern UProperty *GProperty;


ANSICHAR *appToAnsi(const TCHAR *Text, ANSICHAR *Buffer = 0);
TCHAR *appFromAnsi(const ANSICHAR *Text, TCHAR *Buffer = 0);

extern TCHAR GTrue[];           // localized "True"
extern TCHAR GFalse[];          // localized "False"

extern "C" __declspec(dllimport) int __cdecl _wtoi(const TCHAR *Text);
extern "C" __declspec(dllimport) double __cdecl atof(const char *Text);
extern "C" __declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *A, const TCHAR *B);
extern "C" __declspec(dllimport) TCHAR *__cdecl wcsstr(const TCHAR *Text, const TCHAR *Find);

inline INT appAtoi(const TCHAR *Text) { return _wtoi(Text); }
inline FLOAT appAtof(const TCHAR *Text) { return (FLOAT)atof(appToAnsi(Text)); }
inline INT appStricmp(const TCHAR *A, const TCHAR *B) { return _wcsicmp(A, B); }
inline const TCHAR *appStrstr(const TCHAR *Text, const TCHAR *Find) { return wcsstr(Text, Find); }

// One entry of the global name table; each is allocated to fit its text.
struct FNameEntry {
    INT   Index;
    DWORD Flags;
    BYTE  unk_8[0x4];
    TCHAR Name[1];
};

class FName;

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

extern TArray<FNameEntry *> FName_Names;    // the global name table

// Names the natives test for, by their index in the name table.
enum EName {
    NAME_None     = 0,
    NAME_Begin    = 100,        // the label a state starts at; name inferred from its use
    NAME_ProbeMin = 300,
    NAME_ProbeMax = 364,
    NAME_ScriptWarning = 569,   // the log types of the interpreter's messages; names inferred
    NAME_Critical = 589,
    NAME_Auto     = 690         // name inferred: GotoState accepts it without a message
};

// An index into the global name table.
class FName {
public:
    INT Index;

    FName() {}
    FName(EName N) : Index(N) {}
    INT GetIndex() const { return Index; }
    const TCHAR *operator*() const { return FName_Names(Index)->Name; }
    UBOOL operator==(const FName &Other) const { return Index == Other.Index; }
    UBOOL operator!=(const FName &Other) const { return Index != Other.Index; }
};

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
    FString Mid(INT Start, INT Count) const;
    INT InStr(const TCHAR *Text, UBOOL bRight = 0) const;
    const TCHAR *operator*() const { return ArrayNum ? (const TCHAR *)Data : L""; }
    INT Len() const { return ArrayNum ? ArrayNum - 1 : 0; }
    static FString __cdecl Printf(const TCHAR *Format, ...);
};

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
    UBOOL operator!=(const FVector &V) const { return X != V.X || Y != V.Y || Z != V.Z; }
    FVector operator+=(const FVector &V)
    {
        X += V.X;
        Y += V.Y;
        Z += V.Z;
        return *this;
    }
    FVector operator-=(const FVector &V)
    {
        X -= V.X;
        Y -= V.Y;
        Z -= V.Z;
        return *this;
    }
    FVector operator*=(const FVector &V)
    {
        X *= V.X;
        Y *= V.Y;
        Z *= V.Z;
        return *this;
    }
    FVector operator/=(FLOAT Scale)
    {
        FLOAT RScale = 1.0f / Scale;
        X *= RScale;
        Y *= RScale;
        Z *= RScale;
        return *this;
    }
    FVector SafeNormal() const;
    inline FVector TransformVectorBy(const struct FCoords &Coords) const;
};

FVector VRand();

// Angles in units of 1/65536 of a turn.
struct FRotator {
    INT Pitch, Yaw, Roll;

    FRotator() {}
    FRotator(INT InPitch, INT InYaw, INT InRoll) : Pitch(InPitch), Yaw(InYaw), Roll(InRoll) {}
    FRotator operator+=(const FRotator &R)
    {
        Pitch += R.Pitch;
        Yaw += R.Yaw;
        Roll += R.Roll;
        return *this;
    }
    FRotator operator-=(const FRotator &R)
    {
        Pitch -= R.Pitch;
        Yaw -= R.Yaw;
        Roll -= R.Roll;
        return *this;
    }
    FRotator operator*=(FLOAT Scale)
    {
        Pitch = (INT)(Pitch * Scale);
        Yaw = (INT)(Yaw * Scale);
        Roll = (INT)(Roll * Scale);
        return *this;
    }
    FRotator operator/=(FLOAT Scale)
    {
        FLOAT RScale = 1.0f / Scale;
        Pitch = (INT)(Pitch * RScale);
        Yaw = (INT)(Yaw * RScale);
        Roll = (INT)(Roll * RScale);
        return *this;
    }
};

struct FCoords {
    FVector Origin;
    FVector XAxis;
    FVector YAxis;
    FVector ZAxis;

    FCoords() {}
    FCoords(const FVector &InOrigin, const FVector &InX, const FVector &InY, const FVector &InZ)
        : Origin(InOrigin), XAxis(InX), YAxis(InY), ZAxis(InZ) {}
    FCoords &operator*=(const FCoords &Other);
    FCoords &operator*=(const FRotator &Rot);
    FCoords &operator/=(const FRotator &Rot);
    FCoords operator*(const FRotator &Rot) const;
    FCoords operator/(const FRotator &Rot) const;
    FRotator OrthoRotation() const;
};

void ASMTransformVector(const FCoords &Coords, const FVector &InVector, FVector &OutVector);

inline FVector FVector::TransformVectorBy(const FCoords &Coords) const
{
    FVector Temp;
    ASMTransformVector(Coords, *this, Temp);
    return Temp;
}

struct FQuat {
    FLOAT X, Y, Z, W;

    FQuat() {}
    FQuat(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW) : X(InX), Y(InY), Z(InZ), W(InW) {}
    FQuat operator*(const FQuat &Q) const;
    FVector RotateVector(FVector V) const;
};

struct FGlobalMath {
    FCoords UnitCoords;

    void SinCos(INT Angle, FLOAT *OutSin, FLOAT *OutCos);
};

extern FGlobalMath GMath;
extern const FVector &GMath_Zero;           // the zero vector

// A script delegate: a function name and the object it is called on.
struct FScriptDelegate {
    UObject *Object;
    FName    FunctionName;
};

// The root of the object classes: 0x28 bytes, 22 virtual functions.
class UObject {
public:
    virtual void VirtualSlot00(); virtual void VirtualSlot01(); virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void ProcessEvent(UFunction *Function, void *Parms, void *Result);  // +0x10
    virtual void ProcessDelegate(FName DelegateName, FScriptDelegate *Delegate, void *Parms,
                                 void *Result);     // +0x14
    virtual void VirtualSlot06(); virtual void VirtualSlot07(); virtual void VirtualSlot08();
    virtual void VirtualSlot09(); virtual void VirtualSlot10();
    virtual UBOOL IsPendingKill();                  // +0x2c, name invented
    virtual INT GotoState(FName State);             // +0x30
    virtual UBOOL GotoLabel(FName Label);           // +0x34
    virtual void VirtualSlot14(); virtual void VirtualSlot15(); virtual void VirtualSlot16();
    virtual void CallFunction(FFrame &Stack, RESULT_DECL, UFunction *Function); // +0x44
    virtual void VirtualSlot18(); virtual void VirtualSlot19(); virtual void VirtualSlot20();
    virtual void NetDirty(UProperty *Property);     // +0x54

    BYTE         unk_4[0x8];
    FStateFrame *StateFrame;                        // +0x0c: set while the object runs state code
    BYTE         unk_10[0xc];
    DWORD        ObjectFlags;                       // +0x1c
    FName        Name;                              // +0x20
    UClass      *Class;                             // +0x24

    FName GetFName() const { return Name; }
    UObject *FindObjectField(FName InName, UBOOL bGlobal = 0);
    UFunction *FindFunction(FName InName, UBOOL bGlobal = 0);
    static void CollectGarbage(DWORD KeepFlags);
    void __stdcall SaveConfig(DWORD Flags, const TCHAR *Filename, UBOOL bUnknown);

    const TCHAR *GetPathName(UObject *StopOuter = 0, TCHAR *Text = 0) const;

    DECLARE_NATIVE(execInstanceVariable)
    DECLARE_NATIVE(execDefaultVariable)
    DECLARE_NATIVE(execLetBool)
    DECLARE_NATIVE(execDelegateProperty)
    DECLARE_NATIVE(execLetDelegate)
    DECLARE_NATIVE(execStringConst)
    DECLARE_NATIVE(execByteToString)
    DECLARE_NATIVE(execIntToByte)
    DECLARE_NATIVE(execIntToFloat)
    DECLARE_NATIVE(execIntToString)
    DECLARE_NATIVE(execBoolToByte)
    DECLARE_NATIVE(execBoolToInt)
    DECLARE_NATIVE(execBoolToString)
    DECLARE_NATIVE(execFloatToByte)
    DECLARE_NATIVE(execFloatToInt)
    DECLARE_NATIVE(execFloatToString)
    DECLARE_NATIVE(execObjectToString)
    DECLARE_NATIVE(execObjectToBool)
    DECLARE_NATIVE(execStringToByte)
    DECLARE_NATIVE(execStringToInt)
    DECLARE_NATIVE(execStringToBool)
    DECLARE_NATIVE(execStringToFloat)
    DECLARE_NATIVE(execStringToVector)
    DECLARE_NATIVE(execStringToRotator)
    DECLARE_NATIVE(execVectorToString)
    DECLARE_NATIVE(execRotatorToString)
    DECLARE_NATIVE(execAddEqual_ByteByte)
    DECLARE_NATIVE(execSubtractEqual_ByteByte)
    DECLARE_NATIVE(execMultiplyEqual_IntFloat)
    DECLARE_NATIVE(execDivideEqual_IntFloat)
    DECLARE_NATIVE(execSubtractEqual_IntInt)
    DECLARE_NATIVE(execMultiplyEqual_FloatFloat)
    DECLARE_NATIVE(execDivideEqual_FloatFloat)
    DECLARE_NATIVE(execSubtractEqual_FloatFloat)
    DECLARE_NATIVE(execAbs)
    DECLARE_NATIVE(execFMin)
    DECLARE_NATIVE(execStructCmpEq)
    DECLARE_NATIVE(execStructCmpNe)
    DECLARE_NATIVE(execClassContext)
    DECLARE_NATIVE(execArrayElement)
    DECLARE_NATIVE(execAssert)
    DECLARE_NATIVE(execLet)
    DECLARE_NATIVE(execVirtualFunction)
    DECLARE_NATIVE(execDelegateFunction)
    DECLARE_NATIVE(execNameToString)
    DECLARE_NATIVE(execSubtract_VectorVector)
    DECLARE_NATIVE(execLessLess_VectorRotator)
    DECLARE_NATIVE(execGreaterGreater_VectorRotator)
    DECLARE_NATIVE(execNotEqual_VectorVector)
    DECLARE_NATIVE(execMultiplyEqual_VectorVector)
    DECLARE_NATIVE(execDivideEqual_VectorFloat)
    DECLARE_NATIVE(execAddEqual_VectorVector)
    DECLARE_NATIVE(execSubtractEqual_VectorVector)
    DECLARE_NATIVE(execNormal)
    DECLARE_NATIVE(execVRand)
    DECLARE_NATIVE(execMultiplyEqual_RotatorFloat)
    DECLARE_NATIVE(execDivideEqual_RotatorFloat)
    DECLARE_NATIVE(execAddEqual_RotatorRotator)
    DECLARE_NATIVE(execSubtractEqual_RotatorRotator)
    DECLARE_NATIVE(execGetAxes)
    DECLARE_NATIVE(execGetUnAxes)
    DECLARE_NATIVE(execOrthoRotation)
    DECLARE_NATIVE(execQuatProduct)
    DECLARE_NATIVE(execQuatRotateVector)
    DECLARE_NATIVE(execQuatFromAxisAndAngle)
    DECLARE_NATIVE(execEatString)
    DECLARE_NATIVE(execConcat_StrStr)
    DECLARE_NATIVE(execAt_StrStr)
    DECLARE_NATIVE(execLen)
    DECLARE_NATIVE(execInStr)
    DECLARE_NATIVE(execMid)
    DECLARE_NATIVE(execGotoState)
    DECLARE_NATIVE(execEnable)
    DECLARE_NATIVE(execDisable)
    DECLARE_NATIVE(execObjGarbage)
    DECLARE_NATIVE(execGetPropertyText)
    DECLARE_NATIVE(execSaveConfig)
    DECLARE_NATIVE(execStaticSaveConfig)
    DECLARE_NATIVE(execGetStateName)
    DECLARE_NATIVE(execPackW)
    DECLARE_NATIVE(execPSX2NetCnfGetCombinationList)
};

class UStruct;

class UField : public UObject {
public:
    virtual void VirtualSlot22(); virtual void VirtualSlot23(); virtual void VirtualSlot24();
    virtual void VirtualSlot25(); virtual void VirtualSlot26();
    virtual UStruct *GetInheritanceSuper();         // +0x6c, name invented

    UField *SuperField;         // +0x28: the class or struct this one extends
    UField *Next;               // +0x2c
};

extern BYTE  GLetScratch[];     // what an assignment through None writes to; name invented
extern DWORD GRuntimeUCFlags;   // name invented
enum { RUC_ArrayLengthSet = 1 };    // the variable is the length of a dynamic array

// The names of a struct's fields, hashed.
struct FFieldHash {
    struct FFieldHashEntry *Entries;
    INT                     HashCount;
};

class UStruct : public UField {
public:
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
extern UBOOL GScriptFunctionLookupEnabled;
extern UBOOL GNoGarbageCollection_10c97144;     // name invented

class UProperty : public UField {
public:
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
    DWORD  ClassFlags;          // +0x88
    BYTE   unk_8c[0x20];
    FArray Defaults;            // +0xac: the default property values
};

class FOutputDevice {
public:
    virtual void Serialize(const TCHAR *Text, EName Event) = 0;
    virtual void Flush();
    void Logf(const TCHAR *Format, ...);
    void Logf(EName Event, const TCHAR *Format, ...);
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

enum { CLASS_IsAUFunction = 0x00080000 };   // ClassFlags bit; name inferred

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
    if (!GScriptFunctionLookupEnabled)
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
