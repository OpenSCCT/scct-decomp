// modifiers.cpp -- the materials that change another material: glow, final blend and moving textures
#include "../engine/engine_clock.h"
#include "../math/core_math.h"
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

// Adds its material. Vtable slot 24 of UModifier; the name is invented.
void UModifier::GetReferences(TArray<FMaterialReference> &References)
{
    FMaterialReference *Reference = new (References) FMaterialReference;
    Reference->Class = UMaterial::StaticClass();
    Reference->Object = Material;
}

// The width of its material. Vtable slot 25 of UModifier, the native of that name.
INT UModifier::MaterialUSize()
{
    if (Material)
        return Material->MaterialUSize();
    return 0;
}

// The height of its material. Vtable slot 26 of UModifier, the native of that name.
INT UModifier::MaterialVSize()
{
    if (Material)
        return Material->MaterialVSize();
    return 0;
}

// The bitmap of its material. Vtable slot 27 of UModifier; the name is invented.
UBitmapMaterial *UModifier::GetSimpleBitmap(UBOOL &Glows, UBOOL &Unlit, UBOOL &TwoSided, UBOOL &Masked,
                                            BYTE &AlphaRef, UBOOL &Blended)
{
    if (Material)
        return Material->GetSimpleBitmap(Glows, Unlit, TwoSided, Masked, AlphaRef, Blended);
    return 0;
}

// Adds the streamed textures of its material. Vtable slot 28 of UModifier; the name is invented.
void UModifier::CollectStreamedTextures(TArray<UTexture *> &Textures)
{
    if (Material)
        Material->CollectStreamedTextures(Textures);
}

// Adds the materials of its material. Vtable slot 29 of UModifier; the name is invented.
void UModifier::CollectMaterials(TArray<UMaterial *> &Materials)
{
    if (Material)
        Material->CollectMaterials(Materials);
}

// Marks its package as changed. Vtable slot 16 of UObject.
void UModifier::PostEditChange()
{
    UObject::PostEditChange();
    MarkOutermostDirty(this);
}

// The width of its material. Vtable slot 25 of UTexModifier, the native of that name.
INT UTexModifier::MaterialUSize()
{
    INT Size = 0;
    if (Material)
        Size = Material->MaterialUSize();
    return Size;
}

// The height of its material. Vtable slot 26 of UTexModifier, the native of that name.
INT UTexModifier::MaterialVSize()
{
    INT Size = 0;
    if (Material)
        Size = Material->MaterialVSize();
    return Size;
}

// The bitmap of its material, which glows. Vtable slot 27 of UEGlow; the name is invented.
UBitmapMaterial *UEGlow::GetSimpleBitmap(UBOOL &Glows, UBOOL &Unlit, UBOOL &TwoSided, UBOOL &Masked,
                                         BYTE &AlphaRef, UBOOL &Blended)
{
    if (bUnlit)
        Unlit = bUnlit;
    Glows = 1;
    if (Material)
        return Material->GetSimpleBitmap(Glows, Unlit, TwoSided, Masked, AlphaRef, Blended);
    return 0;
}

// Adds the streamed textures of its material. Vtable slot 28 of UEGlow; the name is invented.
void UEGlow::CollectStreamedTextures(TArray<UTexture *> &Textures)
{
    if (GlowMaterial)
        GlowMaterial->CollectStreamedTextures(Textures);
}

// Adds the materials of its material. Vtable slot 29 of UEGlow; the name is invented.
void UEGlow::CollectMaterials(TArray<UMaterial *> &Materials)
{
    if (GlowMaterial)
        GlowMaterial->CollectMaterials(Materials);
}

// Marks its package as changed. Vtable slot 16 of UObject.
void UFinalBlend::PostEditChange()
{
    UModifier::PostEditChange();
    MarkOutermostDirty(this);
}

// Whether the texture moves. Vtable slot 54 of UTexPanner; the name is invented.
UBOOL UTexPanner::IsMoving()
{
    return PanRate != 0.0;
}

// Makes the texture larger or smaller and shifts it by texels. Vtable slot 53 of UTexScaler; the name is from Versus.
FMatrix *UTexScaler::GetMatrix()
{
    M = FMatrix(FPlane(1.0f / UScale, 0.0f, 0.0f, 0.0f), FPlane(0.0f, 1.0f / VScale, 0.0f, 0.0f),
                FPlane(UOffset / MaterialUSize(), VOffset / MaterialVSize(), 1.0f, 0.0f),
                FPlane(0.0f, 0.0f, 0.0f, 1.0f));
    return &M;
}

// Turns the texture, by the time when the turn is constant. Vtable slot 53 of UTexRotator; the name is from Versus.
FMatrix *UTexRotator::GetMatrix()
{
    if (ConstantRotation) {
        DOUBLE Time = EngineSeconds();
        FRotator Turn;
        Turn.Pitch = (INT)(Rotation.Pitch * Time);
        Turn.Yaw = (INT)(Rotation.Yaw * Time);
        Turn.Roll = (INT)(Rotation.Roll * Time);
        M = FRotationMatrix(Turn.Clamp());
        return &M;
    }
    M = FRotationMatrix(Rotation);
    return &M;
}

// Swings the texture or its size. Vtable slot 53 of UTexOscillator; the name is from Versus.
FMatrix *UTexOscillator::GetMatrix()
{
    M = FMatrix::Identity;
    DOUBLE UTime = EngineSeconds() * UOscillationRate;
    DOUBLE VTime = EngineSeconds() * VOscillationRate;
    FLOAT U = appSin((UTime - (INT)UTime + UOscillationPhase) * (2 * PI)) * UOscillationAmplitude;
    FLOAT V = appSin((VTime - (INT)VTime + VOscillationPhase) * (2 * PI)) * VOscillationAmplitude;
    switch (UOscillationType) {
    case OT_Pan:
        M.M[2][0] = U;
        break;
    case OT_Stretch:
        M.M[0][0] = U + 1.0f;
        break;
    }
    switch (VOscillationType) {
    case OT_Pan:
        M.M[2][1] = V;
        break;
    case OT_Stretch:
        M.M[1][1] = V + 1.0f;
        break;
    }
    return &M;
}

// The glow among a material and the modifiers in it, 0 when there is none. The name is invented.
UEGlow *FindGlow(UMaterial *Material)
{
    UModifier *Modifier = Cast<UModifier>(Material);
    while (Modifier) {
        UEGlow *Glow = Cast<UEGlow>(Modifier);
        if (Glow)
            return Glow;
        Modifier = Cast<UModifier>(Modifier->Material);
    }
    return 0;
}
