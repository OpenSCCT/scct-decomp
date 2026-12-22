// versus_core_token_natives.h -- what the bytecode token natives of Core.Object read
//
// Shared by the versus_core_token_*.cpp files. The layouts are the
// ones the natives' own bytes show; members no native reads are named by offset.
#ifndef VERSUS_CORE_TOKEN_NATIVES_H
#define VERSUS_CORE_TOKEN_NATIVES_H

#include "versus_build.h"
#include "unreal_types.h"

class UObject;
class UClass;
class UFunction;
class UProperty;
class UStruct;
class FOutputDevice;
struct FFrame;
struct FFieldHash;

#define RESULT_DECL void *const Result
#define DECLARE_NATIVE(Name) void Name(FFrame &Stack, RESULT_DECL);

typedef void (UObject::*Native)(FFrame &Stack, RESULT_DECL);
extern Native GNatives[];       // indexed by bytecode token

// What the last variable expression addressed.
extern BYTE      *GPropAddr;
extern UObject   *GPropObject;
extern UProperty *GProperty;

extern DWORD GRuntimeUCFlags;       // name invented
enum { RUC_ArrayLengthSet = 1 };    // the variable is the length of a dynamic array

extern "C" __declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *A, const TCHAR *B);
inline INT appStricmp(const TCHAR *A, const TCHAR *B) { return _wcsicmp(A, B); }

// One entry of the global name table; each is allocated to fit its text.
struct FNameEntry {
    INT   Index;
    DWORD Flags;
    BYTE  unk_8[0x4];
    TCHAR Name[1];
};

// The untyped storage of every dynamic array.
class FArray {
public:
    void *Data;
    INT   ArrayNum;
    INT   ArrayMax;

    INT AddZeroed(INT ElementSize, INT Count);
    void InsertZeroed(INT Index, INT Count, INT ElementSize);
    void Remove(INT Index, INT Count, INT ElementSize);
    INT Num() const { return ArrayNum; }
};

template <class T> class TArray : public FArray {
public:
    T &operator()(INT Index) { return ((T *)Data)[Index]; }
};

class FString : public FArray {
public:
    ~FString();
    const TCHAR *operator*() const { return ArrayNum ? (const TCHAR *)Data : L""; }
    UBOOL operator==(const FString &Other) const { return appStricmp(**this, *Other) == 0; }
};

extern TArray<FNameEntry *> FName_Names;    // the global name table

enum EName { NAME_None = 0 };

// An index into the global name table.
class FName {
public:
    INT Index;

    FName() {}
    FName(EName N) : Index(N) {}
    const TCHAR *operator*() const { return FName_Names(Index)->Name; }
};

// The names of a struct's fields, hashed.
struct FFieldHash {
    struct FFieldHashEntry *Entries;
    INT                     HashCount;
};

// The root of the object classes: 0x28 bytes, 22 virtual functions.
class UObject {
public:
    virtual void VirtualSlot00(); virtual void VirtualSlot01(); virtual void VirtualSlot02();
    virtual void VirtualSlot03(); virtual void VirtualSlot04(); virtual void VirtualSlot05();
    virtual void VirtualSlot06(); virtual void VirtualSlot07(); virtual void VirtualSlot08();
    virtual void VirtualSlot09(); virtual void VirtualSlot10(); virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual UBOOL GotoLabel(FName Label);                                       // +0x34
    virtual void VirtualSlot14(); virtual void VirtualSlot15(); virtual void VirtualSlot16();
    virtual void CallFunction(FFrame &Stack, RESULT_DECL, UFunction *Function); // +0x44
    virtual void VirtualSlot18(); virtual void VirtualSlot19(); virtual void VirtualSlot20();
    virtual void VirtualSlot21();

    INT     Index;              // +0x04: in the object table, or INDEX_NONE for a class default
    BYTE    unk_8[0x4];
    struct FStateFrame *StateFrame;     // +0x0c: set while the object runs state code
    BYTE    unk_10[0x10];
    FName   Name;               // +0x20
    UClass *Class;              // +0x24

    INT GetIndex() const { return Index; }
    const TCHAR *GetName() const { return *Name; }
    inline UBOOL IsA(const UClass *Base) const;
    inline UObject *FindObjectField(FName InName, UBOOL bGlobal = 0);
    inline UFunction *FindFunction(FName InName, UBOOL bGlobal = 0);

    static UObject *StaticAllocateObject(UClass *ObjectClass, UObject *InOuter, FName InName,
                                         DWORD Flags, UObject *Template, FOutputDevice *Error,
                                         UObject *unk_param_7, UObject *SubobjectRoot);

    DECLARE_NATIVE(execLocalVariable)
    DECLARE_NATIVE(execDynArrayElement)
    DECLARE_NATIVE(execDynArrayLength)
    DECLARE_NATIVE(execDynArrayInsert)
    DECLARE_NATIVE(execDynArrayRemove)
    DECLARE_NATIVE(execBoolVariable)
    DECLARE_NATIVE(execNativeParm)
    DECLARE_NATIVE(execEndFunctionParms)
    DECLARE_NATIVE(execSwitch)
    DECLARE_NATIVE(execCase)
    DECLARE_NATIVE(execGotoLabel)
    DECLARE_NATIVE(execContext)
    DECLARE_NATIVE(execFinalFunction)
    DECLARE_NATIVE(execGlobalFunction)
    DECLARE_NATIVE(execDynamicCast)
    DECLARE_NATIVE(execMetaCast)
    DECLARE_NATIVE(execVectorToBool)
    DECLARE_NATIVE(execVectorToRotator)
    DECLARE_NATIVE(execRotatorToBool)
    DECLARE_NATIVE(execRotatorToVector)
    DECLARE_NATIVE(execNew)
};

extern UObject *GObjTransientPkg;           // the package of objects that are never saved

class UField : public UObject {
public:
    virtual void VirtualSlot22(); virtual void VirtualSlot23(); virtual void VirtualSlot24();
    virtual void VirtualSlot25(); virtual void VirtualSlot26(); virtual void VirtualSlot27();

    UField *SuperField;         // +0x28: the class or struct this one extends
    UField *Next;               // +0x2c
};

// The bytecode of a function or state: UClass's constructor clears a pointer and a count here.
struct FScriptCode {        // name invented
    BYTE *Data;
    INT   Count;

    BYTE &operator()(INT Index) { return Data[Index]; }
};

class UStruct : public UField {
public:
    UField      *Children;          // +0x30
    INT          PropertiesSize;    // +0x34: bytes of one instance
    BYTE         unk_38[0x4];
    FScriptCode  Script;            // +0x3c
    BYTE         unk_44[0x80 - 0x44];
    FFieldHash   FieldHash;         // +0x80
};

class UProperty : public UField {
public:
    virtual void VirtualSlot28(); virtual void VirtualSlot29(); virtual void VirtualSlot30();
    virtual void VirtualSlot31(); virtual void VirtualSlot32(); virtual void VirtualSlot33();
    virtual void VirtualSlot34();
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

class UClass : public UStruct {
public:
    DWORD ClassFlags;           // +0x88
    BYTE  unk_8c[0x104 - 0x8c];
    void (*ClassConstructor)(void *);       // +0x104

    static UClass PrivateStaticClass;

    UClass *GetSuperClass() const { return (UClass *)SuperField; }
    UBOOL IsChildOf(const UClass *Base) const
    {
        for (const UClass *Test = this; Test; Test = Test->GetSuperClass())
            if (Test == Base)
                return 1;
        return 0;
    }
};

class UArrayProperty : public UProperty {
public:
    static UClass PrivateStaticClass;

    UProperty *Inner;           // +0x58: the element's property
};

inline UBOOL UObject::IsA(const UClass *Base) const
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

class FOutputDevice {
public:
    virtual void Serialize(const TCHAR *Text, EName Event) = 0;
    virtual void Flush();
    void Logf(const TCHAR *Format, ...);
};

// The state of one executing script function.
struct FFrame : public FOutputDevice {
    UStruct *Node;              // the function or state being executed
    UObject *Object;            // the object it executes on
    BYTE    *Code;              // next bytecode to read
    BYTE    *Locals;            // the function's parameters and local variables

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

UObject *__stdcall FindFieldInHash(UStruct *Struct, FFieldHash *Hash, FName InName);
extern UBOOL GScriptFunctionLookupEnabled;

#pragma pack(push, 4)
// The frame of an object that runs state code.
struct FStateFrame : public FFrame {
    BYTE     unk_14[0x4];
    UStruct *StateNode;         // +0x18: the state the object is in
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
