// versus_object_casts.cpp -- checked casts from UObject to a property, package or class type
//
// Each function is one instantiation of the engine's Cast template: it follows the super-class
// chain of the object's class and returns the object, or 0 when it is not of the asked type.

#include "versus_core_objects.h"

#define DECLARE_CAST_TARGET(Name)                                  \
    class Name : public UObject {                                  \
    public:                                                        \
        static UClass PrivateStaticClass;                          \
        static UClass *StaticClass() { return &PrivateStaticClass; } \
    };

DECLARE_CAST_TARGET(UArrayProperty)
DECLARE_CAST_TARGET(UObjectProperty)
DECLARE_CAST_TARGET(UStructProperty)
DECLARE_CAST_TARGET(UFloatProperty)
DECLARE_CAST_TARGET(UIntProperty)
DECLARE_CAST_TARGET(UBoolProperty)
DECLARE_CAST_TARGET(UNameProperty)

template UArrayProperty *Cast<UArrayProperty>(UObject *Src);
template UObjectProperty *Cast<UObjectProperty>(UObject *Src);
template UStructProperty *Cast<UStructProperty>(UObject *Src);
template UFloatProperty *Cast<UFloatProperty>(UObject *Src);
template UIntProperty *Cast<UIntProperty>(UObject *Src);
template UBoolProperty *Cast<UBoolProperty>(UObject *Src);
template UNameProperty *Cast<UNameProperty>(UObject *Src);
template UPackage *Cast<UPackage>(UObject *Src);
template UClass *Cast<UClass>(UObject *Src);

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_Casts(UObject **Objects)
{
#define USE_CAST(T)               \
    Escape(Cast<T>(Objects[0]));  \
    Escape(Cast<T>(Objects[1]));  \
    Escape(Cast<T>(Objects[2]));  \
    Escape(Cast<T>(Objects[3]));
    USE_CAST(UArrayProperty)
    USE_CAST(UObjectProperty)
    USE_CAST(UStructProperty)
    USE_CAST(UFloatProperty)
    USE_CAST(UIntProperty)
    USE_CAST(UBoolProperty)
    USE_CAST(UNameProperty)
    USE_CAST(UPackage)
    USE_CAST(UClass)
}
