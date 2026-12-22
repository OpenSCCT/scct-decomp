// versus_shader_bitmap_diffuse.cpp -- UShader asks its diffuse bitmap through any modifiers
#include "versus_script_object_types.h"

inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    for (UField *Super = Class; Super; Super = Super->SuperField) {
        if (Super == SomeBase)
            return 1;
    }
    return 0;
}

template<class T> inline T *Cast(UObject *Object)
{
    return Object && Object->IsA(T::StaticClass()) ? (T *)Object : 0;
}

// Engine.Material: 0x4c bytes, 35 virtual functions
class UMaterial : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual INT MaterialUSize();
    virtual INT MaterialVSize();
    virtual UBOOL RequiresSorting();
    virtual void VirtualSlot29();
    virtual BYTE RequiredUVStreams();
    virtual void VirtualSlot31();
    virtual UBOOL VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();

    BYTE unk_28[0x24];
};

class UBitmapMaterial : public UMaterial {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UModifier : public UMaterial {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
    UMaterial *Material; // +0x4c
};

enum EOutputBlending { OB_Normal, OB_Masked };

class UShader : public UMaterial {
public:
    virtual UBOOL VirtualSlot32();

    UMaterial *Diffuse;              // +0x4c
    UMaterial *Opacity;              // +0x50
    UMaterial *Specular;             // +0x54
    UMaterial *SpecularityMask;      // +0x58
    UMaterial *SelfIllumination;     // +0x5c
    UMaterial *SelfIlluminationMask; // +0x60
    UMaterial *Detail;               // +0x64
    FLOAT DetailScale;               // +0x68
    BYTE OutputBlending;             // +0x6c
};

// FAKEMATCH: the original is Cast<UModifier>; this copy keeps the first use below out of line. The
// name is invented.
__declspec(noinline) UModifier *FindModifier(UObject *Object)
{
    return Object && Object->IsA(UModifier::StaticClass()) ? (UModifier *)Object : 0;
}

// Whether a material is one bitmap, seen directly or through modifiers. The name is invented.
__forceinline UBOOL ShowsOneBitmap(UMaterial *Material)
{
    if (!Material)
        return 0;
    if (Material->IsA(UBitmapMaterial::StaticClass()))
        return 1;
    UModifier *Modifier = FindModifier(Material);
    while (Modifier) {
        UMaterial *Next = Modifier->Material;
        UBitmapMaterial *Bitmap = Cast<UBitmapMaterial>(Next);
        Modifier = Cast<UModifier>(Next);
        if (!Modifier && Bitmap)
            return 1;
    }
    return 0;
}

// UShader::VirtualSlot32: a shader whose picture is one bitmap passes the question on to it.
UBOOL UShader::VirtualSlot32()
{
    if (OutputBlending != OB_Normal && OutputBlending != OB_Masked)
        return 0;
    if (Opacity && Opacity != Diffuse)
        return 0;
    return ShowsOneBitmap(Diffuse) ? Diffuse->VirtualSlot32() : 0;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void *operator new(unsigned int Size, void *Where) { return Where; }
void Driver_Shader(void *Where)
{
    Escape(&UBitmapMaterial::PrivateStaticClass);
    Escape(&UModifier::PrivateStaticClass);
    Escape(new (Where) UShader);
}
