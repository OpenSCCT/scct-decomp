// versus_property_text.h -- property classes whose network, text and compare members are matched
// in the versus_property_*text*.cpp and versus_array_property_text.cpp files
#ifndef VERSUS_PROPERTY_TEXT_H
#define VERSUS_PROPERTY_TEXT_H

#include "versus_build.h"
#include "versus_native_class_init.h"
#include "versus_property.h"
#include "versus_archive.h"
#include "versus_app_memzero.h"

extern "C" __declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *Text);

enum { PPF_Delimited = 2 };
enum { CPF_CompactArray = 0x80000000 };

// The network's map of packages, objects and names. Slot 23 writes or reads an object reference.
class UPackageMap : public UObject {
public:
    virtual void VirtualSlot22();
    virtual UBOOL SerializeObject(FArchive &Ar, UClass *Class, UObject *&Object);
};

class UBoolProperty : public UProperty {
public:
    DWORD BitMask;
    virtual UBOOL NetSerializeItem(FArchive &Ar, UPackageMap *Map, void *Data) const;
};

class UObjectProperty : public UProperty {
public:
    UClass *PropertyClass;
    virtual UBOOL NetSerializeItem(FArchive &Ar, UPackageMap *Map, void *Data) const;
};

class UFixedArrayProperty : public UProperty {
public:
    UProperty *Inner;
    INT Count;
    virtual const TCHAR *ImportText(const TCHAR *Buffer, BYTE *Data, INT PortFlags) const;
};

class UArrayProperty : public UProperty {
public:
    UProperty *Inner;
    virtual UBOOL Identical(const void *A, const void *B) const;
    virtual void ExportTextItem(TCHAR *Text, BYTE *Value, BYTE *Default, INT PortFlags) const;
    virtual const TCHAR *ImportText(const TCHAR *Buffer, BYTE *Data, INT PortFlags) const;
};

#endif
