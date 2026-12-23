// Work item w3 0278: Versus RVA 0xfcbd0-0xfd0b3.
//
// UInput (vtable 0x10c03dd0, FExec vtable at +0x28 is 0x10c03e60). The unit
// was compiled with /GL and linked with /LTCG: helpers take "this" in EAX
// (0xfd230, 0xfd290) or EBX (0xfd3b0), and FString::operator=(const TCHAR*)
// takes "this" in ESI and the string in EDI. Those helpers are defined here
// (0xfd230/0xfd290/0xfd3b0 are the real neighbours from item 0279) so the
// linker gives them the same conventions.
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/exec.h"
#include "../core/name.h"
#include "../core/archive.h"
#include "../core/output_device.h"
#include "input_globals.h"
#include "../object/stock_class_objects.h"
#include "../object/field.h"
#include "../core/containers.h"
#include "../core/array_empty_all.h"
#include "../core/array_shrink_items.h"

extern "C" __declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *);
extern "C" void *__cdecl appMemcpy(void *Dest, const void *Src, INT Count);

// Hard-coded name indices; texts follow UE2 UInput::StaticInitInput where
// the use fits (0x1be "Alias", 0x1bf "Command", 0x1c0 "Aliases", 0x3c2
// "RawKeys", 0x2be.. the input key names) and are otherwise unknown.

class FOutputDevice;

inline void *operator new(unsigned int, void *P) { return P; }

class UClass;

class UProperty;

class UStruct : public UField {
public:
    UField *Children;         // 0x30
    INT PropertiesSize;       // 0x34
    FName FriendlyName;       // 0x38
    void *Unknown3c;          // 0x3c
    INT Unknown40;            // 0x40
    BYTE unk_44[0x58 - 0x44];
    void *Unknown58;          // 0x58

    UStruct(UStruct *InSuperStruct)
        : UField(InSuperStruct)
        , PropertiesSize(InSuperStruct ? InSuperStruct->PropertiesSize : 0)
        , FriendlyName(GetFName())
        , Unknown3c(0)
        , Unknown40(0)
        , Unknown58(0)
    {}
    static UClass *StaticClass() { return &PrivateStaticClass; }
    void *operator new(unsigned int, UObject *Outer, FName Name, DWORD Flags = 0)
        { return StaticAllocateObject(StaticClass(), Outer, Name, Flags); }
    static UClass PrivateStaticClass;     // 0x10cc98e8
    void SetPropertiesSize(INT NewSize) { PropertiesSize = NewSize; }

    virtual void Slot27();
    virtual void Link(FArchive &Ar, UBOOL Props);       // 28 (0x70)
};

class UClass : public UStruct {
public:
    BYTE unk_5c[0xac - 0x5c];
    TArray<BYTE> Defaults;    // 0xac
    BYTE *GetDefaults() { return &Defaults(0); }
    UObject *GetDefaultObject() { return (UObject *)&Defaults(0); }
};

class UEnum : public UField {
public:
    static UClass *StaticClass() { return &UEnum_PrivateStaticClass; }
    TArray<FName> Names;      // 0x30
};

enum ECppProperty { EC_CppProperty };
enum { CPF_Config = 0x4000 };

class UProperty : public UField {
public:
    short ArrayDim;           // 0x30
    short ElementSize;        // 0x32
    DWORD PropertyFlags;      // 0x34
    FName Category;           // 0x38
    INT Offset;               // 0x3c
    BYTE unk_40[8];
    UProperty *ConstructorLinkNext;   // 0x48
    UProperty *NextRef;               // 0x4c
    BYTE unk_50[8];

    UProperty(ECppProperty, INT InOffset, FName InCategory, DWORD InFlags);
};

#define DECLARE_PROPERTY_ALLOC(Cls)     static UClass *StaticClass() { return &PrivateStaticClass; }     static UClass PrivateStaticClass;     void *operator new(unsigned int, UObject *Outer, FName Name, DWORD Flags = 0)         { return StaticAllocateObject(StaticClass(), Outer, Name, Flags); }

class UNameProperty : public UProperty {
public:
    DECLARE_PROPERTY_ALLOC(UNameProperty)     // class 0x10cc8ed0
    UNameProperty(ECppProperty, INT InOffset, FName InCategory, DWORD InFlags)
        : UProperty(EC_CppProperty, InOffset, InCategory, InFlags) {}
};

class UStrProperty : public UProperty {
public:
    DECLARE_PROPERTY_ALLOC(UStrProperty)      // class 0x10cc8fe8
    UStrProperty(ECppProperty, INT InOffset, FName InCategory, DWORD InFlags)
        : UProperty(EC_CppProperty, InOffset, InCategory, InFlags) {}
};

class UStructProperty : public UProperty {
public:
    UStruct *Struct;          // 0x58
    DECLARE_PROPERTY_ALLOC(UStructProperty)   // class 0x10cc9448
    UStructProperty(ECppProperty, INT InOffset, FName InCategory, DWORD InFlags, UStruct *InStruct)
        : UProperty(EC_CppProperty, InOffset, InCategory, InFlags), Struct(InStruct) {}
};

#include "input_alias.h"
#include "input.h"
#include "../object/subsystem_construct.h"
#include "../core/memory_operators.h"

// The viewport, as far as these functions read it.
class UViewport : public UObject {
public:
    BYTE unk_28[8];
    class AActor *Actor;            // +0x30
};

template<class T> inline T *FindObject(UObject *Outer, FName A, FName B, FName Name, UBOOL ExactClass)
{
    return (T *)UObject::StaticFindObject(T::StaticClass(), Outer, A, B, Name, ExactClass);
}

void __stdcall UInput_InitStatics_fd0c0(UInput *Input);
void __stdcall UInput_BuildCompiledAliases_fd2f0(UInput *Input);
void __stdcall UInput_ParseCommands_fd500(UInput *Input, const TCHAR *Cmd, TArray<FInputCommand *> *Out, UBOOL Binding);

FString &FString::operator=(const TCHAR *Other)
{
    if (Other != (const TCHAR *)Data) {
        if (*Other == 0) {
            if (Data) { ArrayNum = 0; ArrayMax = 0; GMalloc->Free(Data); Data = 0; }
        } else {
            if (Data == 0) {
                ArrayMax = ArrayNum = (INT)wcslen(Other) + 1;
                Data = (TCHAR *)GMalloc->Malloc(ArrayMax * sizeof(TCHAR), L"FString::=");
            } else {
                ArrayMax = ArrayNum = (INT)wcslen(Other) + 1;
                Data = (TCHAR *)GMalloc->Realloc(Data, ArrayMax * sizeof(TCHAR), L"FArray");
            }
            appMemcpy(Data, Other, ArrayNum * sizeof(TCHAR));
        }
    }
    return *this;
}

// RVA 0x54140 (Core UProperty constructor, published in item 0215). Defined
// here only so the linker gives it the retail convention (this on the stack,
// InFlags in ECX); it is not part of this unit.
#pragma auto_inline(off)
UProperty::UProperty(ECppProperty, INT InOffset, FName InCategory, DWORD InFlags)
    : UField(0)
    , ArrayDim(1)
    , PropertyFlags(InFlags)
    , Category(InCategory)
    , Offset(InOffset)
    , NextRef(0)
{
    GetOuterUField()->AddCppProperty(this);
}
#pragma auto_inline(on)

// RVA 0xfcbd0 (near: retail also resets the EH state byte to 0 after the
// inlined UStruct constructor and stores SuperField before reading Name; the
// rest of the body lines up instruction for instruction).
void UInput::StaticInitInput()
{
    FArchive ArDummy;

    // Create the alias structure.
    UStruct *AliasStruct = new(StaticClass(), NAME_Alias) UStruct(0);
    AliasStruct->SetPropertiesSize(sizeof(FInputAlias));
    new(AliasStruct, NAME_Alias, RF_Public) UNameProperty(EC_CppProperty, 0, NAME_None, CPF_Config);
    new(AliasStruct, NAME_Command, RF_Public) UStrProperty(EC_CppProperty, sizeof(FName), NAME_None, CPF_Config);
    AliasStruct->Link(ArDummy, 0);

    // Add the aliases.
    UStructProperty *AliasProp = new(StaticClass(), NAME_Aliases, RF_Public)
        UStructProperty(EC_CppProperty, (INT)&((UInput *)0)->Aliases, NAME_Aliases, CPF_Config, AliasStruct);
    AliasProp->ArrayDim = 20;

    // Add the key bindings.
    UEnum *InputKeys = FindObject<UEnum>(&UInteractions_PrivateStaticClass, NAME_None, NAME_None, NAME_EInputKey, 0);
    for (INT i = 0; i < 255; i++)
        if (InputKeys->Names(i) != NAME_None)
            new(StaticClass(), (EName)(NAME_IK_None + i), RF_Public)
                UStrProperty(EC_CppProperty, (INT)&((UInput *)0)->Bindings[i], NAME_RawKeys, CPF_Config);

    StaticClass()->Link(ArDummy, 0);
    StaticClass()->GetDefaultObject()->LoadConfig(1);
}

// RVA 0xfce40
UInput::UInput()
{
    InputKeys = FindObject<UEnum>(&UInteractions_PrivateStaticClass, NAME_None, NAME_None, NAME_EInputKey, 0);
    bAliasesCompiled = 0;
    bAxisLatched[0] = 0;
    bAxisLatched[1] = 0;
    bAxisLatched[2] = 0;
    bAxisLatched[3] = 0;
}

// RVA 0xfd230 (item 0279)
void UInput::FreeOptimizedAliasCommands()
{
    for (INT i = 0; i < 20; i++) {
        for (INT j = CompiledAliases[i].Num() - 1; j >= 0; j--)
            if (CompiledAliases[i](j))
                delete CompiledAliases[i](j);
        CompiledAliases[i].Empty();
    }
}

// RVA 0xfd290 (item 0279)
void UInput::FreeOptimizedBindingCommands()
{
    for (INT i = 0; i < 255; i++) {
        for (INT j = CompiledBindings[i].Num() - 1; j >= 0; j--)
            if (CompiledBindings[i](j))
                delete CompiledBindings[i](j);
        CompiledBindings[i].Empty();
    }
}

// RVA 0xfd3b0 (item 0279)
void UInput::OptimizeBindings()
{
    for (INT i = 0; i < 255; i++) {
        if (Bindings[i].Len()) {
            UInput_ParseCommands_fd500(this, *Bindings[i], &CompiledBindings[i], 1);
            CompiledBindings[i].Shrink();
        }
    }
}

// RVA 0xfcf50
void UInput::Destroy()
{
    FreeOptimizedAliasCommands();
    FreeOptimizedBindingCommands();
    UObject::Destroy();
}

// RVA 0xfcf70
void UInput::OptimizeInputBindings()
{
    if (Viewport && Viewport->Actor) {
        if (!UInput_KeyMapsBuilt) {
            UInput_InitStatics_fd0c0(this);
            UInput_KeyMapsBuilt = 1;
        }
        if (!bAliasesCompiled)
            UInput_BuildCompiledAliases_fd2f0(this);
        FreeOptimizedBindingCommands();
        OptimizeBindings();
        ResetInput();
    }
}

// RVA 0xfcfd0
void UInput::RefreshAliasesAndBindingsFromDefaultObject()
{
    UInput *Defaults = (UInput *)Class->GetDefaults();
    for (INT i = 0; i < 20; i++) {
        Aliases[i] = Defaults->Aliases[i];
    }
    for (INT i = 0; i < 255; i++)
        Bindings[i] = Defaults->Bindings[i];
    FreeOptimizedAliasCommands();
    FreeOptimizedBindingCommands();
    bAliasesCompiled = 0;
    OptimizeInputBindings();
}

// RVA 0xfd080
void UInput::FreeBindings()
{
    for (INT i = 0; i < 255; i++)
        if (Bindings[i].Len())
            Bindings[i] = L"";
}

// Scaffolding for the link, not part of the unit. Destroy and OptimizeInputBindings
// are reached through the vtable (Driver_fce40 must be a root too).
void Escape(void *);
void Driver_fcbd0() { Escape(&GError); UInput::StaticInitInput(); }
void Driver_fce40(void *Mem) { Escape(&GMalloc); new (Mem) UInput; }
void Driver_fcf50(UObject *I) { Escape(&GMalloc); I->Destroy(); }
void Driver_fcf70(UInput *I) { Escape(&GMalloc); Escape(&UInput_KeyMapsBuilt); I->RefreshAliasesAndBindingsFromDefaultObject(); }
void Driver_fcfd0(UInput *I) { Escape(&GMalloc); I->UInput::RefreshAliasesAndBindingsFromDefaultObject(); }
void Driver_fd080(UInput *I) { Escape(&GMalloc); I->UInput::FreeBindings(); }

inline void operator delete(void *, void *) {}

// InternalConstructor constructs the registered class in storage supplied by the object system.
void UInput::InternalConstructor(void *Storage)
{
    new(Storage) UInput;
}
