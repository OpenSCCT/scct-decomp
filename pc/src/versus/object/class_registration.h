// class_registration.h -- how a package's registrar constructs its UClass objects
#ifndef VERSUS_OBJECT_CLASS_REGISTRATION_H
#define VERSUS_OBJECT_CLASS_REGISTRATION_H

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/name.h"
#include "../core/guid.h"
#include "object.h"

class UObject;
typedef void (UObject::*StaticConstructorType)();

class UClass
{
public:
    UClass(ENativeConstructor, DWORD Size, DWORD ClassFlags, UClass *BaseClass,
           UClass *WithinClass, FGuid Guid, FName Name, FName Package, FName Config,
           DWORD ObjectFlags, void (*Constructor)(void *), StaticConstructorType StaticConstructor);
};

enum { NativeClassObjectFlags = 0x04084004 };

// Each callback initializes the class named by the registration; inherited static constructors
// remain inherited here. The sizes are the values passed to the retail UClass constructor.
#define REGISTER_CLASS(type, size, flags, base, within, name, package) \
    new (&type::PrivateStaticClass) UClass(EC_NativeConstructor, size, flags, \
        &base::PrivateStaticClass, &within::PrivateStaticClass, FGuid(0, 0, 0, 0), name, \
        package, type::StaticConfigName(), NativeClassObjectFlags, type::InternalConstructor, \
        (StaticConstructorType)&type::StaticConstructor)

#endif
