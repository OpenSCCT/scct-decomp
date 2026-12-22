// versus_core_class_serialize.h -- what UClass::Serialize reads and calls
#ifndef VERSUS_CORE_CLASS_SERIALIZE_H
#define VERSUS_CORE_CLASS_SERIALIZE_H

#include "versus_array_storage.h"
#include "versus_app_memzero.h"

typedef unsigned __int64 QWORD;

class UObject;
class UClass;

enum { INDEX_NONE = -1 };

// UObject::ObjectFlags bits that a class of an old package gets.
enum { ObjectFlags_80004 = 0x80004 };

struct FName {
    INT Index;
};

class FArchive {
public:
    virtual ~FArchive();
    virtual void Serialize(void *Data, INT Length);
    virtual void SerializeBits(void *Data, INT LengthBits);
    virtual void SerializeInt(DWORD &Value, DWORD Max);
    virtual void Preload(UObject *Object);
    virtual void CountBytes(DWORD Num, DWORD Max);
    // The compiler lays overloaded virtual functions out in reverse order of declaration.
    virtual FArchive &operator<<(FName &Name);
    virtual FArchive &operator<<(UObject *&Object);

    void ByteOrderSerialize(void *Data, INT Length) { Serialize(Data, Length); }
    INT Ver() const { return ArVer; }
    UBOOL IsLoading() const { return ArIsLoading; }
    UBOOL IsSaving() const { return ArIsSaving; }

    INT   ArVer;
    INT   ArNetVer;
    INT   ArLicenseeVer;
    UBOOL ArIsLoading;
    UBOOL ArIsSaving;
};

inline FArchive &operator<<(FArchive &Ar, QWORD &Value)
{
    Ar.ByteOrderSerialize(&Value, sizeof(Value));
    return Ar;
}

inline FArchive &operator<<(FArchive &Ar, DWORD &Value)
{
    Ar.ByteOrderSerialize(&Value, sizeof(Value));
    return Ar;
}

inline FArchive &operator<<(FArchive &Ar, INT &Value)
{
    Ar.ByteOrderSerialize(&Value, sizeof(Value));
    return Ar;
}

inline FArchive &operator<<(FArchive &Ar, _WORD &Value)
{
    Ar.ByteOrderSerialize(&Value, sizeof(Value));
    return Ar;
}

struct FGuid {
    DWORD A;
    DWORD B;
    DWORD C;
    DWORD D;

    friend FArchive &operator<<(FArchive &Ar, FGuid &Guid)
    {
        return Ar << Guid.A << Guid.B << Guid.C << Guid.D;
    }
};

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

class UObject {
public:
    virtual void VirtualSlot0();
    virtual void Serialize(FArchive &Ar);

    static void InitProperties(BYTE *Data, INT DataCount, UClass *DefaultsClass, BYTE *Defaults,
                               INT DefaultsCount, UObject *DestObject = 0,
                               UObject *SuperObject = 0);
    void LoadConfig(DWORD PropagateFlags, UClass *Class, const TCHAR *Filename);
    void LoadLocalized();

    static UClass PrivateStaticClass;

    INT     Index;
    BYTE    unk_8[0x1c - 0x8];
    DWORD   ObjectFlags;
    FName   Name;
    UClass *Class;
};

class UStruct : public UObject {
public:
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual INT GetPropertiesSize();                                                // +0x68
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void SerializeBin(FArchive &Ar, BYTE *Data, INT MaxReadBytes);          // +0x74
    virtual void SerializeTaggedProperties(FArchive &Ar, BYTE *Data, UClass *DefaultsClass);
    virtual void Serialize(FArchive &Ar);

    UStruct *SuperField;                    // +0x28
    BYTE     unk_2c[0x68 - 0x2c];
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
