// property.h -- UProperty and the property classes, one for each kind of script variable
#ifndef CAMPAIGN_OBJECT_PROPERTY_H
#define CAMPAIGN_OBJECT_PROPERTY_H

#define UNREAL_PROPERTY_H               // this header takes the place of unreal_property.h

#include "field.h"

class FOutputDevice;

// UProperty::PropertyFlags, as the script packages and the program use them
enum {
    CPF_Edit         = 0x00000001,      // shown in the editor
    CPF_Const        = 0x00000002,
    CPF_Input        = 0x00000004,
    CPF_ExportObject = 0x00000008,
    CPF_OptionalParm = 0x00000010,
    CPF_Parm         = 0x00000020,      // a parameter of a function
    CPF_OutParm      = 0x00000040,
    CPF_SkipParm     = 0x00000080,
    CPF_ReturnParm   = 0x00000100,
    CPF_CoerceParm   = 0x00000200,
    CPF_Native       = 0x00000400,      // the program reads and writes it; never stored
    CPF_Transient    = 0x00000800,      // not stored with an object
    CPF_Config       = 0x00001000,      // kept in the configuration files
    CPF_Localized    = 0x00002000,
    CPF_NeedCtorLink = 0x00020000,      // needs construction and destruction
    CPF_NoSaveTrans  = 0x00200000       // skipped when saving; the name comes from Versus and is neutral
};

// Marks the constructors of properties that stand for members of a C++ class.
enum ECppProperty { EC_CppProperty };

// Where member Member lies in the object that a StaticConstructor function describes.
#define CPP_PROPERTY(Member) EC_CppProperty, (BYTE *)&(Member) - (BYTE *)this

// Core.Property: 0x54 bytes, 43 virtual functions
class UProperty : public UField {
public:
    UProperty() : UField(0), ArrayDim(1), NextRef(0) {}
    virtual ~UProperty() { ConditionalDestroy(); }
    // 0x3e9fa0. Joins the property to its owner. What the last text means is open.
    UProperty(ECppProperty, INT InOffset, const TCHAR *InCategory, DWORD InFlags, const TCHAR *Text5 = 0);

    // 28: gives up the references to destroyed objects in a value
    virtual void CleanupDestroyed(BYTE *Data) const;
    virtual void Link(FArchive &Ar, UProperty *Previous);                                       // 29
    virtual UBOOL Identical(const void *A, const void *B) const;                                // 30
    virtual void ExportCpp(FOutputDevice &Out, UBOOL IsLocal, UBOOL IsParm, UBOOL IsStruct) const;  // 31: 0x3ed390
    virtual void ExportCppItem(FOutputDevice &Out, UBOOL IsStruct) const;                       // 32
    virtual void SerializeItem(FArchive &Ar, void *Value, INT MaxReadBytes) const;              // 33
    virtual void ExportTextItem(TCHAR *Text, BYTE *Value, BYTE *Default, INT PortFlags) const;  // 34
    virtual const TCHAR *ImportText(const TCHAR *Buffer, BYTE *Data, INT PortFlags) const;      // 35
    // 36: 0x3ea060. Writes one element as text unless it equals the default.
    virtual UBOOL ExportText(INT ArrayElement, TCHAR *Text, BYTE *Data, BYTE *Delta, INT PortFlags) const;
    // 37: 0x3e9030, name invented. Writes one element as text.
    virtual UBOOL ExportElement(INT ArrayElement, TCHAR *Text, BYTE *Data, INT PortFlags) const;
    virtual void CopySingleValue(void *Dest, void *Src, UObject *Obj = 0) const;                // 38
    virtual void CopyCompleteValue(void *Dest, void *Src, UObject *Obj = 0) const;              // 39
    virtual void DestroyValue(void *Dest) const;                                                // 40
    virtual UBOOL HasTextForm() const;                                                          // 41: 0x3ea100, name invented
    virtual BYTE GetID() const;                                                                 // 42: 0x3ea130

    void Serialize(FArchive &Ar);       // 0x3ea000

    _WORD      ArrayDim;            // elements of a static array, otherwise 1
    _WORD      ElementSize;         // bytes of one element
    DWORD      PropertyFlags;       // CPF_ bits
    FName      Category;            // in the editor; unproved
    FName      unk_40;              // stored after the category
    _WORD      Offset;              // of the value in its owner
    UProperty *PropertyLinkNext;    // these three carry on the lists of UStruct
    UProperty *ConstructorLinkNext;
    UProperty *NextRef;

    INT GetSize() const { return ArrayDim * ElementSize; }

    DECLARE_LAZY_CLASS_IN(UProperty, L"Core")
};

// Core.ByteProperty: 0x58 bytes
class UByteProperty : public UProperty {
public:
    UByteProperty() {}
    UByteProperty(ECppProperty, INT InOffset, const TCHAR *InCategory, DWORD InFlags, UEnum *InEnum = 0)
        : UProperty(EC_CppProperty, InOffset, InCategory, InFlags), Enum(InEnum) {}
    virtual ~UByteProperty() { ConditionalDestroy(); }

    void Link(FArchive &Ar, UProperty *Previous);                                       // 0x3ea2c0
    UBOOL Identical(const void *A, const void *B) const;                                // 0x3e9160
    void ExportCppItem(FOutputDevice &Out, UBOOL IsStruct) const;                       // 0x3e9190
    void SerializeItem(FArchive &Ar, void *Value, INT MaxReadBytes) const;              // 0x3ea2e0
    void ExportTextItem(TCHAR *Text, BYTE *Value, BYTE *Default, INT PortFlags) const;  // 0x3eb0b0
    const TCHAR *ImportText(const TCHAR *Buffer, BYTE *Data, INT PortFlags) const;      // 0x3eb120
    void CopySingleValue(void *Dest, void *Src, UObject *Obj) const;                    // 0x3e9110
    void CopyCompleteValue(void *Dest, void *Src, UObject *Obj) const;                  // 0x3e9120
    void Serialize(FArchive &Ar);                                                       // 0x3ea300

    UEnum *Enum;                // the enumeration whose names it shows, or 0

    DECLARE_LAZY_CLASS_IN(UByteProperty, L"Core")
};

// Core.IntProperty: 0x54 bytes
class UIntProperty : public UProperty {
public:
    UIntProperty() {}
    UIntProperty(ECppProperty, INT InOffset, const TCHAR *InCategory, DWORD InFlags)
        : UProperty(EC_CppProperty, InOffset, InCategory, InFlags) {}
    virtual ~UIntProperty() { ConditionalDestroy(); }

    void Link(FArchive &Ar, UProperty *Previous);                                       // 0x3ea320
    UBOOL Identical(const void *A, const void *B) const;                                // 0x3e9210
    void ExportCppItem(FOutputDevice &Out, UBOOL IsStruct) const;                       // 0x3e9250
    void SerializeItem(FArchive &Ar, void *Value, INT MaxReadBytes) const;              // 0x3ea350
    void ExportTextItem(TCHAR *Text, BYTE *Value, BYTE *Default, INT PortFlags) const;  // 0x3e9270
    const TCHAR *ImportText(const TCHAR *Buffer, BYTE *Data, INT PortFlags) const;      // 0x3e9290
    void CopySingleValue(void *Dest, void *Src, UObject *Obj) const;                    // 0x3e91b0
    void CopyCompleteValue(void *Dest, void *Src, UObject *Obj) const;                  // 0x3e91c0

    DECLARE_LAZY_CLASS_IN(UIntProperty, L"Core")
};

// Core.BoolProperty: 0x58 bytes
class UBoolProperty : public UProperty {
public:
    UBoolProperty() {}
    UBoolProperty(ECppProperty, INT InOffset, const TCHAR *InCategory, DWORD InFlags)
        : UProperty(EC_CppProperty, InOffset, InCategory, InFlags), BitMask(1) {}
    virtual ~UBoolProperty() { ConditionalDestroy(); }

    void Link(FArchive &Ar, UProperty *Previous);                                       // 0x3ed7c0
    UBOOL Identical(const void *A, const void *B) const;                                // 0x3e9350
    void ExportCppItem(FOutputDevice &Out, UBOOL IsStruct) const;                       // 0x3e92e0
    void SerializeItem(FArchive &Ar, void *Value, INT MaxReadBytes) const;              // 0x3e9390
    void ExportTextItem(TCHAR *Text, BYTE *Value, BYTE *Default, INT PortFlags) const;  // 0x3e9300
    const TCHAR *ImportText(const TCHAR *Buffer, BYTE *Data, INT PortFlags) const;      // 0x3ea3a0
    void CopySingleValue(void *Dest, void *Src, UObject *Obj) const;                    // 0x3e93e0
    void Serialize(FArchive &Ar);                                                       // 0x3ea370

    BITFIELD BitMask;           // the bit of the value in its word

    DECLARE_LAZY_CLASS_IN(UBoolProperty, L"Core")
};

// Core.FloatProperty: 0x54 bytes
class UFloatProperty : public UProperty {
public:
    UFloatProperty() {}
    UFloatProperty(ECppProperty, INT InOffset, const TCHAR *InCategory, DWORD InFlags)
        : UProperty(EC_CppProperty, InOffset, InCategory, InFlags) {}
    virtual ~UFloatProperty() { ConditionalDestroy(); }

    void Link(FArchive &Ar, UProperty *Previous);                                       // 0x3ea4c0
    UBOOL Identical(const void *A, const void *B) const;                                // 0x3e9460
    void ExportCppItem(FOutputDevice &Out, UBOOL IsStruct) const;                       // 0x3e94b0
    void SerializeItem(FArchive &Ar, void *Value, INT MaxReadBytes) const;              // 0x3e9490
    void ExportTextItem(TCHAR *Text, BYTE *Value, BYTE *Default, INT PortFlags) const;  // 0x3e94d0
    const TCHAR *ImportText(const TCHAR *Buffer, BYTE *Data, INT PortFlags) const;      // 0x3e9500
    void CopySingleValue(void *Dest, void *Src, UObject *Obj) const;                    // 0x3e9400
    void CopyCompleteValue(void *Dest, void *Src, UObject *Obj) const;                  // 0x3e9410

    DECLARE_LAZY_CLASS_IN(UFloatProperty, L"Core")
};

// Core.ObjectProperty: 0x58 bytes
class UObjectProperty : public UProperty {
public:
    virtual ~UObjectProperty() { ConditionalDestroy(); }
    void CleanupDestroyed(BYTE *Data) const;                                            // 0x3e9550
    void Link(FArchive &Ar, UProperty *Previous);                                       // 0x3ea4f0
    UBOOL Identical(const void *A, const void *B) const;                                // 0x3e95b0
    void ExportCppItem(FOutputDevice &Out, UBOOL IsStruct) const;                       // 0x3e9610
    void SerializeItem(FArchive &Ar, void *Value, INT MaxReadBytes) const;              // 0x3e95f0
    void ExportTextItem(TCHAR *Text, BYTE *Value, BYTE *Default, INT PortFlags) const;  // 0x3eb680
    const TCHAR *ImportText(const TCHAR *Buffer, BYTE *Data, INT PortFlags) const;      // 0x3eb6d0
    void CopySingleValue(void *Dest, void *Src, UObject *Obj) const;                    // 0x3e95a0
    void CopyCompleteValue(void *Dest, void *Src, UObject *Obj) const;                  // 0x3ea530
    void Serialize(FArchive &Ar);                                                       // 0x3ea610

    class UClass *PropertyClass;     // the class of the objects it holds

    DECLARE_LAZY_CLASS_IN(UObjectProperty, L"Core")
};

// Core.ClassProperty: 0x5c bytes
class UClassProperty : public UObjectProperty {
public:
    virtual ~UClassProperty() { ConditionalDestroy(); }
    const TCHAR *ImportText(const TCHAR *Buffer, BYTE *Data, INT PortFlags) const;      // 0x3eb9f0
    BYTE GetID() const;                                                                 // 0x3eaf50
    void Serialize(FArchive &Ar);                                                       // 0x3ea630

    class UClass *MetaClass;         // the class that the classes it holds descend from

    DECLARE_LAZY_CLASS_IN(UClassProperty, L"Core")
};

// Core.NameProperty: 0x54 bytes
class UNameProperty : public UProperty {
public:
    UNameProperty() {}
    UNameProperty(ECppProperty, INT InOffset, const TCHAR *InCategory, DWORD InFlags)
        : UProperty(EC_CppProperty, InOffset, InCategory, InFlags) {}
    virtual ~UNameProperty() { ConditionalDestroy(); }

    void Link(FArchive &Ar, UProperty *Previous);                                       // 0x3ea660
    UBOOL Identical(const void *A, const void *B) const;                                // 0x3ea690
    void ExportCppItem(FOutputDevice &Out, UBOOL IsStruct) const;                       // 0x3e9700
    void SerializeItem(FArchive &Ar, void *Value, INT MaxReadBytes) const;              // 0x3e96e0
    void ExportTextItem(TCHAR *Text, BYTE *Value, BYTE *Default, INT PortFlags) const;  // 0x3eba70
    const TCHAR *ImportText(const TCHAR *Buffer, BYTE *Data, INT PortFlags) const;      // 0x3ea6b0
    void CopySingleValue(void *Dest, void *Src, UObject *Obj) const;                    // 0x3e9680
    void CopyCompleteValue(void *Dest, void *Src, UObject *Obj) const;                  // 0x3e9690

    DECLARE_LAZY_CLASS_IN(UNameProperty, L"Core")
};

// Core.StrProperty: 0x54 bytes
class UStrProperty : public UProperty {
public:
    UStrProperty() {}
    UStrProperty(ECppProperty, INT InOffset, const TCHAR *InCategory, DWORD InFlags)
        : UProperty(EC_CppProperty, InOffset, InCategory, InFlags) {}
    virtual ~UStrProperty() { ConditionalDestroy(); }

    void Link(FArchive &Ar, UProperty *Previous);                                       // 0x3ea730
    UBOOL Identical(const void *A, const void *B) const;                                // 0x3ea770
    void ExportCppItem(FOutputDevice &Out, UBOOL IsStruct) const;                       // 0x3e9740
    void SerializeItem(FArchive &Ar, void *Value, INT MaxReadBytes) const;              // 0x3e9720
    void ExportTextItem(TCHAR *Text, BYTE *Value, BYTE *Default, INT PortFlags) const;  // 0x3ea7d0
    const TCHAR *ImportText(const TCHAR *Buffer, BYTE *Data, INT PortFlags) const;      // 0x3ea830
    void CopySingleValue(void *Dest, void *Src, UObject *Obj) const;                    // 0x3ebc30
    void DestroyValue(void *Dest) const;                                                // 0x3ed740
    void Serialize(FArchive &Ar);                                                       // 0x3ea7c0

    DECLARE_LAZY_CLASS_IN(UStrProperty, L"Core")
};

// Core.FixedArrayProperty: 0x5c bytes
class UFixedArrayProperty : public UProperty {
public:
    virtual ~UFixedArrayProperty() { ConditionalDestroy(); }
    void CleanupDestroyed(BYTE *Data) const;                                            // 0x3ea8c0
    void Link(FArchive &Ar, UProperty *Previous);                                       // 0x3ea900
    UBOOL Identical(const void *A, const void *B) const;                                // 0x3e9760
    void ExportCppItem(FOutputDevice &Out, UBOOL IsStruct) const;                       // 0x3e9810
    void SerializeItem(FArchive &Ar, void *Value, INT MaxReadBytes) const;              // 0x3e97c0
    void ExportTextItem(TCHAR *Text, BYTE *Value, BYTE *Default, INT PortFlags) const;  // 0x3e9840
    const TCHAR *ImportText(const TCHAR *Buffer, BYTE *Data, INT PortFlags) const;      // 0x3e98e0
    void CopySingleValue(void *Dest, void *Src, UObject *Obj) const;                    // 0x3e99a0
    void DestroyValue(void *Dest) const;                                                // 0x3e9a00
    void Serialize(FArchive &Ar);                                                       // 0x3ea960

    UProperty *Inner;
    INT Count;

    DECLARE_LAZY_CLASS_IN(UFixedArrayProperty, L"Core")
};

// Core.ArrayProperty: 0x58 bytes
class UArrayProperty : public UProperty {
public:
    virtual ~UArrayProperty() { ConditionalDestroy(); }
    void CleanupDestroyed(BYTE *Data) const;                                            // 0x3ea990
    void Link(FArchive &Ar, UProperty *Previous);                                       // 0x3eaa00
    UBOOL Identical(const void *A, const void *B) const;                                // 0x3eaa50
    void ExportCppItem(FOutputDevice &Out, UBOOL IsStruct) const;                       // 0x3e9a40
    void SerializeItem(FArchive &Ar, void *Value, INT MaxReadBytes) const;              // 0x3ec8d0
    void ExportTextItem(TCHAR *Text, BYTE *Value, BYTE *Default, INT PortFlags) const;  // 0x3eab30
    const TCHAR *ImportText(const TCHAR *Buffer, BYTE *Data, INT PortFlags) const;      // 0x3ec970
    void CopySingleValue(void *Dest, void *Src, UObject *Obj) const;                    // 0x3e9070
    void CopyCompleteValue(void *Dest, void *Src, UObject *Obj) const;                  // 0x3eca90
    void DestroyValue(void *Dest) const;                                                // 0x3ebe70
    void Serialize(FArchive &Ar);                                                       // 0x3eab10

    UProperty *Inner;           // the property of one element

    DECLARE_LAZY_CLASS_IN(UArrayProperty, L"Core")
};

// Core.MapProperty: 0x5c bytes
class UMapProperty : public UProperty {
public:
    virtual ~UMapProperty() { ConditionalDestroy(); }
    void Link(FArchive &Ar, UProperty *Previous);                                       // 0x3eac50
    UBOOL Identical(const void *A, const void *B) const;                                // 0x3e9aa0
    void ExportCppItem(FOutputDevice &Out, UBOOL IsStruct) const;                       // 0x3e9ac0
    void SerializeItem(FArchive &Ar, void *Value, INT MaxReadBytes) const;              // 0x3e9ab0
    void ExportTextItem(TCHAR *Text, BYTE *Value, BYTE *Default, INT PortFlags) const;  // 0x3e9b10
    const TCHAR *ImportText(const TCHAR *Buffer, BYTE *Data, INT PortFlags) const;      // 0x3e9b20
    void CopySingleValue(void *Dest, void *Src, UObject *Obj) const;                    // 0x3e9b30
    void DestroyValue(void *Dest) const;                                                // 0x3e9b40
    void Serialize(FArchive &Ar);                                                       // 0x3eacc0

    UProperty *Key;
    UProperty *Value;

    DECLARE_LAZY_CLASS_IN(UMapProperty, L"Core")
};

// Core.StructProperty: 0x58 bytes
class UStructProperty : public UProperty {
public:
    virtual ~UStructProperty() { ConditionalDestroy(); }
    void CleanupDestroyed(BYTE *Data) const;                                            // 0x3e9b50
    void Link(FArchive &Ar, UProperty *Previous);                                       // 0x3eacf0
    UBOOL Identical(const void *A, const void *B) const;                                // 0x3ecc40
    void ExportCppItem(FOutputDevice &Out, UBOOL IsStruct) const;                       // 0x3e9b90
    void SerializeItem(FArchive &Ar, void *Value, INT MaxReadBytes) const;              // 0x3ead60
    void ExportTextItem(TCHAR *Text, BYTE *Value, BYTE *Default, INT PortFlags) const;  // 0x3ecd00
    const TCHAR *ImportText(const TCHAR *Buffer, BYTE *Data, INT PortFlags) const;      // 0x3eced0
    void CopySingleValue(void *Dest, void *Src, UObject *Obj) const;                    // 0x3ed2a0
    void DestroyValue(void *Dest) const;                                                // 0x3e9bc0
    void Serialize(FArchive &Ar);                                                       // 0x3eadd0

    UStruct *Struct;            // the structure it holds

    DECLARE_LAZY_CLASS_IN(UStructProperty, L"Core")
};

#endif // CAMPAIGN_OBJECT_PROPERTY_H
