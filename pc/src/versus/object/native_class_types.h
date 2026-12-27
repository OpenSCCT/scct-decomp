#ifndef VERSUS_OBJECT_NATIVE_CLASS_TYPES_H
#define VERSUS_OBJECT_NATIVE_CLASS_TYPES_H

#include "../core/name.h"
#include "../core/registration_arrays.h"
#include "../core/output_device.h"
#include "field.h"
#include "uclass.h"
#include "uclass_defaults.h"

// UStruct::UStruct
inline UStruct::UStruct(UStruct *InSuper)
    : UField(InSuper), PropertiesSize(InSuper ? InSuper->GetPropertiesSize() : 0),
      FriendlyName(GetFName()), RefLink(0) {}

class FArchive;
class FOutputDevice;
struct FFrame;
class UProperty;
class UFunction;
class ULinkerLoad;
struct FStateFrame;
struct FScriptDelegate;

class UPackageMap;

// The package registrar initializes live stock objects before they join the object table.
extern UObject *GAutoRegister;

#pragma pack(push, 4)

// The array destructors establish the element widths even where their names are open.
struct UnkType_4;
struct UnkType_8;
struct UnkType_C;

#pragma pack(pop)

#endif
