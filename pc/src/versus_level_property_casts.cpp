// versus_level_property_casts.cpp -- the property casts ULevel::Exec uses
#include "versus_build.h"
#include "versus_native_class_init.h"

// Returns the object when its class is T or derives from it, otherwise null.
template<class T> T *Cast(UObject *Object)
{
    if (Object) {
        for (UField *Type = Object->GetClass(); Type; Type = Type->SuperField)
            if (Type == T::StaticClass())
                return (T *)Object;
    }
    return 0;
}

class UByteProperty : public UObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UClassProperty : public UObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UStrProperty : public UObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UFixedArrayProperty : public UObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UMapProperty : public UObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// Scaffolding for the link, not part of the unit.
INT Driver_f84b0(UObject **Properties)
{
    INT Kind = 0;
    if (Cast<UByteProperty>(Properties[0]))
        Kind += 1;
    if (Cast<UClassProperty>(Properties[1]))
        Kind += 2;
    if (Cast<UStrProperty>(Properties[2]))
        Kind += 4;
    if (Cast<UFixedArrayProperty>(Properties[3]))
        Kind += 8;
    if (Cast<UMapProperty>(Properties[4]))
        Kind += 16;
    return Kind;
}
