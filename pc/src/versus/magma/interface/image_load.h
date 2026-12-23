// image_load.h -- the engine's image of a Magma page and the texture it shows
//
// Class and member names of the Magma library are invented; they follow their roles.
#ifndef VERSUS_MAGMA_INTERFACE_IMAGE_LOAD_H
#define VERSUS_MAGMA_INTERFACE_IMAGE_LOAD_H

#include "image.h"
#include "../../object/object.h"

class UClass;
class UPackageMap;

class UClass : public UObject {
public:
    UClass *SuperField;         // 0x28
};

inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    for (UClass *TempClass = Class; TempClass; TempClass = TempClass->SuperField) {
        if (TempClass == SomeBase)
            return 1;
    }
    return 0;
}

template <class T>
inline T *Cast(UObject *Source)
{
    return Source && Source->IsA(T::StaticClass()) ? (T *)Source : 0;
}

class UMaterial : public UObject {
public:
    virtual void unk_vf58();
    virtual void unk_vf5c();
    virtual void unk_vf60();
    virtual void unk_vf64();
    virtual INT MaterialUSize();    // 0x68
    virtual INT MaterialVSize();    // 0x6c
};

class UTexture : public UMaterial {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

#endif
