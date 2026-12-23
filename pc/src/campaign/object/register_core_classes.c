// register_core_classes.c -- registration of the Core classes; each CLASS_GETTER line once.

#include "../classes/class_registration.h"
#include "../classes/class_singletons.h"
#include "../../campaign_globals.h"

CLASS_GETTER(UClass, Core)
CLASS_GETTER(UField, Core)
CLASS_GETTER(UObject, Core)
CLASS_GETTER(UStruct, Core)
#define object_system_initialized() object_system_ready
REGISTER_RUNTIME_CLASS(UEnum, UField, UStruct)

void register_UObject(void) {
    get_UObject();
    class_UObject->super_class = 0;
    class_UObject->within = class_UObject;
    class_UObject->object_class = get_UClass();
    if (object_system_ready) {
        struct RuntimeClass *actual = class_UObject->object_class;
        if (actual == get_UClass())
            class_UObject->methods->register_class(class_UObject);
    }
}

CLASS_GETTER(UFactory, Core)
REGISTER_RUNTIME_CLASS(UCommandlet, UObject, UObject)
REGISTER_RUNTIME_CLASS(ULanguage, UObject, UObject)
REGISTER_RUNTIME_CLASS(ULinker, UObject, UObject)
REGISTER_RUNTIME_CLASS(UPackage, UObject, UObject)
REGISTER_RUNTIME_CLASS(USubsystem, UObject, UObject)
REGISTER_RUNTIME_CLASS(UTextBuffer, UObject, UObject)
REGISTER_RUNTIME_CLASS(UTextBufferFactory, UFactory, UObject)
CLASS_GETTER(ULinker, Core)
REGISTER_RUNTIME_CLASS(ULinkerLoad, ULinker, UObject)
REGISTER_RUNTIME_CLASS(ULinkerSave, ULinker, UObject)
CLASS_GETTER(UPackage, Core)
CLASS_GETTER(UState, Core)
#undef object_system_initialized

void register_UClass(void) {
    struct RuntimeClass *parent = get_UState();
    if (parent != class_UClass) class_UClass->super_class = get_UState();
    else class_UClass->super_class = 0;
    class_UClass->within = get_UPackage();
    class_UClass->object_class = class_UClass;
    if (object_system_initialized() && class_UClass->object_class == class_UClass)
        class_UClass->methods->register_class(class_UClass);
}

#define object_system_initialized() object_system_ready
