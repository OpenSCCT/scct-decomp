// composite_materials.cpp -- the materials that put several others together: shader, combiner, pixel shader
#include "../object/package.h"
#include "material.h"
#include "textures.h"

// Marks the package that holds an object as changed. Every caller has it in line; the name is invented.
__forceinline void MarkOutermostDirty(UObject *Object)
{
    while (Object->GetOuter())
        Object = Object->GetOuter();
    if (Object->IsA(UPackage::StaticClass()))
        ((UPackage *)Object)->bDirty = 1;
}

// Adds its material. Vtable slot 24 of UShader; the name is invented.
void UShader::GetReferences(TArray<FMaterialReference> &References)
{
    FMaterialReference *Reference = new (References) FMaterialReference;
    Reference->Class = UMaterial::StaticClass();
    Reference->Object = Diffuse;
}

// The width of the first material it has. Vtable slot 25 of UShader, the native of that name.
INT UShader::MaterialUSize()
{
    if (Diffuse)
        return Diffuse->MaterialUSize();
    if (SelfIllumination)
        return SelfIllumination->MaterialUSize();
    return 0;
}

// The height of the first material it has. Vtable slot 26 of UShader, the native of that name.
INT UShader::MaterialVSize()
{
    if (Diffuse)
        return Diffuse->MaterialVSize();
    if (SelfIllumination)
        return SelfIllumination->MaterialVSize();
    return 0;
}

// Adds the streamed textures of its materials. Vtable slot 28 of UShader; the name is invented.
void UShader::CollectStreamedTextures(TArray<UTexture *> &Textures)
{
    if (Diffuse)
        Diffuse->CollectStreamedTextures(Textures);
    if (Opacity)
        Opacity->CollectStreamedTextures(Textures);
    if (Specular)
        Specular->CollectStreamedTextures(Textures);
    if (SpecularityMask)
        SpecularityMask->CollectStreamedTextures(Textures);
    if (SelfIllumination)
        SelfIllumination->CollectStreamedTextures(Textures);
    if (SelfIlluminationMask)
        SelfIlluminationMask->CollectStreamedTextures(Textures);
    if (Detail)
        Detail->CollectStreamedTextures(Textures);
}

// Marks its package as changed. Vtable slot 16 of UObject.
void UShader::PostEditChange()
{
    UObject::PostEditChange();
    MarkOutermostDirty(this);
}

// Adds its materials. Vtable slot 24 of UCombiner; the name is invented.
void UCombiner::GetReferences(TArray<FMaterialReference> &References)
{
    FMaterialReference *Reference = new (References) FMaterialReference;
    Reference->Class = UMaterial::StaticClass();
    Reference->Object = Material1;
    Reference = new (References) FMaterialReference;
    Reference->Class = UMaterial::StaticClass();
    Reference->Object = Material2;
    Reference = new (References) FMaterialReference;
    Reference->Class = UMaterial::StaticClass();
    Reference->Object = Mask;
}

// Marks its package as changed. Vtable slot 16 of UObject.
void UCombiner::PostEditChange()
{
    UObject::PostEditChange();
    MarkOutermostDirty(this);
}

// Adds its material. Vtable slot 24 of UPixelShaderMaterial; the name is invented.
void UPixelShaderMaterial::GetReferences(TArray<FMaterialReference> &References)
{
    FMaterialReference *Reference = new (References) FMaterialReference;
    Reference->Class = UMaterial::StaticClass();
    Reference->Object = Base;
}

// The width of the first material it has. Vtable slot 25 of UPixelShaderMaterial, the native of that name.
INT UPixelShaderMaterial::MaterialUSize()
{
    if (Base)
        return Base->MaterialUSize();
    if (Normal)
        return Normal->MaterialUSize();
    if (Mask)
        return Mask->MaterialUSize();
    return 0;
}

// The height of the first material it has. Vtable slot 26 of UPixelShaderMaterial, the native of that name.
INT UPixelShaderMaterial::MaterialVSize()
{
    if (Base)
        return Base->MaterialVSize();
    if (Normal)
        return Normal->MaterialVSize();
    if (Mask)
        return Mask->MaterialVSize();
    return 0;
}

// The bitmap of its base. Vtable slot 27 of UPixelShaderMaterial; the name is invented.
UBitmapMaterial *UPixelShaderMaterial::GetSimpleBitmap(UBOOL &Glows, UBOOL &Unlit, UBOOL &TwoSided, UBOOL &Masked,
                                                       BYTE &AlphaRef, UBOOL &Blended)
{
    return Cast<UBitmapMaterial>(Base);
}

// Marks its package as changed. Vtable slot 16 of UObject.
void UPixelShaderMaterial::PostEditChange()
{
    UObject::PostEditChange();
    MarkOutermostDirty(this);
}
