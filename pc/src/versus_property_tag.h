// versus_property_tag.h -- the header stored before each property of a saved object
//
// The layout and the inline helper follow the units versus-vd-3b9b0 and property-tag-serialize.
#ifndef VERSUS_PROPERTY_TAG_H
#define VERSUS_PROPERTY_TAG_H

#include "versus_struct_linking.h"
#include "versus_core_names.h"

class UBoolProperty : public UProperty {
public:
    DWORD BitMask;

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UArrayProperty : public UProperty {
public:
    UProperty *Inner;

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UStructProperty : public UProperty {
public:
    UStruct *Struct;

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

#include "versus_core_property_tag.h"

#endif
