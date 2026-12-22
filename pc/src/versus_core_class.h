// versus_core_class.h -- classes, structures and their properties, as the core walks them
//
// Offsets and vtable slots come from the retail code at 0x165e0-0x18c00. Virtual functions are
// numbered where the retail code does not show what they do.
#ifndef VERSUS_CORE_CLASS_H
#define VERSUS_CORE_CLASS_H

#include "versus_core_base.h"

extern "C" __declspec(dllimport) TCHAR *__cdecl wcscat(TCHAR *Dest, const TCHAR *Src);

enum {
    CPF_Param = 0x80,
    CPF_OptionalParam = 0x10,
    CPF_ReturnParam = 0x400,
    CPF_Transient = 0x2000,
    CPF_Config = 0x4000,
    CPF_Localized = 0x8000,
    CPF_GlobalConfig = 0x40000
};
enum {
    CLASS_Config = 0x4,
    CLASS_PerObjectConfig = 0x400,
    CLASS_IsAUProperty = 0x8000,
    CLASS_IsAUFunction = 0x80000
};

class UClass;
class UStruct;
class UFunction;
class ULinkerLoad;

class UObject {
public:
    virtual ~UObject();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void ProcessEvent(UFunction *Function, void *Parms, void *Result = 0);
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Destroy();
    virtual void Virtual10();
    virtual void Virtual11();
    virtual void Virtual12();
    virtual void Virtual13();
    virtual void Virtual14();
    virtual void Virtual15();
    virtual void PostEditChange();
    virtual void Virtual17();
    virtual UBOOL CallFunctionByName(const TCHAR *Text, FOutputDevice &Ar, UObject *Executor);
    virtual void Virtual19();
    virtual void Virtual20();
    virtual void Virtual21();
    virtual void Virtual22();
    virtual void Virtual23();
    virtual void Virtual24();

    INT GetIndex() const { return Index; }
    const TCHAR *GetName() const { return FName::Names(Name.Index)->Name; }
    FName GetFName() const { return Name; }
    UObject *GetOuter() const { return Outer; }
    UClass *GetClass() const { return Class; }
    UBOOL IsA(const UClass *Base) const;
    const TCHAR *GetPathName(UObject *StopOuter = 0, TCHAR *Text = 0) const;
    void LoadConfig(UBOOL bPropagate = 0, UClass *Class = 0, const TCHAR *Filename = 0);
    static void InitProperties(BYTE *Data, INT DataCount, UClass *DefaultsClass, BYTE *Defaults,
        INT DefaultsCount, UObject *DestObject, UObject *SuperObject);

    static TArray<UObject *> GObjObjects;
    static UObject *GObjTransientPkg;

    INT Index;
    UObject *HashNext;
    void *StateFrame;
    ULinkerLoad *_Linker;
    INT _LinkerIndex;
    UObject *Outer;
    DWORD ObjectFlags;
    FName Name;
    UClass *Class;
};

class UField : public UObject {
public:
    virtual UClass *GetOwnerClass();
    virtual INT GetPropertiesSize();

    UField *SuperField;
    UField *Next;
};

class UProperty : public UField {
public:
    virtual void Virtual27();
    virtual void Virtual28();
    virtual void Virtual29();
    virtual void Virtual30();
    virtual void Virtual31();
    virtual void ExportTextItem(TCHAR *Text, BYTE *Data, BYTE *Default, INT PortFlags);
    virtual const TCHAR *ImportText(const TCHAR *Buffer, BYTE *Data, INT PortFlags);
    virtual UBOOL ExportText(INT Index, TCHAR *Text, BYTE *Data, BYTE *Delta, INT PortFlags);
    virtual void CopySingleValue(void *Dest, void *Src, UObject *SuperObject);
    virtual void CopyCompleteValue(void *Dest, void *Src, UObject *SuperObject);
    virtual void DestroyValue(void *Dest);

    INT GetSize() const { return ArrayDim * ElementSize; }

    short ArrayDim;
    short ElementSize;
    DWORD PropertyFlags;
    INT unk_38;
    INT Offset;
    INT unk_40[2];
    UProperty *ConstructorLinkNext;
    INT unk_4c[3];

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UBoolProperty : public UProperty {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UObjectProperty : public UProperty {
public:
    UClass *PropertyClass;

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UArrayProperty : public UProperty {
public:
    UProperty *Inner;

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UStructProperty : public UProperty {
public:
    UStruct *Struct;

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UStruct : public UField {
public:
    virtual UStruct *GetInheritanceSuper();

    UField *Children;
    INT unk_34[12];
    UProperty *ConstructorLink;
};

class UClass : public UStruct {
public:
    UClass *GetSuperClass() const { return static_cast<UClass *>(SuperField); }

    INT unk_68[8];
    DWORD ClassFlags;
    INT unk_8c;
    FName ClassConfigName;
    INT unk_94[6];
    TArray<BYTE> Defaults;

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

inline UBOOL UObject::IsA(const UClass *Base) const
{
    for (const UClass *Type = Class; Type; Type = Type->GetSuperClass())
        if (Type == Base)
            return 1;
    return 0;
}

template <class T> inline T *Cast(UObject *Object)
{
    return Object && Object->IsA(T::StaticClass()) ? static_cast<T *>(Object) : 0;
}

// Walks the fields of class T in a structure and the structures it inherits from.
template <class T> class TFieldIterator {
public:
    TFieldIterator(UStruct *InStruct)
        : Struct(InStruct), Field(InStruct ? InStruct->Children : 0)
    {
        IterateToNext();
    }
    operator UBOOL() { return Field != 0; }
    void operator++()
    {
        Field = Field->Next;
        IterateToNext();
    }
    T *operator*() { return static_cast<T *>(Field); }
    T *operator->() { return static_cast<T *>(Field); }
    void IterateToNext();

protected:
    UStruct *Struct;
    UField *Field;
};

const TCHAR *GetLocalizedPackageName(FName Name);
void LoadLocalizedProp(UProperty *Property, const TCHAR *IntName, const TCHAR *KeyName,
    FName Prefix, FName SectionName, BYTE *Data);
void LoadLocalizedStruct(UStruct *Struct, const TCHAR *IntName, FName Prefix, FName SectionName,
    FName KeyPrefix, BYTE *Data);

#endif
