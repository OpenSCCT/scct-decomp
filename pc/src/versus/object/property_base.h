// property_base.h -- UProperty, a variable of a script type
#ifndef VERSUS_OBJECT_PROPERTY_BASE_H
#define VERSUS_OBJECT_PROPERTY_BASE_H

#include "../core/integer_types.h"
#include "field.h"

enum ECppProperty { EC_CppProperty };

class UProperty : public UField {
public:
    SWORD      ArrayDim;                // elements; 1 without a fixed array
    SWORD      ElementSize;             // bytes of one element
    DWORD      PropertyFlags;
    FName      Category;                // in the editor
    INT        Offset;                  // in the object
    // The next property of each list of UStruct.
    UProperty *PropertyLinkNext;
    UProperty *ConfigLinkNext;
    UProperty *ConstructorLinkNext;
    UProperty *NextRef;
    // For properties that are sent over the network.
    UProperty *RepOwner;                // the property that holds the condition
    _WORD      RepOffset;               // of the condition in the owner's Script
    _WORD      RepIndex;

    UProperty() : UField(0), ArrayDim(1), NextRef(0) {}
    UProperty(ECppProperty, INT InOffset, FName InCategory, DWORD InFlags);
    static void InternalConstructor(void *Mem);

    virtual ~UProperty();
    virtual void Serialize(FArchive &Ar);
    virtual void CleanupDestroyed(BYTE *Data);
    virtual INT Link(FArchive &Ar, UProperty *Prev);
    virtual UBOOL Identical(const void *A, const void *B) const = 0;
    virtual void SerializeItem(FArchive &Ar, void *Value, INT MaxReadBytes) const = 0;
    virtual UBOOL NetSerializeItem(FArchive &Ar, UPackageMap *Map, void *Data) const;
    virtual void ExportTextItem(TCHAR *Text, BYTE *Value, BYTE *Default, INT PortFlags) const = 0;
    virtual const TCHAR *ImportText(const TCHAR *Buffer, BYTE *Data, INT PortFlags) const;
    virtual UBOOL ExportText(INT ArrayIndex, TCHAR *Text, BYTE *Data, BYTE *Delta, INT PortFlags) const;
    virtual void CopySingleValue(void *Dest, void *Src, UObject *SuperObject = 0);
    virtual void CopyCompleteValue(void *Dest, void *Src, UObject *SuperObject = 0);
    virtual void DestroyValue(void *Dest);
    virtual UBOOL Port() const;
    virtual BYTE GetID() const;

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    INT GetSize() const { return ArrayDim * ElementSize; }
    // Whether one element is the same in two objects; a missing object holds zeros.
    UBOOL Matches(const void *A, const void *B, INT ArrayIndex) const
    {
        INT Place = Offset + ArrayIndex * ElementSize;
        return Identical((const BYTE *)A + Place, B ? (const BYTE *)B + Place : 0);
    }
};

#endif // VERSUS_OBJECT_PROPERTY_BASE_H
