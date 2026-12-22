// versus_magma_image_load.h -- the engine's image of a Magma page and the texture it shows
//
// Class and member names of the Magma library are invented; they follow their roles.
#ifndef VERSUS_MAGMA_IMAGE_LOAD_H
#define VERSUS_MAGMA_IMAGE_LOAD_H

#include "unreal_types.h"

class MagmaPage;
class UClass;
class UPackageMap;

class UObject {
public:
    virtual ~UObject();

    UBOOL IsA(UClass *SomeBase) const;
    static UObject *StaticLoadObject(UClass *ObjectClass, UObject *InOuter, const TCHAR *InName,
        const TCHAR *Filename, DWORD LoadFlags, UPackageMap *Sandbox);

    BYTE unk_04[0x20];
    UClass *Class;              // 0x24
};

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
    virtual void unk_vf04();
    virtual void unk_vf08();
    virtual void unk_vf0c();
    virtual void unk_vf10();
    virtual void unk_vf14();
    virtual void unk_vf18();
    virtual void unk_vf1c();
    virtual void unk_vf20();
    virtual void unk_vf24();
    virtual void unk_vf28();
    virtual void unk_vf2c();
    virtual void unk_vf30();
    virtual void unk_vf34();
    virtual void unk_vf38();
    virtual void unk_vf3c();
    virtual void unk_vf40();
    virtual void unk_vf44();
    virtual void unk_vf48();
    virtual void unk_vf4c();
    virtual void unk_vf50();
    virtual void unk_vf54();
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

// The part of the image that the library uses.
struct MagmaRegion {
    MagmaRegion(_WORD Width, _WORD Height) : Left(0), Right(Width), Top(0), Bottom(Height) {}

    _WORD Left, Right, Top, Bottom;
};

// The engine's image; its vtable is at 0x10c032e4.
class FMagmaImage {
public:
    virtual void Load(MagmaPage *Page, INT unk_04, const char *Path);

    void SetMaterial(UMaterial *InMaterial);

    BYTE unk_04[0x20];
    MagmaRegion Region;         // 0x24
    UMaterial *Material;        // 0x2c
};

#endif
