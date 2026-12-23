// class_serialize.h -- what UClass::Serialize reads and calls
#ifndef VERSUS_OBJECT_CLASS_SERIALIZE_H
#define VERSUS_OBJECT_CLASS_SERIALIZE_H

#include "../core/array_storage.h"
#include "../core/app_memzero.h"
#include "../core/guid.h"
#include "../core/name.h"
#include "../core/archive.h"
#include "object.h"

typedef unsigned __int64 QWORD;

class UClass;

enum { INDEX_NONE = -1 };

// UObject::ObjectFlags bits that a class of an old package gets.
enum { ObjectFlags_80004 = 0x80004 };

inline FArchive &operator<<(FArchive &Ar, FGuid &Guid)
{
    return Ar << Guid.A << Guid.B << Guid.C << Guid.D;
}

template<class T> class TArray : public FArray {
public:
    T &operator()(INT i) { return ((T *)Data)[i]; }
    INT Num() const { return ArrayNum; }
    void Empty(INT Slack = 0) { FArray::Empty(sizeof(T), Slack); }
    INT Add(INT Count) { return FArray::Add(Count, sizeof(T)); }
    void CountBytes(FArchive &Ar)
    {
        Ar.CountBytes(ArrayNum * sizeof(T), ArrayMax * sizeof(T));
    }
};

// A class this one was compiled against.
struct FDependency {
    UClass *Class;
    UBOOL   Deep;
    DWORD   ScriptTextCRC;
};

FArchive &operator<<(FArchive &Ar, TArray<FDependency> &Array);     // RVA 0x3e260
FArchive &operator<<(FArchive &Ar, TArray<FName> &Array);           // RVA 0x1fd80

class UField;
class UProperty;

class UStruct : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual INT GetPropertiesSize();                                                // +0x68
    virtual UStruct *GetInheritanceSuper();                                         // +0x6c
    virtual void VirtualSlot28();
    virtual void SerializeBin(FArchive &Ar, BYTE *Data, INT MaxReadBytes);          // +0x74
    virtual void SerializeTaggedProperties(FArchive &Ar, BYTE *Data, UClass *DefaultsClass);
    virtual void Serialize(FArchive &Ar);

    UStruct *SuperField;                    // +0x28
    BYTE     unk_2c[0x30 - 0x2c];
    UField  *Children;                      // +0x30
    BYTE     unk_34[0x64 - 0x34];
    UProperty *ConstructorLink;             // +0x64
};

class UClass : public UStruct {
public:
    virtual void Serialize(FArchive &Ar);

    UClass *GetSuperClass() const { return (UClass *)SuperField; }
    UObject *GetDefaultObject() { return (UObject *)&Defaults(0); }
    void AssignPrime();                     // RVA 0x3d750, name invented

    QWORD               ProbeMask;          // +0x68
    QWORD               IgnoreMask;         // +0x70
    DWORD               StateFlags;         // +0x78
    _WORD               LabelTableOffset;   // +0x7c
    BYTE                unk_80[0x88 - 0x80];
    DWORD               ClassFlags;         // +0x88
    UObject            *ClassWithin;        // +0x8c
    FName               ClassConfigName;    // +0x90
    BYTE                unk_94[0xac - 0x94];
    TArray<BYTE>        Defaults;           // +0xac
    FGuid               ClassGuid;          // +0xb8
    BYTE                unk_c8[0xd4 - 0xc8];
    TArray<FDependency> Dependencies;       // +0xd4
    TArray<FName>       PackageImports;     // +0xe0
    TArray<FName>       HideCategories;     // +0xec
    BYTE                unk_f8[0x10c - 0xf8];
    INT                 Prime;              // +0x10c
    INT                 PrimeProduct;       // +0x110
};

#endif
