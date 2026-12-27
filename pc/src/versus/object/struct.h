// struct.h -- UStruct, a script type with fields: a structure, a function, a state or a class
#ifndef VERSUS_OBJECT_STRUCT_H
#define VERSUS_OBJECT_STRUCT_H

#include "field.h"
#include "../script/core_expr_token.h"
#include "../core/simple_array.h"

class UTextBuffer;

class UStruct : public UField {
public:
    UField       *Children;             // the first field; UField::Next leads on
    INT           PropertiesSize;       // the bytes that its variables take
    FName         FriendlyName;
    TSArray<BYTE> Script;               // the bytecode
    UTextBuffer  *ScriptText;
    UTextBuffer  *CppText;
    INT           unk_4c;
    INT           unk_50;
    INT           unk_54;
    // Lists of its properties and of those it inherits. Link (0x3bf80) builds them.
    UProperty    *RefLink;              // that refer to objects, by UProperty::NextRef; the name is invented
    UProperty    *PropertyLink;         // all
    UProperty    *ConfigLink;           // that configuration files hold
    UProperty    *ConstructorLink;      // that must be destroyed

    UStruct() {}
    UStruct(UStruct *InSuperStruct);
    void InitNative(ENativeConstructor, DWORD Size, FName InName, FName InPackageName, DWORD InFlags,
        UStruct *InSuperStruct);
    void *operator new(unsigned int, UObject *InOuter, FName InName, DWORD Flags = 0)
    {
        return StaticAllocateObject(&PrivateStaticClass, InOuter, InName, Flags);
    }
    static void InternalConstructor(void *Mem);

    virtual ~UStruct();
    virtual void Destroy();
    virtual void Serialize(FArchive &Ar);
    virtual void Register();
    virtual void AddCppProperty(UProperty *Property);
    virtual INT GetPropertiesSize() { return PropertiesSize; }
    virtual UStruct *GetInheritanceSuper() { return GetSuperStruct(); }
    virtual void Link(FArchive &Ar, UBOOL LinkProperties);
    virtual void SerializeBin(FArchive &Ar, BYTE *Data, INT MaxReadBytes);
    virtual void SerializeTaggedProperties(FArchive &Ar, BYTE *Data, UClass *DefaultsClass);
    virtual void CleanupDestroyed(BYTE *Data);
    virtual EExprToken SerializeExpr(INT &iCode, FArchive &Ar);
    virtual const TCHAR *GetNameCPP();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UStruct *GetSuperStruct() const { return static_cast<UStruct *>(SuperField); }
    UBOOL IsChildOf(const UStruct *SomeBase) const;     // 0x158b0; struct_is_child_of.h has the body
    // Whether two structures hold the same (0x404a0). The name is invented.
    UBOOL StructCompare(const void *A, const void *B);
};

#endif // VERSUS_OBJECT_STRUCT_H
