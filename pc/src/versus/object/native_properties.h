#ifndef VERSUS_OBJECT_NATIVE_PROPERTIES_H
#define VERSUS_OBJECT_NATIVE_PROPERTIES_H

#include "../build.h"
#include "native_class_init.h"

#include "property_core.h"
#include "property_types.h"

#define DECLARE_NATIVE_PROPERTY(Type) \
    static UClass PrivateStaticClass; \
    void *operator new(unsigned int, UObject *InOuter, FName InName, DWORD Flags = 0) { \
        return StaticAllocateObject(&PrivateStaticClass, InOuter, InName, Flags); \
    } \
    virtual ~Type(); \
    Type(ECppProperty, INT InOffset, FName InCategory, DWORD InFlags)

class UEnum : public UField {
public:
    static UClass PrivateStaticClass;
    TArray<FName> Names;
    UEnum(UField *InSuper);
    virtual ~UEnum();
    void *operator new(unsigned int, UObject *InOuter, FName InName, DWORD Flags = 0) {
        return StaticAllocateObject(&PrivateStaticClass, InOuter, InName, Flags);
    }
};

#include "../script/script_delegate.h"

#undef DECLARE_NATIVE_PROPERTY
#endif
