// property_text.h -- property classes whose network, text and compare members are matched
// in the versus_property_*text*.cpp and object/array_property_text.cpp files
#ifndef VERSUS_OBJECT_PROPERTY_TEXT_H
#define VERSUS_OBJECT_PROPERTY_TEXT_H

#include "../build.h"
#include "native_class_init.h"
#include "property_core.h"
#include "../core/archive_bytes.h"
#include "../core/app_memzero.h"
#include "property_types.h"

extern "C" __declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *Text);

enum { PPF_Delimited = 2 };
enum { CPF_CompactArray = 0x80000000 };

// The network's map of packages, objects and names. Slot 23 writes or reads an object reference.
class UPackageMap : public UObject {
public:
    virtual void VirtualSlot22();
    virtual UBOOL SerializeObject(FArchive &Ar, UClass *Class, UObject *&Object);
};

#endif
