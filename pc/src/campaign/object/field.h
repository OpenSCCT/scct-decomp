// field.h -- UField and the script structures built on it: UEnum, UConst, UStruct, UState
#ifndef CAMPAIGN_OBJECT_FIELD_H
#define CAMPAIGN_OBJECT_FIELD_H

#define UNREAL_FIELD_H                  // this header takes the place of unreal_field.h

#include "../core/containers.h"
#include "object.h"

class UStruct;
class UTextBuffer;

// Core.Field: 0x34 bytes, 28 virtual functions
class UField : public UObject {
public:
    // Constructs the field over its defaults and sets nothing.
    UField() {}
    UField(UStruct *InSuper);                           // 0x3e3ad0
    UField(ENativeConstructor, UClass *InClass, const TCHAR *InName, const TCHAR *InPackageName, DWORD InFlags)
        : UObject(EC_NativeConstructor, InName, InPackageName, InFlags), SuperField(0), Next(0), HashNext(0) {}
    virtual ~UField() { ConditionalDestroy(); }

    virtual void AddCppProperty(UProperty *Property);   // 24
    virtual UBOOL MergeBools();                         // 25: 1
    virtual void Bind();                                // 26
    virtual UClass *GetOwnerClass();                    // 27: 0x3e6eb0

    void PostLoad();                                    // 0x3e3b00
    void Serialize(FArchive &Ar);                       // 0x3e4280
    void Register();                                    // 0x3e3b40
    INT GetPropertiesSize();                            // 0x3e3b10
    UField *GetOuterUField() const { return (UField *)Outer; }

    UField *SuperField;         // the class or structure this one extends
    UField *Next;               // the next field of the same owner
    UField *HashNext;           // the next field with the same hash in UState::FieldHash

    DECLARE_LAZY_CLASS_IN(UField, L"Core")
};

// Core.Enum: 0x3c bytes, 28 virtual functions
class UEnum : public UField {
public:
    UEnum(UField *InSuperField);                        // 0x3dc8a0
    virtual ~UEnum() { ConditionalDestroy(); }
    void Serialize(FArchive &Ar);                       // 0x3dbf70

    TSArray<FName> Names;

    DECLARE_LAZY_CLASS_IN(UEnum, L"Core")
};

// Core.Const: 0x40 bytes, 28 virtual functions
class UConst : public UField {
public:
    virtual ~UConst() { ConditionalDestroy(); }
    void Serialize(FArchive &Ar);                       // 0x3e4ae0

    FString Value;

    DECLARE_LAZY_CLASS_IN(UConst, L"Core")
};

// Core.Struct: 0x6c bytes, 35 virtual functions (table at 0x11133240)
class UStruct : public UField {
public:
    UStruct() {}
    UStruct(UStruct *InSuper);
    UStruct(ENativeConstructor, INT InSize, const TCHAR *InName, const TCHAR *InPackageName, DWORD InFlags)
        : UField(EC_NativeConstructor, 0, InName, InPackageName, InFlags), ScriptText(0), CppText(0), TextPos(0),
          Line(0), Children(0), PropertiesSize(InSize), RefLink(0), PropertyLink(0), ConstructorLink(0)
    {
    }
    virtual ~UStruct() { ConditionalDestroy(); }

    virtual UStruct *GetInheritanceSuper();                                             // 28: SuperField
    virtual void Link(FArchive &Ar, UBOOL Props);                                       // 29: 0x3e6900
    virtual void SerializeBin(FArchive &Ar, BYTE *Data, INT MaxReadBytes);              // 30: 0x3e55a0
    virtual void SerializeTaggedProperties(FArchive &Ar, BYTE *Data, UClass *DefaultsClass);    // 31: 0x3e6f90
    virtual void CleanupDestroyed(BYTE *Data);                                          // 32: 0x3e5770
    virtual INT SerializeExpr(INT &Code, FArchive &Ar);                                 // 33: 0x3e44f0
    virtual const TCHAR *GetNameCPP();                                                  // 34: 0x3e54f0

    void PostLoad();                                    // 0x3e3be0
    void Destroy();                                     // 0x3e4e90
    void Serialize(FArchive &Ar);                       // 0x3e5650
    void Register();                                    // 0x3e43d0
    void AddCppProperty(UProperty *Property);           // 0x3e3b60
    INT GetPropertiesSize();                            // 0x3e54d0

    UTextBuffer *ScriptText;        // the source text, or 0. This name and the next four come from Versus.
    UTextBuffer *CppText;
    FName        FriendlyName;
    INT          TextPos;           // unproved
    INT          Line;              // unproved
    UField      *Children;          // the first field
    INT          PropertiesSize;    // bytes of one instance
    TArray<BYTE> Script;            // bytecode
    INT          unk_5c;            // not even the constructor sets it
    UProperty   *RefLink;           // the properties that hold objects, structures or arrays; the name is invented
    UProperty   *PropertyLink;      // all properties
    UProperty   *ConstructorLink;   // the properties that need construction and destruction

    INT GetSize() const { return PropertiesSize; }
    UStruct *GetSuperStruct() const { return (UStruct *)SuperField; }
    UBOOL StructCompare(const void *A, const void *B);
    // Whether this struct is SomeBase or extends it.
    UBOOL IsChildOf(const UStruct *SomeBase) const
    {
        for (const UStruct *Struct = this; Struct; Struct = (const UStruct *)Struct->SuperField)
            if (Struct == SomeBase)
                return 1;
        return 0;
    }

    DECLARE_LAZY_CLASS_IN(UStruct, L"Core")
};

// UState::StateFlags
enum {
    STATE_Auto = 0x0002     // entered when the script names no other; the name is invented
};

// The 64-bit masks of a state stand at a multiple of four, not of eight.
#pragma pack(push, 4)

// Core.State: 0x284 bytes, 35 virtual functions (table at 0x111333d8)
class UState : public UStruct {
public:
    UState() {}
    UState(UStruct *InSuper);
    UState(ENativeConstructor, INT InSize, const TCHAR *InName, const TCHAR *InPackageName, DWORD InFlags);    // 0x3e5e00
    virtual ~UState() { ConditionalDestroy(); }

    UBOOL MergeBools();                                 // 0x3e5ce0
    UStruct *GetInheritanceSuper();                     // 0x3e5cf0
    void Link(FArchive &Ar, UBOOL Props);               // 0x3e7450
    void Destroy();                                     // 0x3e4ec0
    void Serialize(FArchive &Ar);                       // 0x3e5810

    unsigned __int64 ProbeMask;         // the probe functions that this state or its bases define
    unsigned __int64 IgnoreMask;        // the probe functions that it does not switch off
    DWORD            StateFlags;
    _WORD            LabelTableOffset;  // in Script
    UField          *FieldHash[128];    // its fields, by the low bits of their name

    UState *GetSuperState() const { return (UState *)SuperField; }

    DECLARE_LAZY_CLASS_IN(UState, L"Core")
};

#pragma pack(pop)

#endif // CAMPAIGN_OBJECT_FIELD_H
