// property_types.h -- the classes of script variables, one for each type
#ifndef VERSUS_OBJECT_PROPERTY_TYPES_H
#define VERSUS_OBJECT_PROPERTY_TYPES_H

#include "property_base.h"

class UEnum;
class UStruct;

// A byte or an enumeration.
class UByteProperty : public UProperty {
public:
    UEnum *Enum;     // or 0 for a plain number

    UByteProperty() {}
    UByteProperty(ECppProperty, INT InOffset, FName InCategory, DWORD InFlags, UEnum *InEnum);
    void *operator new(unsigned int, UObject *InOuter, FName InName, DWORD Flags = 0)
    {
        return StaticAllocateObject(&PrivateStaticClass, InOuter, InName, Flags);
    }
    static void InternalConstructor(void *Mem);

    virtual ~UByteProperty();
    virtual void Serialize(FArchive &Ar);
    virtual INT Link(FArchive &Ar, UProperty *Prev);
    virtual UBOOL Identical(const void *A, const void *B) const;
    virtual void SerializeItem(FArchive &Ar, void *Value, INT MaxReadBytes) const;
    virtual UBOOL NetSerializeItem(FArchive &Ar, UPackageMap *Map, void *Data) const;
    virtual void ExportTextItem(TCHAR *Text, BYTE *Value, BYTE *Default, INT PortFlags) const;
    virtual const TCHAR *ImportText(const TCHAR *Buffer, BYTE *Data, INT PortFlags) const;
    virtual void CopySingleValue(void *Dest, void *Src, UObject *SuperObject);
    virtual void CopyCompleteValue(void *Dest, void *Src, UObject *SuperObject);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// A whole number.
class UIntProperty : public UProperty {
public:
    UIntProperty() {}
    UIntProperty(ECppProperty, INT InOffset, FName InCategory, DWORD InFlags);
    void *operator new(unsigned int, UObject *InOuter, FName InName, DWORD Flags = 0)
    {
        return StaticAllocateObject(&PrivateStaticClass, InOuter, InName, Flags);
    }
    static void InternalConstructor(void *Mem);

    virtual ~UIntProperty();
    virtual INT Link(FArchive &Ar, UProperty *Prev);
    virtual UBOOL Identical(const void *A, const void *B) const;
    virtual void SerializeItem(FArchive &Ar, void *Value, INT MaxReadBytes) const;
    virtual UBOOL NetSerializeItem(FArchive &Ar, UPackageMap *Map, void *Data) const;
    virtual void ExportTextItem(TCHAR *Text, BYTE *Value, BYTE *Default, INT PortFlags) const;
    virtual const TCHAR *ImportText(const TCHAR *Buffer, BYTE *Data, INT PortFlags) const;
    virtual void CopySingleValue(void *Dest, void *Src, UObject *SuperObject);
    virtual void CopyCompleteValue(void *Dest, void *Src, UObject *SuperObject);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// One bit.
class UBoolProperty : public UProperty {
public:
    BITFIELD BitMask;     // its bit in the variable

    UBoolProperty() {}
    UBoolProperty(ECppProperty, INT InOffset, FName InCategory, DWORD InFlags);
    void *operator new(unsigned int, UObject *InOuter, FName InName, DWORD Flags = 0)
    {
        return StaticAllocateObject(&PrivateStaticClass, InOuter, InName, Flags);
    }
    static void InternalConstructor(void *Mem);

    virtual ~UBoolProperty();
    virtual void Serialize(FArchive &Ar);
    virtual INT Link(FArchive &Ar, UProperty *Prev);
    virtual UBOOL Identical(const void *A, const void *B) const;
    virtual void SerializeItem(FArchive &Ar, void *Value, INT MaxReadBytes) const;
    virtual UBOOL NetSerializeItem(FArchive &Ar, UPackageMap *Map, void *Data) const;
    virtual void ExportTextItem(TCHAR *Text, BYTE *Value, BYTE *Default, INT PortFlags) const;
    virtual const TCHAR *ImportText(const TCHAR *Buffer, BYTE *Data, INT PortFlags) const;
    virtual void CopySingleValue(void *Dest, void *Src, UObject *SuperObject);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// A number.
class UFloatProperty : public UProperty {
public:
    UFloatProperty() {}
    UFloatProperty(ECppProperty, INT InOffset, FName InCategory, DWORD InFlags);
    void *operator new(unsigned int, UObject *InOuter, FName InName, DWORD Flags = 0)
    {
        return StaticAllocateObject(&PrivateStaticClass, InOuter, InName, Flags);
    }
    static void InternalConstructor(void *Mem);

    virtual ~UFloatProperty();
    virtual INT Link(FArchive &Ar, UProperty *Prev);
    virtual UBOOL Identical(const void *A, const void *B) const;
    virtual void SerializeItem(FArchive &Ar, void *Value, INT MaxReadBytes) const;
    virtual UBOOL NetSerializeItem(FArchive &Ar, UPackageMap *Map, void *Data) const;
    virtual void ExportTextItem(TCHAR *Text, BYTE *Value, BYTE *Default, INT PortFlags) const;
    virtual const TCHAR *ImportText(const TCHAR *Buffer, BYTE *Data, INT PortFlags) const;
    virtual void CopySingleValue(void *Dest, void *Src, UObject *SuperObject);
    virtual void CopyCompleteValue(void *Dest, void *Src, UObject *SuperObject);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// A reference to an object.
class UObjectProperty : public UProperty {
public:
    UClass *PropertyClass;

    UObjectProperty() {}
    UObjectProperty(ECppProperty, INT InOffset, FName InCategory, DWORD InFlags, UClass *InClass)
        : UProperty(EC_CppProperty, InOffset, InCategory, InFlags), PropertyClass(InClass) {}
    void *operator new(unsigned int, UObject *InOuter, FName InName, DWORD Flags = 0)
    {
        return StaticAllocateObject(&PrivateStaticClass, InOuter, InName, Flags);
    }
    static void InternalConstructor(void *Mem);

    virtual ~UObjectProperty();
    virtual void Serialize(FArchive &Ar);
    virtual void CleanupDestroyed(BYTE *Data);
    virtual INT Link(FArchive &Ar, UProperty *Prev);
    virtual UBOOL Identical(const void *A, const void *B) const;
    virtual void SerializeItem(FArchive &Ar, void *Value, INT MaxReadBytes) const;
    virtual UBOOL NetSerializeItem(FArchive &Ar, UPackageMap *Map, void *Data) const;
    virtual void ExportTextItem(TCHAR *Text, BYTE *Value, BYTE *Default, INT PortFlags) const;
    virtual const TCHAR *ImportText(const TCHAR *Buffer, BYTE *Data, INT PortFlags) const;
    virtual void CopySingleValue(void *Dest, void *Src, UObject *SuperObject);
    virtual void CopyCompleteValue(void *Dest, void *Src, UObject *SuperObject);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// A reference to a class.
class UClassProperty : public UObjectProperty {
public:
    UClass *MetaClass;     // the class that the value extends
    UClassProperty() {}
    static void InternalConstructor(void *Mem);

    virtual ~UClassProperty();
    virtual void Serialize(FArchive &Ar);
    virtual const TCHAR *ImportText(const TCHAR *Buffer, BYTE *Data, INT PortFlags) const;
    virtual BYTE GetID() const;

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// A name.
class UNameProperty : public UProperty {
public:
    UNameProperty() {}
    UNameProperty(ECppProperty, INT InOffset, FName InCategory, DWORD InFlags)
        : UProperty(EC_CppProperty, InOffset, InCategory, InFlags) {}
    void *operator new(unsigned int, UObject *InOuter, FName InName, DWORD Flags = 0)
    {
        return StaticAllocateObject(&PrivateStaticClass, InOuter, InName, Flags);
    }
    static void InternalConstructor(void *Mem);

    virtual ~UNameProperty();
    virtual INT Link(FArchive &Ar, UProperty *Prev);
    virtual UBOOL Identical(const void *A, const void *B) const;
    virtual void SerializeItem(FArchive &Ar, void *Value, INT MaxReadBytes) const;
    virtual void ExportTextItem(TCHAR *Text, BYTE *Value, BYTE *Default, INT PortFlags) const;
    virtual const TCHAR *ImportText(const TCHAR *Buffer, BYTE *Data, INT PortFlags) const;
    virtual void CopySingleValue(void *Dest, void *Src, UObject *SuperObject);
    virtual void CopyCompleteValue(void *Dest, void *Src, UObject *SuperObject);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// A string.
class UStrProperty : public UProperty {
public:
    UStrProperty() {}
    UStrProperty(ECppProperty, INT InOffset, FName InCategory, DWORD InFlags);
    void *operator new(unsigned int, UObject *InOuter, FName InName, DWORD Flags = 0)
    {
        return StaticAllocateObject(&PrivateStaticClass, InOuter, InName, Flags);
    }
    static void InternalConstructor(void *Mem);

    virtual ~UStrProperty();
    virtual void Serialize(FArchive &Ar);
    virtual INT Link(FArchive &Ar, UProperty *Prev);
    virtual UBOOL Identical(const void *A, const void *B) const;
    virtual void SerializeItem(FArchive &Ar, void *Value, INT MaxReadBytes) const;
    virtual void ExportTextItem(TCHAR *Text, BYTE *Value, BYTE *Default, INT PortFlags) const;
    virtual const TCHAR *ImportText(const TCHAR *Buffer, BYTE *Data, INT PortFlags) const;
    virtual void CopySingleValue(void *Dest, void *Src, UObject *SuperObject);
    virtual void DestroyValue(void *Dest);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// An array of a fixed size.
class UFixedArrayProperty : public UProperty {
public:
    UProperty *Inner;
    INT        Count;
    UFixedArrayProperty() {}
    static void InternalConstructor(void *Mem);

    virtual ~UFixedArrayProperty();
    virtual void Serialize(FArchive &Ar);
    virtual void CleanupDestroyed(BYTE *Data);
    virtual INT Link(FArchive &Ar, UProperty *Prev);
    virtual UBOOL Identical(const void *A, const void *B) const;
    virtual void SerializeItem(FArchive &Ar, void *Value, INT MaxReadBytes) const;
    virtual UBOOL NetSerializeItem(FArchive &Ar, UPackageMap *Map, void *Data) const;
    virtual void ExportTextItem(TCHAR *Text, BYTE *Value, BYTE *Default, INT PortFlags) const;
    virtual const TCHAR *ImportText(const TCHAR *Buffer, BYTE *Data, INT PortFlags) const;
    virtual void CopySingleValue(void *Dest, void *Src, UObject *SuperObject);
    virtual void DestroyValue(void *Dest);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// A dynamic array.
class UArrayProperty : public UProperty {
public:
    UProperty *Inner;     // describes one element

    UArrayProperty() {}
    UArrayProperty(ECppProperty, INT InOffset, FName InCategory, DWORD InFlags);
    void *operator new(unsigned int, UObject *InOuter, FName InName, DWORD Flags = 0)
    {
        return StaticAllocateObject(&PrivateStaticClass, InOuter, InName, Flags);
    }
    static void InternalConstructor(void *Mem);

    virtual ~UArrayProperty();
    virtual void Serialize(FArchive &Ar);
    virtual void AddCppProperty(UProperty *Property);
    virtual void CleanupDestroyed(BYTE *Data);
    virtual INT Link(FArchive &Ar, UProperty *Prev);
    virtual UBOOL Identical(const void *A, const void *B) const;
    virtual void SerializeItem(FArchive &Ar, void *Value, INT MaxReadBytes) const;
    virtual UBOOL NetSerializeItem(FArchive &Ar, UPackageMap *Map, void *Data) const;
    virtual void ExportTextItem(TCHAR *Text, BYTE *Value, BYTE *Default, INT PortFlags) const;
    virtual const TCHAR *ImportText(const TCHAR *Buffer, BYTE *Data, INT PortFlags) const;
    virtual void CopyCompleteValue(void *Dest, void *Src, UObject *SuperObject);
    virtual void DestroyValue(void *Dest);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// A map. Nothing in this version reads one.
class UMapProperty : public UProperty {
public:
    UProperty *Key;
    UProperty *Value;
    UMapProperty() {}
    static void InternalConstructor(void *Mem);

    virtual ~UMapProperty();
    virtual void Serialize(FArchive &Ar);
    virtual INT Link(FArchive &Ar, UProperty *Prev);
    virtual UBOOL Identical(const void *A, const void *B) const;
    virtual void SerializeItem(FArchive &Ar, void *Value, INT MaxReadBytes) const;
    virtual UBOOL NetSerializeItem(FArchive &Ar, UPackageMap *Map, void *Data) const;
    virtual void ExportTextItem(TCHAR *Text, BYTE *Value, BYTE *Default, INT PortFlags) const;
    virtual const TCHAR *ImportText(const TCHAR *Buffer, BYTE *Data, INT PortFlags) const;
    virtual void CopySingleValue(void *Dest, void *Src, UObject *SuperObject);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// A structure.
class UStructProperty : public UProperty {
public:
    UStruct *Struct;

    UStructProperty() {}
    UStructProperty(ECppProperty, INT InOffset, FName InCategory, DWORD InFlags, UStruct *InStruct)
        : UProperty(EC_CppProperty, InOffset, InCategory, InFlags), Struct(InStruct) {}
    void *operator new(unsigned int, UObject *InOuter, FName InName, DWORD Flags = 0)
    {
        return StaticAllocateObject(&PrivateStaticClass, InOuter, InName, Flags);
    }
    static void InternalConstructor(void *Mem);

    virtual ~UStructProperty();
    virtual void Serialize(FArchive &Ar);
    virtual void CleanupDestroyed(BYTE *Data);
    virtual INT Link(FArchive &Ar, UProperty *Prev);
    virtual UBOOL Identical(const void *A, const void *B) const;
    virtual void SerializeItem(FArchive &Ar, void *Value, INT MaxReadBytes) const;
    virtual UBOOL NetSerializeItem(FArchive &Ar, UPackageMap *Map, void *Data) const;
    virtual void ExportTextItem(TCHAR *Text, BYTE *Value, BYTE *Default, INT PortFlags) const;
    virtual const TCHAR *ImportText(const TCHAR *Buffer, BYTE *Data, INT PortFlags) const;
    virtual void CopySingleValue(void *Dest, void *Src, UObject *SuperObject);
    virtual void DestroyValue(void *Dest);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// A function together with its object.
class UDelegateProperty : public UProperty {
public:
    UFunction *Function;     // whose parameters it takes; the name is invented
    UDelegateProperty() {}
    static void InternalConstructor(void *Mem);

    virtual ~UDelegateProperty();
    virtual void Serialize(FArchive &Ar);
    virtual void CleanupDestroyed(BYTE *Data);
    virtual INT Link(FArchive &Ar, UProperty *Prev);
    virtual UBOOL Identical(const void *A, const void *B) const;
    virtual void SerializeItem(FArchive &Ar, void *Value, INT MaxReadBytes) const;
    virtual UBOOL NetSerializeItem(FArchive &Ar, UPackageMap *Map, void *Data) const;
    virtual void ExportTextItem(TCHAR *Text, BYTE *Value, BYTE *Default, INT PortFlags) const;
    virtual const TCHAR *ImportText(const TCHAR *Buffer, BYTE *Data, INT PortFlags) const;
    virtual void CopySingleValue(void *Dest, void *Src, UObject *SuperObject);
    virtual void CopyCompleteValue(void *Dest, void *Src, UObject *SuperObject);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

#endif // VERSUS_OBJECT_PROPERTY_TYPES_H
