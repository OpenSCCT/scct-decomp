// shader_materials.cpp -- what the engine asks the SCX materials: size, children, passes and properties
#include "../core/feedback_context.h"
#include "../engine/editor_globals.h"
#include "../object/package.h"
#include "../render/render_interface.h"
#include "shader_materials.h"

// Marks the package that holds an object as changed. Every caller has it in line; the name is invented.
__forceinline void MarkOutermostDirty(UObject *Object)
{
    while (Object->GetOuter())
        Object = Object->GetOuter();
    if (Object->IsA(UPackage::StaticClass()))
        ((UPackage *)Object)->bDirty = 1;
}

// Warns about a texture that only the processor can read in a slot of a material that draws. Invented name.
#define REPORT_CPU_TEXTURE(Ar, Slot)                                                                      \
    {                                                                                                     \
        UTexture *Texture = Slot;                                                                         \
        if (Texture && Texture->bCPUTexture) {                                                            \
            const TCHAR *ObjectName = *Name;                                                          \
            const TCHAR *ClassName = *StaticClass()->Name;                                            \
            (Ar).AddMapWarning(0, 0,                                                                      \
                *FString::Printf(L"%s %s is referencing a CPU texture in its %s slot: %s", ClassName,         \
                                 ObjectName, L## #Slot, *Texture->Name));                             \
        }                                                                                                 \
    }

// ---- SCX_basic_material ----

// The bitmap behind the shaders of its first texture. Vtable slot 45 of USCX_basic_material; the name is invented.
UMaterial *USCX_basic_material::GetBaseMaterial()
{
    UMaterial *Material = Base;
    if (Material) {
        if (Material->IsShaderMaterial())
            return Material->GetBaseMaterial();
        return Material;
    }
    return 0;
}

// Empties the slots that hold the material itself and marks its package as changed. Vtable slot 16 of UObject.
// The list is built once, for the first object that comes here, and serves all later ones: a bug of the game.
void USCX_basic_material::PostEditChange()
{
    struct FMaterialSlot {
        UMaterial **Slot;

        // A slot of the material. The name is invented.
        FMaterialSlot(UMaterial *&InSlot) : Slot(&InSlot) {}
        // No slot, written as 0. The name is invented.
        FMaterialSlot(UObject *) : Slot(&GNoMaterial) {}
    };
    static FMaterialSlot Slots[] = { Base, Normal, SpecularMask, HeightMap, HDRMask, Environment };
    for (INT i = 0; i < ARRAY_COUNT(Slots); i++)
        if (*Slots[i].Slot == this)
            *Slots[i].Slot = 0;
    UObject::PostEditChange();
    MarkOutermostDirty(this);
}

// The color of its kind in the editor. Vtable slot 46 of USCX_basic_material; the name is invented.
bool USCX_basic_material::GetDisplayColor(FColor &Color)
{
    Color = GShaderMaterialColor;
    return true;
}

// How much light shines through, 0 to 1. Vtable slot 41 of USCX_basic_material; the name is invented.
FLOAT USCX_basic_material::GetLightingTranslucency()
{
    return LightingTranslucency * (1.0f / 255.0f);
}

// The moving frames of its first texture. Vtable slot 48 of USCX_basic_material; the name is invented.
bool USCX_basic_material::GetFlipParams(FTexFlipParams &Params)
{
    if (BaseTransform)
        BaseTransform->GetFlipParams(Params);
    Params.UseRandomFrame = 0;
    Params.BlendBetweenFrames = 0;
    return BaseTransform != 0;
}

// Has the render interface set up its shader. Vtable slot 31 of USCX_basic_material; the name is invented.
void USCX_basic_material::SetupPass(FRenderInterface *RI, FMaterialPass *Pass)
{
    RI->SetMaterial(this, Pass);
}

// Has the render interface set up its second pass. Vtable slot 32 of USCX_basic_material; the name is invented.
bool USCX_basic_material::SetupSecondPass(FRenderInterface *RI, FMaterialPass *Pass)
{
    return RI->SetSecondPass(this, Pass);
}

// Has the render interface set up its third pass. Vtable slot 33 of USCX_basic_material; the name is invented.
void USCX_basic_material::SetupThirdPass(FRenderInterface *RI, FMaterialPass *Pass)
{
    RI->SetThirdPass(this, Pass);
}

// The bitmap that can stand for it. Vtable slot 27 of USCX_basic_material; the name is invented.
UBitmapMaterial *USCX_basic_material::GetSimpleBitmap(UBOOL &Glows, UBOOL &Unlit, UBOOL &TwoSided, UBOOL &Masked,
    BYTE &AlphaRef, UBOOL &Blended)
{
    UMaterial *Textures[] = { Base, Normal, SpecularMask, HeightMap, HDRMask, Environment };
    return Cast<UBitmapMaterial>(Textures[0]);
}

// Adds its first texture. Vtable slot 24 of USCX_basic_material; the name is invented.
void USCX_basic_material::GetReferences(TArray<FMaterialReference> &References)
{
    UMaterial *Material = Base;
    FMaterialReference *Reference = new (References) FMaterialReference;
    Reference->Class = UMaterial::StaticClass();
    Reference->Object = Material;
}

// Marks its textures as read by shader model 3. Vtable slot 50 of USCX_basic_material; the name is invented.
void USCX_basic_material::SetShaderModel3()
{
    if (HeightMap)
        HeightMap->MarkShaderModel3();
    if (HDRMask)
        HDRMask->MarkShaderModel3();
}

// Takes the shader model 3 mark from its textures. Vtable slot 51 of USCX_basic_material; the name is invented.
void USCX_basic_material::ClearShaderModel3()
{
    if (Base)
        Base->UnmarkShaderModel3();
    if (Normal)
        Normal->UnmarkShaderModel3();
    if (SpecularMask)
        SpecularMask->UnmarkShaderModel3();
    if (Environment)
        Environment->UnmarkShaderModel3();
    if (Interior)
        Interior->UnmarkShaderModel3();
    if (InteriorNormal)
        InteriorNormal->UnmarkShaderModel3();
    if (RainNormal)
        RainNormal->UnmarkShaderModel3();
}

// Warns the editor about textures of the wrong kind in its slots. Vtable slot 30 of USCX_basic_material; the name is invented.
void USCX_basic_material::CheckTextures()
{
    if (GIsEditor) {
        if (SpecularSource)
            GWarn->AddMapWarning(0, 0, *FString::Printf(L"Invalid specular source (%s)", GetPathName()));
        if (Base && (Base->IsA(UCubemap::StaticClass()) || Base->IsA(UVolumeTexture::StaticClass())))
            GWarn->AddMapWarning(0, 0, *FString::Printf(L"Invalid Base texture (%s)", GetPathName()));
        if (Normal && (Normal->IsA(UCubemap::StaticClass()) || Normal->IsA(UVolumeTexture::StaticClass())))
            GWarn->AddMapWarning(0, 0, *FString::Printf(L"Invalid Normal map (%s)", GetPathName()));
        if (SpecularMask && (SpecularMask->IsA(UCubemap::StaticClass()) || SpecularMask->IsA(UVolumeTexture::StaticClass())))
            GWarn->AddMapWarning(0, 0, *FString::Printf(L"Invalid Specular Mask map (%s)", GetPathName()));
        if (HeightMap && (HeightMap->IsA(UCubemap::StaticClass()) || HeightMap->IsA(UVolumeTexture::StaticClass())))
            GWarn->AddMapWarning(0, 0, *FString::Printf(L"Invalid Height map (%s)", GetPathName()));
        if (HDRMask && (HDRMask->IsA(UCubemap::StaticClass()) || HDRMask->IsA(UVolumeTexture::StaticClass())))
            GWarn->AddMapWarning(0, 0, *FString::Printf(L"Invalid HDR map (%s)", GetPathName()));
        if (Environment && !Environment->IsA(UCubemap::StaticClass()))
            GWarn->AddMapWarning(0, 0, *FString::Printf(L"Invalid Environement map (%s)", GetPathName()));
        if (RainNormal && (RainNormal->IsA(UCubemap::StaticClass()) || RainNormal->IsA(UVolumeTexture::StaticClass())))
            GWarn->AddMapWarning(0, 0, *FString::Printf(L"Invalid RainNormal map (%s)", GetPathName()));
    }
}

// Names the slots that hold a CPU texture. Vtable slot 52 of USCX_basic_material; the name is invented.
void USCX_basic_material::CheckCPUTextures(FFeedbackContext &Ar)
{
    REPORT_CPU_TEXTURE(Ar, Base);
    REPORT_CPU_TEXTURE(Ar, Normal);
    REPORT_CPU_TEXTURE(Ar, SpecularMask);
    REPORT_CPU_TEXTURE(Ar, Environment);
    REPORT_CPU_TEXTURE(Ar, HeightMap);
    REPORT_CPU_TEXTURE(Ar, HDRMask);
}

// ---- SCX_canvas_material ----

// The bitmap behind the shaders of its first texture. Vtable slot 45 of USCX_canvas_material; the name is invented.
UMaterial *USCX_canvas_material::GetBaseMaterial()
{
    UMaterial *Material = Base;
    if (Material) {
        if (Material->IsShaderMaterial())
            return Material->GetBaseMaterial();
        return Material;
    }
    return 0;
}

// The width of its first texture. Vtable slot 25 of USCX_canvas_material, the native of that name.
INT USCX_canvas_material::MaterialUSize()
{
    UMaterial *Textures[] = { Base };
    for (INT i = 0; i < ARRAY_COUNT(Textures); i++)
        if (Textures[i])
            return Textures[i]->MaterialUSize();
    return 0;
}

// The height of its first texture. Vtable slot 26 of USCX_canvas_material, the native of that name.
INT USCX_canvas_material::MaterialVSize()
{
    UMaterial *Textures[] = { Base };
    for (INT i = 0; i < ARRAY_COUNT(Textures); i++)
        if (Textures[i])
            return Textures[i]->MaterialVSize();
    return 0;
}

// Adds the streamed textures of its materials. Vtable slot 28 of USCX_canvas_material; the name is invented.
void USCX_canvas_material::CollectStreamedTextures(TArray<UTexture *> &Textures)
{
    UMaterial *Children[] = { Base };
    for (INT i = 0; i < ARRAY_COUNT(Children); i++)
        if (Children[i])
            Children[i]->CollectStreamedTextures(Textures);
}

// Empties the slots that hold the material itself and marks its package as changed. Vtable slot 16 of UObject.
// The list is built once, for the first object that comes here, and serves all later ones: a bug of the game.
void USCX_canvas_material::PostEditChange()
{
    struct FMaterialSlot {
        UMaterial **Slot;

        // A slot of the material. The name is invented.
        FMaterialSlot(UMaterial *&InSlot) : Slot(&InSlot) {}
        // No slot, written as 0. The name is invented.
        FMaterialSlot(UObject *) : Slot(&GNoMaterial) {}
    };
    static FMaterialSlot Slots[] = { Base };
    for (INT i = 0; i < ARRAY_COUNT(Slots); i++)
        if (*Slots[i].Slot == this)
            *Slots[i].Slot = 0;
    UObject::PostEditChange();
    MarkOutermostDirty(this);
}

// The color of its kind in the editor. Vtable slot 46 of USCX_canvas_material; the name is invented.
bool USCX_canvas_material::GetDisplayColor(FColor &Color)
{
    Color = GShaderMaterialColor;
    return true;
}

// How much light shines through, 0 to 1. Vtable slot 41 of USCX_canvas_material; the name is invented.
FLOAT USCX_canvas_material::GetLightingTranslucency()
{
    return 0.0f;
}

// Has the render interface set up its shader. Vtable slot 31 of USCX_canvas_material; the name is invented.
void USCX_canvas_material::SetupPass(FRenderInterface *RI, FMaterialPass *Pass)
{
    RI->SetMaterial(this, Pass);
}

// The bitmap that can stand for it. Vtable slot 27 of USCX_canvas_material; the name is invented.
UBitmapMaterial *USCX_canvas_material::GetSimpleBitmap(UBOOL &Glows, UBOOL &Unlit, UBOOL &TwoSided, UBOOL &Masked,
    BYTE &AlphaRef, UBOOL &Blended)
{
    UMaterial *Textures[] = { Base };
    return Cast<UBitmapMaterial>(Textures[0]);
}

// Adds its first texture. Vtable slot 24 of USCX_canvas_material; the name is invented.
void USCX_canvas_material::GetReferences(TArray<FMaterialReference> &References)
{
    UMaterial *Material = Base;
    FMaterialReference *Reference = new (References) FMaterialReference;
    Reference->Class = UMaterial::StaticClass();
    Reference->Object = Material;
}

// Takes the shader model 3 mark from its textures. Vtable slot 51 of USCX_canvas_material; the name is invented.
void USCX_canvas_material::ClearShaderModel3()
{
    if (Base)
        Base->UnmarkShaderModel3();
}

// Names the slots that hold a CPU texture. Vtable slot 52 of USCX_canvas_material; the name is invented.
void USCX_canvas_material::CheckCPUTextures(FFeedbackContext &Ar)
{
    REPORT_CPU_TEXTURE(Ar, Base);
}

// Adds itself and its materials. Vtable slot 29 of USCX_canvas_material; the name is invented.
void USCX_canvas_material::CollectMaterials(TArray<UMaterial *> &Materials)
{
    Materials.AddUniqueItem(this);
    UMaterial *Children[] = { Base };
    for (INT i = 0; i < ARRAY_COUNT(Children); i++)
        if (Children[i])
            Children[i]->CollectMaterials(Materials);
}

// ---- SCX_combine_material ----

// The bitmap behind the shaders of its first texture. Vtable slot 45 of USCX_combine_material; the name is invented.
UMaterial *USCX_combine_material::GetBaseMaterial()
{
    UMaterial *Material = Materials[0];
    if (Material) {
        if (Material->IsShaderMaterial())
            return Material->GetBaseMaterial();
        return Material;
    }
    return 0;
}

// The width of its first texture. Vtable slot 25 of USCX_combine_material, the native of that name.
INT USCX_combine_material::MaterialUSize()
{
    UMaterial *Textures[] = { Materials[0] };
    for (INT i = 0; i < ARRAY_COUNT(Textures); i++)
        if (Textures[i])
            return Textures[i]->MaterialUSize();
    return 0;
}

// The height of its first texture. Vtable slot 26 of USCX_combine_material, the native of that name.
INT USCX_combine_material::MaterialVSize()
{
    UMaterial *Textures[] = { Materials[0] };
    for (INT i = 0; i < ARRAY_COUNT(Textures); i++)
        if (Textures[i])
            return Textures[i]->MaterialVSize();
    return 0;
}

// Adds the streamed textures of its materials. Vtable slot 28 of USCX_combine_material; the name is invented.
void USCX_combine_material::CollectStreamedTextures(TArray<UTexture *> &Textures)
{
    UMaterial *Children[] = { Materials[0], Materials[1], Materials[2], Materials[3], Materials[4] };
    for (INT i = 0; i < ARRAY_COUNT(Children); i++)
        if (Children[i])
            Children[i]->CollectStreamedTextures(Textures);
}

// Empties the slots that hold the material itself and marks its package as changed. Vtable slot 16 of UObject.
// The list is built once, for the first object that comes here, and serves all later ones: a bug of the game.
void USCX_combine_material::PostEditChange()
{
    struct FMaterialSlot {
        UMaterial **Slot;

        // A slot of the material. The name is invented.
        FMaterialSlot(UMaterial *&InSlot) : Slot(&InSlot) {}
        // No slot, written as 0. The name is invented.
        FMaterialSlot(UObject *) : Slot(&GNoMaterial) {}
    };
    static FMaterialSlot Slots[] = { Materials[0] };
    for (INT i = 0; i < ARRAY_COUNT(Slots); i++)
        if (*Slots[i].Slot == this)
            *Slots[i].Slot = 0;
    UObject::PostEditChange();
    MarkOutermostDirty(this);
}

// The color of its kind in the editor. Vtable slot 46 of USCX_combine_material; the name is invented.
bool USCX_combine_material::GetDisplayColor(FColor &Color)
{
    Color = GShaderMaterialColor;
    return true;
}

// How much light shines through, 0 to 1. Vtable slot 41 of USCX_combine_material; the name is invented.
FLOAT USCX_combine_material::GetLightingTranslucency()
{
    return 0.0f;
}

// Has the render interface set up its shader. Vtable slot 31 of USCX_combine_material; the name is invented.
void USCX_combine_material::SetupPass(FRenderInterface *RI, FMaterialPass *Pass)
{
    RI->SetMaterial(this, Pass);
}

// The bitmap that can stand for it. Vtable slot 27 of USCX_combine_material; the name is invented.
UBitmapMaterial *USCX_combine_material::GetSimpleBitmap(UBOOL &Glows, UBOOL &Unlit, UBOOL &TwoSided, UBOOL &Masked,
    BYTE &AlphaRef, UBOOL &Blended)
{
    UMaterial *Textures[] = { Materials[0] };
    return Cast<UBitmapMaterial>(Textures[0]);
}

// Adds its first texture. Vtable slot 24 of USCX_combine_material; the name is invented.
void USCX_combine_material::GetReferences(TArray<FMaterialReference> &References)
{
    UMaterial *Material = Materials[0];
    FMaterialReference *Reference = new (References) FMaterialReference;
    Reference->Class = UMaterial::StaticClass();
    Reference->Object = Material;
}

// Passes the call on. Vtable slot 50 of USCX_combine_material; the name is invented.
void USCX_combine_material::SetShaderModel3()
{
    for (INT i = 0; i < ARRAY_COUNT(Materials); i++)
        if (Materials[i])
            Materials[i]->SetShaderModel3();
}

// Passes the call on. Vtable slot 51 of USCX_combine_material; the name is invented.
void USCX_combine_material::ClearShaderModel3()
{
    for (INT i = 0; i < ARRAY_COUNT(Materials); i++)
        if (Materials[i])
            Materials[i]->ClearShaderModel3();
}

// Has its materials check their textures. Vtable slot 30 of USCX_combine_material; the name is invented.
void USCX_combine_material::CheckTextures()
{
    if (GIsEditor)
        for (INT i = 0; i < ARRAY_COUNT(Materials); i++)
            if (Materials[i])
                Materials[i]->CheckTextures();
}

// Whether one of its materials says so. Vtable slot 35 of USCX_combine_material; the name is invented.
bool USCX_combine_material::IsReflective()
{
    for (DWORD i = 0; i < ARRAY_COUNT(Materials); i++)
        if (Materials[i] && Materials[i]->IsReflective())
            return true;
    return false;
}

// Whether one of its materials says so. Vtable slot 40 of USCX_combine_material; the name is invented.
bool USCX_combine_material::IsSelfLit()
{
    for (DWORD i = 0; i < ARRAY_COUNT(Materials); i++)
        if (Materials[i] && Materials[i]->IsSelfLit())
            return true;
    return false;
}

// Whether one of its materials says so. Vtable slot 36 of USCX_combine_material; the name is invented.
bool USCX_combine_material::IsLit()
{
    for (DWORD i = 0; i < ARRAY_COUNT(Materials); i++)
        if (Materials[i] && Materials[i]->IsLit())
            return true;
    return false;
}

// Whether one of its materials says so. Vtable slot 37 of USCX_combine_material; the name is invented.
bool USCX_combine_material::IsTranslucent()
{
    for (DWORD i = 0; i < ARRAY_COUNT(Materials); i++)
        if (Materials[i] && Materials[i]->IsTranslucent())
            return true;
    return false;
}

// Whether one of its materials says so. Vtable slot 38 of USCX_combine_material; the name is invented.
bool USCX_combine_material::WritesDepth()
{
    for (DWORD i = 0; i < ARRAY_COUNT(Materials); i++)
        if (Materials[i] && Materials[i]->WritesDepth())
            return true;
    return false;
}

// Whether one of its materials says so. Vtable slot 42 of USCX_combine_material; the name is invented.
bool USCX_combine_material::CastsShadow()
{
    for (DWORD i = 0; i < ARRAY_COUNT(Materials); i++)
        if (Materials[i] && Materials[i]->CastsShadow())
            return true;
    return false;
}

// Whether one of its materials says so. Vtable slot 43 of USCX_combine_material; the name is invented.
bool USCX_combine_material::HasNormalMap()
{
    for (DWORD i = 0; i < ARRAY_COUNT(Materials); i++)
        if (Materials[i] && Materials[i]->HasNormalMap())
            return true;
    return false;
}

// The blending of the first material that has one. Vtable slot 39 of USCX_combine_material; the name is invented.
INT USCX_combine_material::GetBlendingMode()
{
    for (DWORD i = 0; i < ARRAY_COUNT(Materials); i++)
        if (Materials[i] && Materials[i]->GetBlendingMode())
            return Materials[i]->GetBlendingMode();
    return 0;
}

// Whether one of its materials has moving frames. Vtable slot 48 of USCX_combine_material; the name is invented.
bool USCX_combine_material::GetFlipParams(FTexFlipParams &Params)
{
    for (DWORD i = 0; i < ARRAY_COUNT(Materials); i++)
        if (Materials[i] && Materials[i]->GetFlipParams(Params))
            return true;
    return false;
}

// Sets up the second pass of its materials up to the first that has one. Vtable slot 32 of USCX_combine_material; the name is invented.
bool USCX_combine_material::SetupSecondPass(FRenderInterface *RI, FMaterialPass *Pass)
{
    bool Result = false;
    for (DWORD i = 0; i < ARRAY_COUNT(Materials); i++)
        if (Materials[i])
            Result = Result || Materials[i]->SetupSecondPass(RI, Pass);
    return Result;
}

// Sets up the third pass of its materials. Vtable slot 33 of USCX_combine_material; the name is invented.
void USCX_combine_material::SetupThirdPass(FRenderInterface *RI, FMaterialPass *Pass)
{
    for (DWORD i = 0; i < ARRAY_COUNT(Materials); i++)
        if (Materials[i])
            Materials[i]->SetupThirdPass(RI, Pass);
}

// The first punch-through level above 0. Vtable slot 44 of USCX_combine_material; the name is invented.
BYTE USCX_combine_material::GetPunchThroughLevel(AActor *Owner)
{
    for (DWORD i = 0; i < ARRAY_COUNT(Materials); i++)
        if (Materials[i]) {
            BYTE Level = Materials[i]->GetPunchThroughLevel(Owner);
            if (Level)
                return Level;
        }
    return 0;
}

// ---- SCX_depth_material ----

// The bitmap behind the shaders of its first texture. Vtable slot 45 of USCX_depth_material; the name is invented.
UMaterial *USCX_depth_material::GetBaseMaterial()
{
    UMaterial *Material = OriginalMaterial;
    if (Material) {
        if (Material->IsShaderMaterial())
            return Material->GetBaseMaterial();
        return Material;
    }
    return 0;
}

// The width of its first texture. Vtable slot 25 of USCX_depth_material, the native of that name.
INT USCX_depth_material::MaterialUSize()
{
    UMaterial *Textures[] = { OriginalMaterial };
    for (INT i = 0; i < ARRAY_COUNT(Textures); i++)
        if (Textures[i])
            return Textures[i]->MaterialUSize();
    return 0;
}

// The height of its first texture. Vtable slot 26 of USCX_depth_material, the native of that name.
INT USCX_depth_material::MaterialVSize()
{
    UMaterial *Textures[] = { OriginalMaterial };
    for (INT i = 0; i < ARRAY_COUNT(Textures); i++)
        if (Textures[i])
            return Textures[i]->MaterialVSize();
    return 0;
}

// Adds the streamed textures of its materials. Vtable slot 28 of USCX_depth_material; the name is invented.
void USCX_depth_material::CollectStreamedTextures(TArray<UTexture *> &Textures)
{
    UMaterial *Children[] = { OriginalMaterial };
    for (INT i = 0; i < ARRAY_COUNT(Children); i++)
        if (Children[i])
            Children[i]->CollectStreamedTextures(Textures);
}

// Empties the slots that hold the material itself and marks its package as changed. Vtable slot 16 of UObject.
// The list is built once, for the first object that comes here, and serves all later ones: a bug of the game.
void USCX_depth_material::PostEditChange()
{
    struct FMaterialSlot {
        UMaterial **Slot;

        // A slot of the material. The name is invented.
        FMaterialSlot(UMaterial *&InSlot) : Slot(&InSlot) {}
        // No slot, written as 0. The name is invented.
        FMaterialSlot(UObject *) : Slot(&GNoMaterial) {}
    };
    static FMaterialSlot Slots[] = { OriginalMaterial };
    for (INT i = 0; i < ARRAY_COUNT(Slots); i++)
        if (*Slots[i].Slot == this)
            *Slots[i].Slot = 0;
    UObject::PostEditChange();
    MarkOutermostDirty(this);
}

// The color of its kind in the editor. Vtable slot 46 of USCX_depth_material; the name is invented.
bool USCX_depth_material::GetDisplayColor(FColor &Color)
{
    Color = GShaderMaterialColor;
    return true;
}

// How much light shines through, 0 to 1. Vtable slot 41 of USCX_depth_material; the name is invented.
FLOAT USCX_depth_material::GetLightingTranslucency()
{
    return 0.0f;
}

// Has the render interface set up its shader. Vtable slot 31 of USCX_depth_material; the name is invented.
void USCX_depth_material::SetupPass(FRenderInterface *RI, FMaterialPass *Pass)
{
    RI->SetMaterial(this, Pass);
}

// The bitmap that can stand for it. Vtable slot 27 of USCX_depth_material; the name is invented.
UBitmapMaterial *USCX_depth_material::GetSimpleBitmap(UBOOL &Glows, UBOOL &Unlit, UBOOL &TwoSided, UBOOL &Masked,
    BYTE &AlphaRef, UBOOL &Blended)
{
    UMaterial *Textures[] = { OriginalMaterial };
    return Cast<UBitmapMaterial>(Textures[0]);
}

// Adds its first texture. Vtable slot 24 of USCX_depth_material; the name is invented.
void USCX_depth_material::GetReferences(TArray<FMaterialReference> &References)
{
    UMaterial *Material = OriginalMaterial;
    FMaterialReference *Reference = new (References) FMaterialReference;
    Reference->Class = UMaterial::StaticClass();
    Reference->Object = Material;
}

// Passes the call on. Vtable slot 50 of USCX_depth_material; the name is invented.
void USCX_depth_material::SetShaderModel3()
{
    if (OriginalMaterial)
        OriginalMaterial->SetShaderModel3();
}

// Passes the call on. Vtable slot 51 of USCX_depth_material; the name is invented.
void USCX_depth_material::ClearShaderModel3()
{
    if (OriginalMaterial)
        OriginalMaterial->ClearShaderModel3();
}

// Adds itself and its materials. Vtable slot 29 of USCX_depth_material; the name is invented.
void USCX_depth_material::CollectMaterials(TArray<UMaterial *> &Materials)
{
    Materials.AddUniqueItem(this);
    UMaterial *Children[] = { OriginalMaterial };
    for (INT i = 0; i < ARRAY_COUNT(Children); i++)
        if (Children[i])
            Children[i]->CollectMaterials(Materials);
}

// ---- SCX_decal_material ----

// The width of its first texture. Vtable slot 25 of USCX_decal_material, the native of that name.
INT USCX_decal_material::MaterialUSize()
{
    UMaterial *Textures[] = { 0 };
    for (INT i = 0; i < ARRAY_COUNT(Textures); i++)
        if (Textures[i])
            return Textures[i]->MaterialUSize();
    return 0;
}

// The height of its first texture. Vtable slot 26 of USCX_decal_material, the native of that name.
INT USCX_decal_material::MaterialVSize()
{
    UMaterial *Textures[] = { 0 };
    for (INT i = 0; i < ARRAY_COUNT(Textures); i++)
        if (Textures[i])
            return Textures[i]->MaterialVSize();
    return 0;
}

// Empties the slots that hold the material itself and marks its package as changed. Vtable slot 16 of UObject.
// The list is built once, for the first object that comes here, and serves all later ones: a bug of the game.
void USCX_decal_material::PostEditChange()
{
    struct FMaterialSlot {
        UMaterial **Slot;

        // A slot of the material. The name is invented.
        FMaterialSlot(UMaterial *&InSlot) : Slot(&InSlot) {}
        // No slot, written as 0. The name is invented.
        FMaterialSlot(UObject *) : Slot(&GNoMaterial) {}
    };
    static FMaterialSlot Slots[] = { 0 };
    for (INT i = 0; i < ARRAY_COUNT(Slots); i++)
        if (*Slots[i].Slot == this)
            *Slots[i].Slot = 0;
    UObject::PostEditChange();
    MarkOutermostDirty(this);
}

// The color of its kind in the editor. Vtable slot 46 of USCX_decal_material; the name is invented.
bool USCX_decal_material::GetDisplayColor(FColor &Color)
{
    Color = GShaderMaterialColor;
    return true;
}

// How much light shines through, 0 to 1. Vtable slot 41 of USCX_decal_material; the name is invented.
FLOAT USCX_decal_material::GetLightingTranslucency()
{
    return 0.0f;
}

// Has the render interface set up its shader. Vtable slot 31 of USCX_decal_material; the name is invented.
void USCX_decal_material::SetupPass(FRenderInterface *RI, FMaterialPass *Pass)
{
    RI->SetMaterial(this, Pass);
}

// Draws the first pass once more. Vtable slot 32 of USCX_decal_material; the name is invented.
bool USCX_decal_material::SetupSecondPass(FRenderInterface *RI, FMaterialPass *Pass)
{
    RI->SetMaterial(this, Pass);
    return true;
}

// The bitmap that can stand for it. Vtable slot 27 of USCX_decal_material; the name is invented.
UBitmapMaterial *USCX_decal_material::GetSimpleBitmap(UBOOL &Glows, UBOOL &Unlit, UBOOL &TwoSided, UBOOL &Masked,
    BYTE &AlphaRef, UBOOL &Blended)
{
    UMaterial *Textures[] = { 0 };
    return Cast<UBitmapMaterial>(Textures[0]);
}

// Takes the shader model 3 mark from its textures. Vtable slot 51 of USCX_decal_material; the name is invented.
void USCX_decal_material::ClearShaderModel3()
{
    for (INT i = 0; i < ARRAY_COUNT(decalsTexture); i++)
        if (decalsTexture[i])
            decalsTexture[i]->UnmarkShaderModel3();
}

// Names the slots that hold a CPU texture. Vtable slot 52 of USCX_decal_material; the name is invented.
void USCX_decal_material::CheckCPUTextures(FFeedbackContext &Ar)
{
    REPORT_CPU_TEXTURE(Ar, decalsTexture[0]);
    REPORT_CPU_TEXTURE(Ar, decalsTexture[1]);
    REPORT_CPU_TEXTURE(Ar, decalsTexture[2]);
    REPORT_CPU_TEXTURE(Ar, decalsTexture[3]);
}

// ---- SCX_eev_material ----

// The width of its first texture. Vtable slot 25 of USCX_eev_material, the native of that name.
INT USCX_eev_material::MaterialUSize()
{
    UMaterial *Textures[] = { 0 };
    for (INT i = 0; i < ARRAY_COUNT(Textures); i++)
        if (Textures[i])
            return Textures[i]->MaterialUSize();
    return 0;
}

// The height of its first texture. Vtable slot 26 of USCX_eev_material, the native of that name.
INT USCX_eev_material::MaterialVSize()
{
    UMaterial *Textures[] = { 0 };
    for (INT i = 0; i < ARRAY_COUNT(Textures); i++)
        if (Textures[i])
            return Textures[i]->MaterialVSize();
    return 0;
}

// Empties the slots that hold the material itself and marks its package as changed. Vtable slot 16 of UObject.
// The list is built once, for the first object that comes here, and serves all later ones: a bug of the game.
void USCX_eev_material::PostEditChange()
{
    struct FMaterialSlot {
        UMaterial **Slot;

        // A slot of the material. The name is invented.
        FMaterialSlot(UMaterial *&InSlot) : Slot(&InSlot) {}
        // No slot, written as 0. The name is invented.
        FMaterialSlot(UObject *) : Slot(&GNoMaterial) {}
    };
    static FMaterialSlot Slots[] = { 0 };
    for (INT i = 0; i < ARRAY_COUNT(Slots); i++)
        if (*Slots[i].Slot == this)
            *Slots[i].Slot = 0;
    UObject::PostEditChange();
    MarkOutermostDirty(this);
}

// The color of its kind in the editor. Vtable slot 46 of USCX_eev_material; the name is invented.
bool USCX_eev_material::GetDisplayColor(FColor &Color)
{
    Color = GShaderMaterialColor;
    return true;
}

// How much light shines through, 0 to 1. Vtable slot 41 of USCX_eev_material; the name is invented.
FLOAT USCX_eev_material::GetLightingTranslucency()
{
    return 0.0f;
}

// Has the render interface set up its shader. Vtable slot 31 of USCX_eev_material; the name is invented.
void USCX_eev_material::SetupPass(FRenderInterface *RI, FMaterialPass *Pass)
{
    RI->SetMaterial(this, Pass);
}

// Draws the first pass once more. Vtable slot 32 of USCX_eev_material; the name is invented.
bool USCX_eev_material::SetupSecondPass(FRenderInterface *RI, FMaterialPass *Pass)
{
    RI->SetMaterial(this, Pass);
    return true;
}

// The bitmap that can stand for it. Vtable slot 27 of USCX_eev_material; the name is invented.
UBitmapMaterial *USCX_eev_material::GetSimpleBitmap(UBOOL &Glows, UBOOL &Unlit, UBOOL &TwoSided, UBOOL &Masked,
    BYTE &AlphaRef, UBOOL &Blended)
{
    UMaterial *Textures[] = { 0 };
    return Cast<UBitmapMaterial>(Textures[0]);
}

// Passes the call on. Vtable slot 50 of USCX_eev_material; the name is invented.
void USCX_eev_material::SetShaderModel3()
{
    if (OriginalMaterial)
        OriginalMaterial->SetShaderModel3();
}

// Passes the call on. Vtable slot 51 of USCX_eev_material; the name is invented.
void USCX_eev_material::ClearShaderModel3()
{
    if (OriginalMaterial)
        OriginalMaterial->ClearShaderModel3();
}

// ---- SCX_glass_material ----

// The bitmap behind the shaders of its first texture. Vtable slot 45 of USCX_glass_material; the name is invented.
UMaterial *USCX_glass_material::GetBaseMaterial()
{
    UMaterial *Material = Base;
    if (Material) {
        if (Material->IsShaderMaterial())
            return Material->GetBaseMaterial();
        return Material;
    }
    return 0;
}

// The width of its first texture. Vtable slot 25 of USCX_glass_material, the native of that name.
INT USCX_glass_material::MaterialUSize()
{
    UMaterial *Textures[] = { Base, Normal, HeightMap, Environment };
    for (INT i = 0; i < ARRAY_COUNT(Textures); i++)
        if (Textures[i])
            return Textures[i]->MaterialUSize();
    return 0;
}

// The height of its first texture. Vtable slot 26 of USCX_glass_material, the native of that name.
INT USCX_glass_material::MaterialVSize()
{
    UMaterial *Textures[] = { Base, Normal, HeightMap, Environment };
    for (INT i = 0; i < ARRAY_COUNT(Textures); i++)
        if (Textures[i])
            return Textures[i]->MaterialVSize();
    return 0;
}

// Adds the streamed textures of its materials. Vtable slot 28 of USCX_glass_material; the name is invented.
void USCX_glass_material::CollectStreamedTextures(TArray<UTexture *> &Textures)
{
    UMaterial *Children[] = { Base, Normal, HeightMap, Environment };
    for (INT i = 0; i < ARRAY_COUNT(Children); i++)
        if (Children[i])
            Children[i]->CollectStreamedTextures(Textures);
}

// Empties the slots that hold the material itself and marks its package as changed. Vtable slot 16 of UObject.
// The list is built once, for the first object that comes here, and serves all later ones: a bug of the game.
void USCX_glass_material::PostEditChange()
{
    struct FMaterialSlot {
        UMaterial **Slot;

        // A slot of the material. The name is invented.
        FMaterialSlot(UMaterial *&InSlot) : Slot(&InSlot) {}
        // No slot, written as 0. The name is invented.
        FMaterialSlot(UObject *) : Slot(&GNoMaterial) {}
    };
    static FMaterialSlot Slots[] = { Base, Normal, HeightMap, Environment };
    for (INT i = 0; i < ARRAY_COUNT(Slots); i++)
        if (*Slots[i].Slot == this)
            *Slots[i].Slot = 0;
    UObject::PostEditChange();
    MarkOutermostDirty(this);
}

// The color of its kind in the editor. Vtable slot 46 of USCX_glass_material; the name is invented.
bool USCX_glass_material::GetDisplayColor(FColor &Color)
{
    Color = GShaderMaterialColor;
    return true;
}

// How much light shines through, 0 to 1. Vtable slot 41 of USCX_glass_material; the name is invented.
FLOAT USCX_glass_material::GetLightingTranslucency()
{
    return LightingTranslucency * (1.0f / 255.0f);
}

// The moving frames of its first texture. Vtable slot 48 of USCX_glass_material; the name is invented.
bool USCX_glass_material::GetFlipParams(FTexFlipParams &Params)
{
    if (BaseTransform)
        BaseTransform->GetFlipParams(Params);
    Params.UseRandomFrame = 0;
    Params.BlendBetweenFrames = 0;
    return BaseTransform != 0;
}

// Has the render interface set up its shader. Vtable slot 31 of USCX_glass_material; the name is invented.
void USCX_glass_material::SetupPass(FRenderInterface *RI, FMaterialPass *Pass)
{
    RI->SetMaterial(this, Pass);
}

// Has the render interface set up its second pass. Vtable slot 32 of USCX_glass_material; the name is invented.
bool USCX_glass_material::SetupSecondPass(FRenderInterface *RI, FMaterialPass *Pass)
{
    return RI->SetSecondPass(this, Pass);
}

// The bitmap that can stand for it. Vtable slot 27 of USCX_glass_material; the name is invented.
UBitmapMaterial *USCX_glass_material::GetSimpleBitmap(UBOOL &Glows, UBOOL &Unlit, UBOOL &TwoSided, UBOOL &Masked,
    BYTE &AlphaRef, UBOOL &Blended)
{
    UMaterial *Textures[] = { Base, Normal, HeightMap, Environment };
    return Cast<UBitmapMaterial>(Textures[0]);
}

// Adds its first texture. Vtable slot 24 of USCX_glass_material; the name is invented.
void USCX_glass_material::GetReferences(TArray<FMaterialReference> &References)
{
    UMaterial *Material = Base;
    FMaterialReference *Reference = new (References) FMaterialReference;
    Reference->Class = UMaterial::StaticClass();
    Reference->Object = Material;
}

// Marks its textures as read by shader model 3. Vtable slot 53 of USCX_glass_material; the name is invented.
void USCX_glass_material::SetShaderModel3Textures()
{
    if (HeightMap)
        HeightMap->MarkShaderModel3();
}

// Takes the shader model 3 mark from its textures. Vtable slot 54 of USCX_glass_material; the name is invented.
void USCX_glass_material::ClearShaderModel3Textures()
{
    if (Base)
        Base->UnmarkShaderModel3();
    if (Normal)
        Normal->UnmarkShaderModel3();
    if (Environment)
        Environment->UnmarkShaderModel3();
    if (RainNormal)
        RainNormal->UnmarkShaderModel3();
}

// Warns the editor about textures of the wrong kind in its slots. Vtable slot 30 of USCX_glass_material; the name is invented.
void USCX_glass_material::CheckTextures()
{
    if (GIsEditor) {
        if (Base && (Base->IsA(UCubemap::StaticClass()) || Base->IsA(UVolumeTexture::StaticClass())))
            GWarn->AddMapWarning(0, 0, *FString::Printf(L"Invalid Base texture (%s)", GetPathName()));
        if (Normal && (Normal->IsA(UCubemap::StaticClass()) || Normal->IsA(UVolumeTexture::StaticClass())))
            GWarn->AddMapWarning(0, 0, *FString::Printf(L"Invalid Normal map (%s)", GetPathName()));
        if (HeightMap && (HeightMap->IsA(UCubemap::StaticClass()) || HeightMap->IsA(UVolumeTexture::StaticClass())))
            GWarn->AddMapWarning(0, 0, *FString::Printf(L"Invalid Height map (%s)", GetPathName()));
        if (Environment && !Environment->IsA(UCubemap::StaticClass()))
            GWarn->AddMapWarning(0, 0, *FString::Printf(L"Invalid Environement map (%s)", GetPathName()));
        if (RainNormal && (RainNormal->IsA(UCubemap::StaticClass()) || RainNormal->IsA(UVolumeTexture::StaticClass())))
            GWarn->AddMapWarning(0, 0, *FString::Printf(L"Invalid RainNormal map (%s)", GetPathName()));
    }
}

// Names the slots that hold a CPU texture. Vtable slot 52 of USCX_glass_material; the name is invented.
void USCX_glass_material::CheckCPUTextures(FFeedbackContext &Ar)
{
    REPORT_CPU_TEXTURE(Ar, Base);
    REPORT_CPU_TEXTURE(Ar, Normal);
    REPORT_CPU_TEXTURE(Ar, Environment);
    REPORT_CPU_TEXTURE(Ar, HeightMap);
    REPORT_CPU_TEXTURE(Ar, RainNormal);
}

// ---- SCX_glow_material ----

// The bitmap behind the shaders of its first texture. Vtable slot 45 of USCX_glow_material; the name is invented.
UMaterial *USCX_glow_material::GetBaseMaterial()
{
    UMaterial *Material = Base;
    if (Material) {
        if (Material->IsShaderMaterial())
            return Material->GetBaseMaterial();
        return Material;
    }
    return 0;
}

// The width of its first texture. Vtable slot 25 of USCX_glow_material, the native of that name.
INT USCX_glow_material::MaterialUSize()
{
    UMaterial *Textures[] = { Base };
    for (INT i = 0; i < ARRAY_COUNT(Textures); i++)
        if (Textures[i])
            return Textures[i]->MaterialUSize();
    return 0;
}

// The height of its first texture. Vtable slot 26 of USCX_glow_material, the native of that name.
INT USCX_glow_material::MaterialVSize()
{
    UMaterial *Textures[] = { Base };
    for (INT i = 0; i < ARRAY_COUNT(Textures); i++)
        if (Textures[i])
            return Textures[i]->MaterialVSize();
    return 0;
}

// Adds the streamed textures of its materials. Vtable slot 28 of USCX_glow_material; the name is invented.
void USCX_glow_material::CollectStreamedTextures(TArray<UTexture *> &Textures)
{
    UMaterial *Children[] = { Base };
    for (INT i = 0; i < ARRAY_COUNT(Children); i++)
        if (Children[i])
            Children[i]->CollectStreamedTextures(Textures);
}

// Empties the slots that hold the material itself and marks its package as changed. Vtable slot 16 of UObject.
// The list is built once, for the first object that comes here, and serves all later ones: a bug of the game.
void USCX_glow_material::PostEditChange()
{
    struct FMaterialSlot {
        UMaterial **Slot;

        // A slot of the material. The name is invented.
        FMaterialSlot(UMaterial *&InSlot) : Slot(&InSlot) {}
        // No slot, written as 0. The name is invented.
        FMaterialSlot(UObject *) : Slot(&GNoMaterial) {}
    };
    static FMaterialSlot Slots[] = { Base };
    for (INT i = 0; i < ARRAY_COUNT(Slots); i++)
        if (*Slots[i].Slot == this)
            *Slots[i].Slot = 0;
    UObject::PostEditChange();
    MarkOutermostDirty(this);
}

// The color of its kind in the editor. Vtable slot 46 of USCX_glow_material; the name is invented.
bool USCX_glow_material::GetDisplayColor(FColor &Color)
{
    Color = GShaderMaterialColor;
    return true;
}

// How much light shines through, 0 to 1. Vtable slot 41 of USCX_glow_material; the name is invented.
FLOAT USCX_glow_material::GetLightingTranslucency()
{
    return 0.0f;
}

// The moving frames of its first texture. Vtable slot 48 of USCX_glow_material; the name is invented.
bool USCX_glow_material::GetFlipParams(FTexFlipParams &Params)
{
    if (GlowTransform)
        GlowTransform->GetFlipParams(Params);
    Params.UseRandomFrame = 0;
    Params.BlendBetweenFrames = 0;
    return GlowTransform != 0;
}

// Has the render interface set up its shader. Vtable slot 31 of USCX_glow_material; the name is invented.
void USCX_glow_material::SetupPass(FRenderInterface *RI, FMaterialPass *Pass)
{
    RI->SetMaterial(this, Pass);
}

// Has the render interface set up its second pass. Vtable slot 32 of USCX_glow_material; the name is invented.
bool USCX_glow_material::SetupSecondPass(FRenderInterface *RI, FMaterialPass *Pass)
{
    return RI->SetSecondPass(this, Pass);
}

// The bitmap that can stand for it. Vtable slot 27 of USCX_glow_material; the name is invented.
UBitmapMaterial *USCX_glow_material::GetSimpleBitmap(UBOOL &Glows, UBOOL &Unlit, UBOOL &TwoSided, UBOOL &Masked,
    BYTE &AlphaRef, UBOOL &Blended)
{
    UMaterial *Textures[] = { Base };
    return Cast<UBitmapMaterial>(Textures[0]);
}

// Adds its first texture. Vtable slot 24 of USCX_glow_material; the name is invented.
void USCX_glow_material::GetReferences(TArray<FMaterialReference> &References)
{
    UMaterial *Material = Base;
    FMaterialReference *Reference = new (References) FMaterialReference;
    Reference->Class = UMaterial::StaticClass();
    Reference->Object = Material;
}

// Takes the shader model 3 mark from its textures. Vtable slot 51 of USCX_glow_material; the name is invented.
void USCX_glow_material::ClearShaderModel3()
{
    if (Base)
        Base->UnmarkShaderModel3();
    if (Volume)
        Volume->UnmarkShaderModel3();
}

// Names the slots that hold a CPU texture. Vtable slot 52 of USCX_glow_material; the name is invented.
void USCX_glow_material::CheckCPUTextures(FFeedbackContext &Ar)
{
    REPORT_CPU_TEXTURE(Ar, Base);
    REPORT_CPU_TEXTURE(Ar, Volume);
}

// Adds itself and its materials. Vtable slot 29 of USCX_glow_material; the name is invented.
void USCX_glow_material::CollectMaterials(TArray<UMaterial *> &Materials)
{
    Materials.AddUniqueItem(this);
    UMaterial *Children[] = { Base };
    for (INT i = 0; i < ARRAY_COUNT(Children); i++)
        if (Children[i])
            Children[i]->CollectMaterials(Materials);
}

// ---- SCX_gui_material ----

// The bitmap behind the shaders of its first texture. Vtable slot 45 of USCX_gui_material; the name is invented.
UMaterial *USCX_gui_material::GetBaseMaterial()
{
    UMaterial *Material = Base;
    if (Material) {
        if (Material->IsShaderMaterial())
            return Material->GetBaseMaterial();
        return Material;
    }
    return 0;
}

// The width of its first texture. Vtable slot 25 of USCX_gui_material, the native of that name.
INT USCX_gui_material::MaterialUSize()
{
    UMaterial *Textures[] = { Base };
    for (INT i = 0; i < ARRAY_COUNT(Textures); i++)
        if (Textures[i])
            return Textures[i]->MaterialUSize();
    return 0;
}

// The height of its first texture. Vtable slot 26 of USCX_gui_material, the native of that name.
INT USCX_gui_material::MaterialVSize()
{
    UMaterial *Textures[] = { Base };
    for (INT i = 0; i < ARRAY_COUNT(Textures); i++)
        if (Textures[i])
            return Textures[i]->MaterialVSize();
    return 0;
}

// Adds the streamed textures of its materials. Vtable slot 28 of USCX_gui_material; the name is invented.
void USCX_gui_material::CollectStreamedTextures(TArray<UTexture *> &Textures)
{
    UMaterial *Children[] = { Base };
    for (INT i = 0; i < ARRAY_COUNT(Children); i++)
        if (Children[i])
            Children[i]->CollectStreamedTextures(Textures);
}

// Empties the slots that hold the material itself and marks its package as changed. Vtable slot 16 of UObject.
// The list is built once, for the first object that comes here, and serves all later ones: a bug of the game.
void USCX_gui_material::PostEditChange()
{
    struct FMaterialSlot {
        UMaterial **Slot;

        // A slot of the material. The name is invented.
        FMaterialSlot(UMaterial *&InSlot) : Slot(&InSlot) {}
        // No slot, written as 0. The name is invented.
        FMaterialSlot(UObject *) : Slot(&GNoMaterial) {}
    };
    static FMaterialSlot Slots[] = { Base };
    for (INT i = 0; i < ARRAY_COUNT(Slots); i++)
        if (*Slots[i].Slot == this)
            *Slots[i].Slot = 0;
    UObject::PostEditChange();
    MarkOutermostDirty(this);
}

// The color of its kind in the editor. Vtable slot 46 of USCX_gui_material; the name is invented.
bool USCX_gui_material::GetDisplayColor(FColor &Color)
{
    Color = GShaderMaterialColor;
    return true;
}

// How much light shines through, 0 to 1. Vtable slot 41 of USCX_gui_material; the name is invented.
FLOAT USCX_gui_material::GetLightingTranslucency()
{
    return 0.0f;
}

// Has the render interface set up its shader. Vtable slot 31 of USCX_gui_material; the name is invented.
void USCX_gui_material::SetupPass(FRenderInterface *RI, FMaterialPass *Pass)
{
    RI->SetMaterial(this, Pass);
}

// The bitmap that can stand for it. Vtable slot 27 of USCX_gui_material; the name is invented.
UBitmapMaterial *USCX_gui_material::GetSimpleBitmap(UBOOL &Glows, UBOOL &Unlit, UBOOL &TwoSided, UBOOL &Masked,
    BYTE &AlphaRef, UBOOL &Blended)
{
    UMaterial *Textures[] = { Base };
    return Cast<UBitmapMaterial>(Textures[0]);
}

// Adds its first texture. Vtable slot 24 of USCX_gui_material; the name is invented.
void USCX_gui_material::GetReferences(TArray<FMaterialReference> &References)
{
    UMaterial *Material = Base;
    FMaterialReference *Reference = new (References) FMaterialReference;
    Reference->Class = UMaterial::StaticClass();
    Reference->Object = Material;
}

// Takes the shader model 3 mark from its texture. Vtable slot 51 of USCX_gui_material; the name is invented.
void USCX_gui_material::ClearShaderModel3()
{
    Base->UnmarkShaderModel3();
}

// Names the slots that hold a CPU texture. Vtable slot 52 of USCX_gui_material; the name is invented.
void USCX_gui_material::CheckCPUTextures(FFeedbackContext &Ar)
{
    REPORT_CPU_TEXTURE(Ar, Base);
}

// Adds itself and its materials. Vtable slot 29 of USCX_gui_material; the name is invented.
void USCX_gui_material::CollectMaterials(TArray<UMaterial *> &Materials)
{
    Materials.AddUniqueItem(this);
    UMaterial *Children[] = { Base };
    for (INT i = 0; i < ARRAY_COUNT(Children); i++)
        if (Children[i])
            Children[i]->CollectMaterials(Materials);
}

// ---- SCX_particle_material ----

// The bitmap behind the shaders of its first texture. Vtable slot 45 of USCX_particle_material; the name is invented.
UMaterial *USCX_particle_material::GetBaseMaterial()
{
    UMaterial *Material = Base;
    if (Material) {
        if (Material->IsShaderMaterial())
            return Material->GetBaseMaterial();
        return Material;
    }
    return 0;
}

// The width of its first texture. Vtable slot 25 of USCX_particle_material, the native of that name.
INT USCX_particle_material::MaterialUSize()
{
    UMaterial *Textures[] = { Base, Normal };
    for (INT i = 0; i < ARRAY_COUNT(Textures); i++)
        if (Textures[i])
            return Textures[i]->MaterialUSize();
    return 0;
}

// The height of its first texture. Vtable slot 26 of USCX_particle_material, the native of that name.
INT USCX_particle_material::MaterialVSize()
{
    UMaterial *Textures[] = { Base, Normal };
    for (INT i = 0; i < ARRAY_COUNT(Textures); i++)
        if (Textures[i])
            return Textures[i]->MaterialVSize();
    return 0;
}

// Adds the streamed textures of its materials. Vtable slot 28 of USCX_particle_material; the name is invented.
void USCX_particle_material::CollectStreamedTextures(TArray<UTexture *> &Textures)
{
    UMaterial *Children[] = { Base, Normal };
    for (INT i = 0; i < ARRAY_COUNT(Children); i++)
        if (Children[i])
            Children[i]->CollectStreamedTextures(Textures);
}

// Empties the slots that hold the material itself and marks its package as changed. Vtable slot 16 of UObject.
// The list is built once, for the first object that comes here, and serves all later ones: a bug of the game.
void USCX_particle_material::PostEditChange()
{
    struct FMaterialSlot {
        UMaterial **Slot;

        // A slot of the material. The name is invented.
        FMaterialSlot(UMaterial *&InSlot) : Slot(&InSlot) {}
        // No slot, written as 0. The name is invented.
        FMaterialSlot(UObject *) : Slot(&GNoMaterial) {}
    };
    static FMaterialSlot Slots[] = { Base, Normal };
    for (INT i = 0; i < ARRAY_COUNT(Slots); i++)
        if (*Slots[i].Slot == this)
            *Slots[i].Slot = 0;
    UObject::PostEditChange();
    MarkOutermostDirty(this);
}

// The color of its kind in the editor. Vtable slot 46 of USCX_particle_material; the name is invented.
bool USCX_particle_material::GetDisplayColor(FColor &Color)
{
    Color = GShaderMaterialColor;
    return true;
}

// How much light shines through, 0 to 1. Vtable slot 41 of USCX_particle_material; the name is invented.
FLOAT USCX_particle_material::GetLightingTranslucency()
{
    return LightingTranslucency * (1.0f / 255.0f);
}

// Has the render interface set up its shader. Vtable slot 31 of USCX_particle_material; the name is invented.
void USCX_particle_material::SetupPass(FRenderInterface *RI, FMaterialPass *Pass)
{
    RI->SetMaterial(this, Pass);
}

// The bitmap that can stand for it. Vtable slot 27 of USCX_particle_material; the name is invented.
UBitmapMaterial *USCX_particle_material::GetSimpleBitmap(UBOOL &Glows, UBOOL &Unlit, UBOOL &TwoSided, UBOOL &Masked,
    BYTE &AlphaRef, UBOOL &Blended)
{
    UMaterial *Textures[] = { Base, Normal };
    return Cast<UBitmapMaterial>(Textures[0]);
}

// Adds its first texture. Vtable slot 24 of USCX_particle_material; the name is invented.
void USCX_particle_material::GetReferences(TArray<FMaterialReference> &References)
{
    UMaterial *Material = Base;
    FMaterialReference *Reference = new (References) FMaterialReference;
    Reference->Class = UMaterial::StaticClass();
    Reference->Object = Material;
}

// Takes the shader model 3 mark from its textures. Vtable slot 51 of USCX_particle_material; the name is invented.
void USCX_particle_material::ClearShaderModel3()
{
    if (Base)
        Base->UnmarkShaderModel3();
    if (Normal)
        Normal->UnmarkShaderModel3();
}

// Warns the editor about textures of the wrong kind in its slots. Vtable slot 30 of USCX_particle_material; the name is invented.
void USCX_particle_material::CheckTextures()
{
    if (GIsEditor) {
        if (Normal && (Normal->IsA(UCubemap::StaticClass()) || Normal->IsA(UVolumeTexture::StaticClass())))
            GWarn->AddMapWarning(0, 0, *FString::Printf(L"Invalid Normal map (%s)", GetPathName()));
    }
}

// Names the slots that hold a CPU texture. Vtable slot 52 of USCX_particle_material; the name is invented.
void USCX_particle_material::CheckCPUTextures(FFeedbackContext &Ar)
{
    REPORT_CPU_TEXTURE(Ar, Base);
    REPORT_CPU_TEXTURE(Ar, Normal);
}

// Adds itself and its materials. Vtable slot 29 of USCX_particle_material; the name is invented.
void USCX_particle_material::CollectMaterials(TArray<UMaterial *> &Materials)
{
    Materials.AddUniqueItem(this);
    UMaterial *Children[] = { Base, Normal };
    for (INT i = 0; i < ARRAY_COUNT(Children); i++)
        if (Children[i])
            Children[i]->CollectMaterials(Materials);
}

// The moving frames of its first texture. Vtable slot 48 of USCX_particle_material; the name is invented.
bool USCX_particle_material::GetFlipParams(FTexFlipParams &Params)
{
    if (BaseTransform)
        BaseTransform->GetFlipParams(Params);
    Params.UseRandomFrame = UseRandomSubdivision;
    Params.BlendBetweenFrames = BlendBetweenSubdivisions;
    return BaseTransform != 0;
}

// ---- SCX_skin_material ----

// The width of its first texture. Vtable slot 25 of USCX_skin_material, the native of that name.
INT USCX_skin_material::MaterialUSize()
{
    UMaterial *Textures[] = { 0 };
    for (INT i = 0; i < ARRAY_COUNT(Textures); i++)
        if (Textures[i])
            return Textures[i]->MaterialUSize();
    return 0;
}

// The height of its first texture. Vtable slot 26 of USCX_skin_material, the native of that name.
INT USCX_skin_material::MaterialVSize()
{
    UMaterial *Textures[] = { 0 };
    for (INT i = 0; i < ARRAY_COUNT(Textures); i++)
        if (Textures[i])
            return Textures[i]->MaterialVSize();
    return 0;
}

// Empties the slots that hold the material itself and marks its package as changed. Vtable slot 16 of UObject.
// The list is built once, for the first object that comes here, and serves all later ones: a bug of the game.
void USCX_skin_material::PostEditChange()
{
    struct FMaterialSlot {
        UMaterial **Slot;

        // A slot of the material. The name is invented.
        FMaterialSlot(UMaterial *&InSlot) : Slot(&InSlot) {}
        // No slot, written as 0. The name is invented.
        FMaterialSlot(UObject *) : Slot(&GNoMaterial) {}
    };
    static FMaterialSlot Slots[] = { 0 };
    for (INT i = 0; i < ARRAY_COUNT(Slots); i++)
        if (*Slots[i].Slot == this)
            *Slots[i].Slot = 0;
    UObject::PostEditChange();
    MarkOutermostDirty(this);
}

// The color of its kind in the editor. Vtable slot 46 of USCX_skin_material; the name is invented.
bool USCX_skin_material::GetDisplayColor(FColor &Color)
{
    Color = GShaderMaterialColor;
    return true;
}

// How much light shines through, 0 to 1. Vtable slot 41 of USCX_skin_material; the name is invented.
FLOAT USCX_skin_material::GetLightingTranslucency()
{
    return 0.0f;
}

// The bitmap that can stand for it. Vtable slot 27 of USCX_skin_material; the name is invented.
UBitmapMaterial *USCX_skin_material::GetSimpleBitmap(UBOOL &Glows, UBOOL &Unlit, UBOOL &TwoSided, UBOOL &Masked,
    BYTE &AlphaRef, UBOOL &Blended)
{
    UMaterial *Textures[] = { 0 };
    return Cast<UBitmapMaterial>(Textures[0]);
}

// ---- SCX_rain_material ----

// The bitmap behind the shaders of its first texture. Vtable slot 45 of USCX_rain_material; the name is invented.
UMaterial *USCX_rain_material::GetBaseMaterial()
{
    UMaterial *Material = Base;
    if (Material) {
        if (Material->IsShaderMaterial())
            return Material->GetBaseMaterial();
        return Material;
    }
    return 0;
}

// The width of its first texture. Vtable slot 25 of USCX_rain_material, the native of that name.
INT USCX_rain_material::MaterialUSize()
{
    UMaterial *Textures[] = { Base };
    for (INT i = 0; i < ARRAY_COUNT(Textures); i++)
        if (Textures[i])
            return Textures[i]->MaterialUSize();
    return 0;
}

// The height of its first texture. Vtable slot 26 of USCX_rain_material, the native of that name.
INT USCX_rain_material::MaterialVSize()
{
    UMaterial *Textures[] = { Base };
    for (INT i = 0; i < ARRAY_COUNT(Textures); i++)
        if (Textures[i])
            return Textures[i]->MaterialVSize();
    return 0;
}

// Adds the streamed textures of its materials. Vtable slot 28 of USCX_rain_material; the name is invented.
void USCX_rain_material::CollectStreamedTextures(TArray<UTexture *> &Textures)
{
    UMaterial *Children[] = { Base };
    for (INT i = 0; i < ARRAY_COUNT(Children); i++)
        if (Children[i])
            Children[i]->CollectStreamedTextures(Textures);
}

// Empties the slots that hold the material itself and marks its package as changed. Vtable slot 16 of UObject.
// The list is built once, for the first object that comes here, and serves all later ones: a bug of the game.
void USCX_rain_material::PostEditChange()
{
    struct FMaterialSlot {
        UMaterial **Slot;

        // A slot of the material. The name is invented.
        FMaterialSlot(UMaterial *&InSlot) : Slot(&InSlot) {}
        // No slot, written as 0. The name is invented.
        FMaterialSlot(UObject *) : Slot(&GNoMaterial) {}
    };
    static FMaterialSlot Slots[] = { Base };
    for (INT i = 0; i < ARRAY_COUNT(Slots); i++)
        if (*Slots[i].Slot == this)
            *Slots[i].Slot = 0;
    UObject::PostEditChange();
    MarkOutermostDirty(this);
}

// The color of its kind in the editor. Vtable slot 46 of USCX_rain_material; the name is invented.
bool USCX_rain_material::GetDisplayColor(FColor &Color)
{
    Color = GShaderMaterialColor;
    return true;
}

// How much light shines through, 0 to 1. Vtable slot 41 of USCX_rain_material; the name is invented.
FLOAT USCX_rain_material::GetLightingTranslucency()
{
    return 1.0f;
}

// The moving frames of its first texture. Vtable slot 48 of USCX_rain_material; the name is invented.
bool USCX_rain_material::GetFlipParams(FTexFlipParams &Params)
{
    if (BaseTransform)
        BaseTransform->GetFlipParams(Params);
    Params.UseRandomFrame = 0;
    Params.BlendBetweenFrames = 0;
    return BaseTransform != 0;
}

// The bitmap that can stand for it. Vtable slot 27 of USCX_rain_material; the name is invented.
UBitmapMaterial *USCX_rain_material::GetSimpleBitmap(UBOOL &Glows, UBOOL &Unlit, UBOOL &TwoSided, UBOOL &Masked,
    BYTE &AlphaRef, UBOOL &Blended)
{
    UMaterial *Textures[] = { Base };
    return Cast<UBitmapMaterial>(Textures[0]);
}

// Adds its first texture. Vtable slot 24 of USCX_rain_material; the name is invented.
void USCX_rain_material::GetReferences(TArray<FMaterialReference> &References)
{
    UMaterial *Material = Base;
    FMaterialReference *Reference = new (References) FMaterialReference;
    Reference->Class = UMaterial::StaticClass();
    Reference->Object = Material;
}

// Names the slots that hold a CPU texture. Vtable slot 52 of USCX_rain_material; the name is invented.
void USCX_rain_material::CheckCPUTextures(FFeedbackContext &Ar)
{
    REPORT_CPU_TEXTURE(Ar, Base);
}

// Adds itself and its materials. Vtable slot 29 of USCX_rain_material; the name is invented.
void USCX_rain_material::CollectMaterials(TArray<UMaterial *> &Materials)
{
    Materials.AddUniqueItem(this);
    UMaterial *Children[] = { Base };
    for (INT i = 0; i < ARRAY_COUNT(Children); i++)
        if (Children[i])
            Children[i]->CollectMaterials(Materials);
}

// ---- SCX_reflection_material ----

// The bitmap behind the shaders of its first texture. Vtable slot 45 of USCX_reflection_material; the name is invented.
UMaterial *USCX_reflection_material::GetBaseMaterial()
{
    UMaterial *Material = Base;
    if (Material) {
        if (Material->IsShaderMaterial())
            return Material->GetBaseMaterial();
        return Material;
    }
    return 0;
}

// The width of its first texture. Vtable slot 25 of USCX_reflection_material, the native of that name.
INT USCX_reflection_material::MaterialUSize()
{
    UMaterial *Textures[] = { Base, Dirt, CleanMask };
    for (INT i = 0; i < ARRAY_COUNT(Textures); i++)
        if (Textures[i])
            return Textures[i]->MaterialUSize();
    return 0;
}

// The height of its first texture. Vtable slot 26 of USCX_reflection_material, the native of that name.
INT USCX_reflection_material::MaterialVSize()
{
    UMaterial *Textures[] = { Base, Dirt, CleanMask };
    for (INT i = 0; i < ARRAY_COUNT(Textures); i++)
        if (Textures[i])
            return Textures[i]->MaterialVSize();
    return 0;
}

// Adds the streamed textures of its materials. Vtable slot 28 of USCX_reflection_material; the name is invented.
void USCX_reflection_material::CollectStreamedTextures(TArray<UTexture *> &Textures)
{
    UMaterial *Children[] = { Base, Dirt, CleanMask };
    for (INT i = 0; i < ARRAY_COUNT(Children); i++)
        if (Children[i])
            Children[i]->CollectStreamedTextures(Textures);
}

// Empties the slots that hold the material itself and marks its package as changed. Vtable slot 16 of UObject.
// The list is built once, for the first object that comes here, and serves all later ones: a bug of the game.
void USCX_reflection_material::PostEditChange()
{
    struct FMaterialSlot {
        UMaterial **Slot;

        // A slot of the material. The name is invented.
        FMaterialSlot(UMaterial *&InSlot) : Slot(&InSlot) {}
        // No slot, written as 0. The name is invented.
        FMaterialSlot(UObject *) : Slot(&GNoMaterial) {}
    };
    static FMaterialSlot Slots[] = { Base, Dirt, CleanMask };
    for (INT i = 0; i < ARRAY_COUNT(Slots); i++)
        if (*Slots[i].Slot == this)
            *Slots[i].Slot = 0;
    UObject::PostEditChange();
    MarkOutermostDirty(this);
}

// The color of its kind in the editor. Vtable slot 46 of USCX_reflection_material; the name is invented.
bool USCX_reflection_material::GetDisplayColor(FColor &Color)
{
    Color = GShaderMaterialColor;
    return true;
}

// How much light shines through, 0 to 1. Vtable slot 41 of USCX_reflection_material; the name is invented.
FLOAT USCX_reflection_material::GetLightingTranslucency()
{
    return 0.0f;
}

// Has the render interface set up its second pass. Vtable slot 32 of USCX_reflection_material; the name is invented.
bool USCX_reflection_material::SetupSecondPass(FRenderInterface *RI, FMaterialPass *Pass)
{
    return RI->SetSecondPass(this, Pass);
}

// The bitmap that can stand for it. Vtable slot 27 of USCX_reflection_material; the name is invented.
UBitmapMaterial *USCX_reflection_material::GetSimpleBitmap(UBOOL &Glows, UBOOL &Unlit, UBOOL &TwoSided, UBOOL &Masked,
    BYTE &AlphaRef, UBOOL &Blended)
{
    UMaterial *Textures[] = { Base, Dirt, CleanMask };
    return Cast<UBitmapMaterial>(Textures[0]);
}

// Adds its first texture. Vtable slot 24 of USCX_reflection_material; the name is invented.
void USCX_reflection_material::GetReferences(TArray<FMaterialReference> &References)
{
    UMaterial *Material = Base;
    FMaterialReference *Reference = new (References) FMaterialReference;
    Reference->Class = UMaterial::StaticClass();
    Reference->Object = Material;
}

// Names the slots that hold a CPU texture. Vtable slot 52 of USCX_reflection_material; the name is invented.
void USCX_reflection_material::CheckCPUTextures(FFeedbackContext &Ar)
{
    REPORT_CPU_TEXTURE(Ar, Base);
    REPORT_CPU_TEXTURE(Ar, Dirt);
    REPORT_CPU_TEXTURE(Ar, CleanMask);
}

// ---- SCX_state_material ----

// The bitmap behind the shaders of its first texture. Vtable slot 45 of USCX_state_material; the name is invented.
UMaterial *USCX_state_material::GetBaseMaterial()
{
    UMaterial *Material = Default;
    if (Material) {
        if (Material->IsShaderMaterial())
            return Material->GetBaseMaterial();
        return Material;
    }
    return 0;
}

// The width of its first texture. Vtable slot 25 of USCX_state_material, the native of that name.
INT USCX_state_material::MaterialUSize()
{
    UMaterial *Textures[] = { Default };
    for (INT i = 0; i < ARRAY_COUNT(Textures); i++)
        if (Textures[i])
            return Textures[i]->MaterialUSize();
    return 0;
}

// The height of its first texture. Vtable slot 26 of USCX_state_material, the native of that name.
INT USCX_state_material::MaterialVSize()
{
    UMaterial *Textures[] = { Default };
    for (INT i = 0; i < ARRAY_COUNT(Textures); i++)
        if (Textures[i])
            return Textures[i]->MaterialVSize();
    return 0;
}

// Adds the streamed textures of its materials. Vtable slot 28 of USCX_state_material; the name is invented.
void USCX_state_material::CollectStreamedTextures(TArray<UTexture *> &Textures)
{
    UMaterial *Children[] = { Default, Off, Damaged };
    for (INT i = 0; i < ARRAY_COUNT(Children); i++)
        if (Children[i])
            Children[i]->CollectStreamedTextures(Textures);
}

// Empties the slots that hold the material itself and marks its package as changed. Vtable slot 16 of UObject.
// The list is built once, for the first object that comes here, and serves all later ones: a bug of the game.
void USCX_state_material::PostEditChange()
{
    struct FMaterialSlot {
        UMaterial **Slot;

        // A slot of the material. The name is invented.
        FMaterialSlot(UMaterial *&InSlot) : Slot(&InSlot) {}
        // No slot, written as 0. The name is invented.
        FMaterialSlot(UObject *) : Slot(&GNoMaterial) {}
    };
    static FMaterialSlot Slots[] = { Default };
    for (INT i = 0; i < ARRAY_COUNT(Slots); i++)
        if (*Slots[i].Slot == this)
            *Slots[i].Slot = 0;
    UObject::PostEditChange();
    MarkOutermostDirty(this);
}

// The color of its kind in the editor. Vtable slot 46 of USCX_state_material; the name is invented.
bool USCX_state_material::GetDisplayColor(FColor &Color)
{
    Color = GShaderMaterialColor;
    return true;
}

// The bitmap that can stand for it. Vtable slot 27 of USCX_state_material; the name is invented.
UBitmapMaterial *USCX_state_material::GetSimpleBitmap(UBOOL &Glows, UBOOL &Unlit, UBOOL &TwoSided, UBOOL &Masked,
    BYTE &AlphaRef, UBOOL &Blended)
{
    UMaterial *Textures[] = { Default };
    return Cast<UBitmapMaterial>(Textures[0]);
}

// Adds its first texture. Vtable slot 24 of USCX_state_material; the name is invented.
void USCX_state_material::GetReferences(TArray<FMaterialReference> &References)
{
    UMaterial *Material = Default;
    FMaterialReference *Reference = new (References) FMaterialReference;
    Reference->Class = UMaterial::StaticClass();
    Reference->Object = Material;
}

// Passes the call on. Vtable slot 50 of USCX_state_material; the name is invented.
void USCX_state_material::SetShaderModel3()
{
    if (Default)
        Default->SetShaderModel3();
    if (Off)
        Off->SetShaderModel3();
    if (Damaged)
        Damaged->SetShaderModel3();
}

// Passes the call on. Vtable slot 51 of USCX_state_material; the name is invented.
void USCX_state_material::ClearShaderModel3()
{
    if (Default)
        Default->ClearShaderModel3();
    if (Off)
        Off->ClearShaderModel3();
    if (Damaged)
        Damaged->ClearShaderModel3();
}

// Whether the material of one of its states says so. Vtable slot 35 of USCX_state_material; the name is invented.
bool USCX_state_material::IsReflective()
{
    UMaterial *States[] = { Default, Off, Damaged };
    for (DWORD i = 0; i < ARRAY_COUNT(States); i++)
        if (States[i] && States[i]->IsReflective())
            return true;
    return false;
}

// Whether the material of one of its states says so. Vtable slot 40 of USCX_state_material; the name is invented.
bool USCX_state_material::IsSelfLit()
{
    UMaterial *States[] = { Default, Off, Damaged };
    for (DWORD i = 0; i < ARRAY_COUNT(States); i++)
        if (States[i] && States[i]->IsSelfLit())
            return true;
    return false;
}

// Whether the material of one of its states says so. Vtable slot 36 of USCX_state_material; the name is invented.
bool USCX_state_material::IsLit()
{
    UMaterial *States[] = { Default, Off, Damaged };
    for (DWORD i = 0; i < ARRAY_COUNT(States); i++)
        if (States[i] && States[i]->IsLit())
            return true;
    return false;
}

// Whether the material of one of its states says so. Vtable slot 37 of USCX_state_material; the name is invented.
bool USCX_state_material::IsTranslucent()
{
    UMaterial *States[] = { Default, Off, Damaged };
    for (DWORD i = 0; i < ARRAY_COUNT(States); i++)
        if (States[i] && States[i]->IsTranslucent())
            return true;
    return false;
}

// Whether the material of one of its states says so. Vtable slot 38 of USCX_state_material; the name is invented.
bool USCX_state_material::WritesDepth()
{
    UMaterial *States[] = { Default, Off, Damaged };
    for (DWORD i = 0; i < ARRAY_COUNT(States); i++)
        if (States[i] && States[i]->WritesDepth())
            return true;
    return false;
}

// Whether the material of one of its states says so. Vtable slot 42 of USCX_state_material; the name is invented.
bool USCX_state_material::CastsShadow()
{
    UMaterial *States[] = { Default, Off, Damaged };
    for (DWORD i = 0; i < ARRAY_COUNT(States); i++)
        if (States[i] && States[i]->CastsShadow())
            return true;
    return false;
}

// Whether the material of one of its states says so. Vtable slot 43 of USCX_state_material; the name is invented.
bool USCX_state_material::HasNormalMap()
{
    UMaterial *States[] = { Default, Off, Damaged };
    for (DWORD i = 0; i < ARRAY_COUNT(States); i++)
        if (States[i] && States[i]->HasNormalMap())
            return true;
    return false;
}

// What the first material it has says. Vtable slot 39 of USCX_state_material; the name is invented.
INT USCX_state_material::GetBlendingMode()
{
    UMaterial *States[] = { Default, Off, Damaged };
    for (DWORD i = 0; i < ARRAY_COUNT(States); i++)
        if (States[i])
            return States[i]->GetBlendingMode();
    return 0;
}

// What the first material it has says. Vtable slot 41 of USCX_state_material; the name is invented.
FLOAT USCX_state_material::GetLightingTranslucency()
{
    UMaterial *States[] = { Default, Off, Damaged };
    for (DWORD i = 0; i < ARRAY_COUNT(States); i++)
        if (States[i])
            return States[i]->GetLightingTranslucency();
    return 0.0f;
}

// What the first material it has says. Vtable slot 48 of USCX_state_material; the name is invented.
bool USCX_state_material::GetFlipParams(FTexFlipParams &Params)
{
    UMaterial *States[] = { Default, Off, Damaged };
    for (DWORD i = 0; i < ARRAY_COUNT(States); i++)
        if (States[i])
            return States[i]->GetFlipParams(Params);
    return false;
}

// Has the material of the state set up its second pass. Vtable slot 32 of USCX_state_material; the name is invented.
bool USCX_state_material::SetupSecondPass(FRenderInterface *RI, FMaterialPass *Pass)
{
    UMaterial *Material;
    switch (Pass->State) {
    case 0:
        Material = Default;
        break;
    case 1:
        Material = Off ? Off : Default;
        break;
    case 2:
        Material = Damaged ? Damaged : Default;
        break;
    default:
        Material = 0;
    }
    if (Material)
        return Material->SetupSecondPass(RI, Pass);
    return false;
}

// Has the material of the state set up its third pass. Vtable slot 33 of USCX_state_material; the name is invented.
void USCX_state_material::SetupThirdPass(FRenderInterface *RI, FMaterialPass *Pass)
{
    UMaterial *Material;
    switch (Pass->State) {
    case 0:
        Material = Default;
        break;
    case 1:
        Material = Off ? Off : Default;
        break;
    case 2:
        Material = Damaged ? Damaged : Default;
        break;
    default:
        Material = 0;
    }
    Material->SetupThirdPass(RI, Pass);
}

// The first punch-through level above 0. Vtable slot 44 of USCX_state_material; the name is invented.
BYTE USCX_state_material::GetPunchThroughLevel(AActor *Owner)
{
    UMaterial *States[] = { Default, Off, Damaged };
    for (DWORD i = 0; i < ARRAY_COUNT(States); i++)
        if (States[i]) {
            BYTE Level = States[i]->GetPunchThroughLevel(Owner);
            if (Level)
                return Level;
        }
    return 0;
}

// ---- SCX_thermalvision_material ----

// The width of its first texture. Vtable slot 25 of USCX_thermalvision_material, the native of that name.
INT USCX_thermalvision_material::MaterialUSize()
{
    UMaterial *Textures[] = { 0 };
    for (INT i = 0; i < ARRAY_COUNT(Textures); i++)
        if (Textures[i])
            return Textures[i]->MaterialUSize();
    return 0;
}

// The height of its first texture. Vtable slot 26 of USCX_thermalvision_material, the native of that name.
INT USCX_thermalvision_material::MaterialVSize()
{
    UMaterial *Textures[] = { 0 };
    for (INT i = 0; i < ARRAY_COUNT(Textures); i++)
        if (Textures[i])
            return Textures[i]->MaterialVSize();
    return 0;
}

// Empties the slots that hold the material itself and marks its package as changed. Vtable slot 16 of UObject.
// The list is built once, for the first object that comes here, and serves all later ones: a bug of the game.
void USCX_thermalvision_material::PostEditChange()
{
    struct FMaterialSlot {
        UMaterial **Slot;

        // A slot of the material. The name is invented.
        FMaterialSlot(UMaterial *&InSlot) : Slot(&InSlot) {}
        // No slot, written as 0. The name is invented.
        FMaterialSlot(UObject *) : Slot(&GNoMaterial) {}
    };
    static FMaterialSlot Slots[] = { 0 };
    for (INT i = 0; i < ARRAY_COUNT(Slots); i++)
        if (*Slots[i].Slot == this)
            *Slots[i].Slot = 0;
    UObject::PostEditChange();
    MarkOutermostDirty(this);
}

// The color of its kind in the editor. Vtable slot 46 of USCX_thermalvision_material; the name is invented.
bool USCX_thermalvision_material::GetDisplayColor(FColor &Color)
{
    Color = GShaderMaterialColor;
    return true;
}

// How much light shines through, 0 to 1. Vtable slot 41 of USCX_thermalvision_material; the name is invented.
FLOAT USCX_thermalvision_material::GetLightingTranslucency()
{
    return 0.0f;
}

// The bitmap that can stand for it. Vtable slot 27 of USCX_thermalvision_material; the name is invented.
UBitmapMaterial *USCX_thermalvision_material::GetSimpleBitmap(UBOOL &Glows, UBOOL &Unlit, UBOOL &TwoSided, UBOOL &Masked,
    BYTE &AlphaRef, UBOOL &Blended)
{
    UMaterial *Textures[] = { 0 };
    return Cast<UBitmapMaterial>(Textures[0]);
}

// Passes the call on. Vtable slot 50 of USCX_thermalvision_material; the name is invented.
void USCX_thermalvision_material::SetShaderModel3()
{
    if (BaseMaterial)
        BaseMaterial->SetShaderModel3();
}

// Passes the call on. Vtable slot 51 of USCX_thermalvision_material; the name is invented.
void USCX_thermalvision_material::ClearShaderModel3()
{
    if (BaseMaterial)
        BaseMaterial->ClearShaderModel3();
}

// ---- SCX_unlit_material ----

// The bitmap behind the shaders of its first texture. Vtable slot 45 of USCX_unlit_material; the name is invented.
UMaterial *USCX_unlit_material::GetBaseMaterial()
{
    UMaterial *Material = Base;
    if (Material) {
        if (Material->IsShaderMaterial())
            return Material->GetBaseMaterial();
        return Material;
    }
    return 0;
}

// The width of its first texture. Vtable slot 25 of USCX_unlit_material, the native of that name.
INT USCX_unlit_material::MaterialUSize()
{
    UMaterial *Textures[] = { Base };
    for (INT i = 0; i < ARRAY_COUNT(Textures); i++)
        if (Textures[i])
            return Textures[i]->MaterialUSize();
    return 0;
}

// The height of its first texture. Vtable slot 26 of USCX_unlit_material, the native of that name.
INT USCX_unlit_material::MaterialVSize()
{
    UMaterial *Textures[] = { Base };
    for (INT i = 0; i < ARRAY_COUNT(Textures); i++)
        if (Textures[i])
            return Textures[i]->MaterialVSize();
    return 0;
}

// Adds the streamed textures of its materials. Vtable slot 28 of USCX_unlit_material; the name is invented.
void USCX_unlit_material::CollectStreamedTextures(TArray<UTexture *> &Textures)
{
    UMaterial *Children[] = { Base };
    for (INT i = 0; i < ARRAY_COUNT(Children); i++)
        if (Children[i])
            Children[i]->CollectStreamedTextures(Textures);
}

// Empties the slots that hold the material itself and marks its package as changed. Vtable slot 16 of UObject.
// The list is built once, for the first object that comes here, and serves all later ones: a bug of the game.
void USCX_unlit_material::PostEditChange()
{
    struct FMaterialSlot {
        UMaterial **Slot;

        // A slot of the material. The name is invented.
        FMaterialSlot(UMaterial *&InSlot) : Slot(&InSlot) {}
        // No slot, written as 0. The name is invented.
        FMaterialSlot(UObject *) : Slot(&GNoMaterial) {}
    };
    static FMaterialSlot Slots[] = { Base };
    for (INT i = 0; i < ARRAY_COUNT(Slots); i++)
        if (*Slots[i].Slot == this)
            *Slots[i].Slot = 0;
    UObject::PostEditChange();
    MarkOutermostDirty(this);
}

// The color of its kind in the editor. Vtable slot 46 of USCX_unlit_material; the name is invented.
bool USCX_unlit_material::GetDisplayColor(FColor &Color)
{
    Color = GShaderMaterialColor;
    return true;
}

// How much light shines through, 0 to 1. Vtable slot 41 of USCX_unlit_material; the name is invented.
FLOAT USCX_unlit_material::GetLightingTranslucency()
{
    return 0.0f;
}

// The moving frames of its first texture. Vtable slot 48 of USCX_unlit_material; the name is invented.
bool USCX_unlit_material::GetFlipParams(FTexFlipParams &Params)
{
    if (BaseTransform)
        BaseTransform->GetFlipParams(Params);
    Params.UseRandomFrame = 0;
    Params.BlendBetweenFrames = 0;
    return BaseTransform != 0;
}

// The bitmap that can stand for it. Vtable slot 27 of USCX_unlit_material; the name is invented.
UBitmapMaterial *USCX_unlit_material::GetSimpleBitmap(UBOOL &Glows, UBOOL &Unlit, UBOOL &TwoSided, UBOOL &Masked,
    BYTE &AlphaRef, UBOOL &Blended)
{
    UMaterial *Textures[] = { Base };
    return Cast<UBitmapMaterial>(Textures[0]);
}

// Adds its first texture. Vtable slot 24 of USCX_unlit_material; the name is invented.
void USCX_unlit_material::GetReferences(TArray<FMaterialReference> &References)
{
    UMaterial *Material = Base;
    FMaterialReference *Reference = new (References) FMaterialReference;
    Reference->Class = UMaterial::StaticClass();
    Reference->Object = Material;
}

// Takes the shader model 3 mark from its textures. Vtable slot 51 of USCX_unlit_material; the name is invented.
void USCX_unlit_material::ClearShaderModel3()
{
    if (Base)
        Base->UnmarkShaderModel3();
}

// Names the slots that hold a CPU texture. Vtable slot 52 of USCX_unlit_material; the name is invented.
void USCX_unlit_material::CheckCPUTextures(FFeedbackContext &Ar)
{
    REPORT_CPU_TEXTURE(Ar, Base);
}

// Adds itself and its materials. Vtable slot 29 of USCX_unlit_material; the name is invented.
void USCX_unlit_material::CollectMaterials(TArray<UMaterial *> &Materials)
{
    Materials.AddUniqueItem(this);
    UMaterial *Children[] = { Base };
    for (INT i = 0; i < ARRAY_COUNT(Children); i++)
        if (Children[i])
            Children[i]->CollectMaterials(Materials);
}

// ---- SCX_volumetric_material ----

// The width of its first texture. Vtable slot 25 of USCX_volumetric_material, the native of that name.
INT USCX_volumetric_material::MaterialUSize()
{
    UMaterial *Textures[] = { 0 };
    for (INT i = 0; i < ARRAY_COUNT(Textures); i++)
        if (Textures[i])
            return Textures[i]->MaterialUSize();
    return 0;
}

// The height of its first texture. Vtable slot 26 of USCX_volumetric_material, the native of that name.
INT USCX_volumetric_material::MaterialVSize()
{
    UMaterial *Textures[] = { 0 };
    for (INT i = 0; i < ARRAY_COUNT(Textures); i++)
        if (Textures[i])
            return Textures[i]->MaterialVSize();
    return 0;
}

// Empties the slots that hold the material itself and marks its package as changed. Vtable slot 16 of UObject.
// The list is built once, for the first object that comes here, and serves all later ones: a bug of the game.
void USCX_volumetric_material::PostEditChange()
{
    struct FMaterialSlot {
        UMaterial **Slot;

        // A slot of the material. The name is invented.
        FMaterialSlot(UMaterial *&InSlot) : Slot(&InSlot) {}
        // No slot, written as 0. The name is invented.
        FMaterialSlot(UObject *) : Slot(&GNoMaterial) {}
    };
    static FMaterialSlot Slots[] = { 0 };
    for (INT i = 0; i < ARRAY_COUNT(Slots); i++)
        if (*Slots[i].Slot == this)
            *Slots[i].Slot = 0;
    UObject::PostEditChange();
    MarkOutermostDirty(this);
}

// The color of its kind in the editor. Vtable slot 46 of USCX_volumetric_material; the name is invented.
bool USCX_volumetric_material::GetDisplayColor(FColor &Color)
{
    Color = GShaderMaterialColor;
    return true;
}

// How much light shines through, 0 to 1. Vtable slot 41 of USCX_volumetric_material; the name is invented.
FLOAT USCX_volumetric_material::GetLightingTranslucency()
{
    return 0.0f;
}

// Has the render interface set up its shader. Vtable slot 31 of USCX_volumetric_material; the name is invented.
void USCX_volumetric_material::SetupPass(FRenderInterface *RI, FMaterialPass *Pass)
{
    RI->SetMaterial(this, Pass);
}

// The bitmap that can stand for it. Vtable slot 27 of USCX_volumetric_material; the name is invented.
UBitmapMaterial *USCX_volumetric_material::GetSimpleBitmap(UBOOL &Glows, UBOOL &Unlit, UBOOL &TwoSided, UBOOL &Masked,
    BYTE &AlphaRef, UBOOL &Blended)
{
    UMaterial *Textures[] = { 0 };
    return Cast<UBitmapMaterial>(Textures[0]);
}

// ---- SCX_water_material ----

// The bitmap behind the shaders of its first texture. Vtable slot 45 of USCX_water_material; the name is invented.
UMaterial *USCX_water_material::GetBaseMaterial()
{
    UMaterial *Material = Refraction;
    if (Material) {
        if (Material->IsShaderMaterial())
            return Material->GetBaseMaterial();
        return Material;
    }
    return 0;
}

// The width of its first texture. Vtable slot 25 of USCX_water_material, the native of that name.
INT USCX_water_material::MaterialUSize()
{
    UMaterial *Textures[] = { Refraction, Environment };
    for (INT i = 0; i < ARRAY_COUNT(Textures); i++)
        if (Textures[i])
            return Textures[i]->MaterialUSize();
    return 0;
}

// The height of its first texture. Vtable slot 26 of USCX_water_material, the native of that name.
INT USCX_water_material::MaterialVSize()
{
    UMaterial *Textures[] = { Refraction, Environment };
    for (INT i = 0; i < ARRAY_COUNT(Textures); i++)
        if (Textures[i])
            return Textures[i]->MaterialVSize();
    return 0;
}

// Adds the streamed textures of its materials. Vtable slot 28 of USCX_water_material; the name is invented.
void USCX_water_material::CollectStreamedTextures(TArray<UTexture *> &Textures)
{
    UMaterial *Children[] = { Refraction, Environment };
    for (INT i = 0; i < ARRAY_COUNT(Children); i++)
        if (Children[i])
            Children[i]->CollectStreamedTextures(Textures);
}

// Empties the slots that hold the material itself and marks its package as changed. Vtable slot 16 of UObject.
// The list is built once, for the first object that comes here, and serves all later ones: a bug of the game.
void USCX_water_material::PostEditChange()
{
    struct FMaterialSlot {
        UMaterial **Slot;

        // A slot of the material. The name is invented.
        FMaterialSlot(UMaterial *&InSlot) : Slot(&InSlot) {}
        // No slot, written as 0. The name is invented.
        FMaterialSlot(UObject *) : Slot(&GNoMaterial) {}
    };
    static FMaterialSlot Slots[] = { Refraction, Environment };
    for (INT i = 0; i < ARRAY_COUNT(Slots); i++)
        if (*Slots[i].Slot == this)
            *Slots[i].Slot = 0;
    UObject::PostEditChange();
    MarkOutermostDirty(this);
}

// The color of its kind in the editor. Vtable slot 46 of USCX_water_material; the name is invented.
bool USCX_water_material::GetDisplayColor(FColor &Color)
{
    Color = GShaderMaterialColor;
    return true;
}

// How much light shines through, 0 to 1. Vtable slot 41 of USCX_water_material; the name is invented.
FLOAT USCX_water_material::GetLightingTranslucency()
{
    return 0.0f;
}

// Has the render interface set up its shader. Vtable slot 31 of USCX_water_material; the name is invented.
void USCX_water_material::SetupPass(FRenderInterface *RI, FMaterialPass *Pass)
{
    RI->SetMaterial(this, Pass);
}

// The bitmap that can stand for it. Vtable slot 27 of USCX_water_material; the name is invented.
UBitmapMaterial *USCX_water_material::GetSimpleBitmap(UBOOL &Glows, UBOOL &Unlit, UBOOL &TwoSided, UBOOL &Masked,
    BYTE &AlphaRef, UBOOL &Blended)
{
    UMaterial *Textures[] = { Refraction, Environment };
    return Cast<UBitmapMaterial>(Textures[0]);
}

// Adds its first texture. Vtable slot 24 of USCX_water_material; the name is invented.
void USCX_water_material::GetReferences(TArray<FMaterialReference> &References)
{
    UMaterial *Material = Refraction;
    FMaterialReference *Reference = new (References) FMaterialReference;
    Reference->Class = UMaterial::StaticClass();
    Reference->Object = Material;
}

// Takes the shader model 3 mark from its textures. Vtable slot 55 of USCX_water_material; the name is invented.
void USCX_water_material::ClearShaderModel3Textures()
{
    if (Refraction)
        Refraction->UnmarkShaderModel3();
    if (Environment)
        Environment->UnmarkShaderModel3();
}

// Names the slots that hold a CPU texture. Vtable slot 52 of USCX_water_material; the name is invented.
void USCX_water_material::CheckCPUTextures(FFeedbackContext &Ar)
{
    REPORT_CPU_TEXTURE(Ar, Refraction);
    REPORT_CPU_TEXTURE(Ar, Environment);
}

// Adds itself and its materials. Vtable slot 29 of USCX_water_material; the name is invented.
void USCX_water_material::CollectMaterials(TArray<UMaterial *> &Materials)
{
    Materials.AddUniqueItem(this);
    UMaterial *Children[] = { Refraction, Environment };
    for (INT i = 0; i < ARRAY_COUNT(Children); i++)
        if (Children[i])
            Children[i]->CollectMaterials(Materials);
}

// ---- SCX_ALL_unlit_material ----

// The bitmap behind the shaders of its first texture. Vtable slot 45 of USCX_ALL_unlit_material; the name is invented.
UMaterial *USCX_ALL_unlit_material::GetBaseMaterial()
{
    UMaterial *Material = Base;
    if (Material) {
        if (Material->IsShaderMaterial())
            return Material->GetBaseMaterial();
        return Material;
    }
    return 0;
}

// The width of its first texture. Vtable slot 25 of USCX_ALL_unlit_material, the native of that name.
INT USCX_ALL_unlit_material::MaterialUSize()
{
    UMaterial *Textures[] = { Base };
    for (INT i = 0; i < ARRAY_COUNT(Textures); i++)
        if (Textures[i])
            return Textures[i]->MaterialUSize();
    return 0;
}

// The height of its first texture. Vtable slot 26 of USCX_ALL_unlit_material, the native of that name.
INT USCX_ALL_unlit_material::MaterialVSize()
{
    UMaterial *Textures[] = { Base };
    for (INT i = 0; i < ARRAY_COUNT(Textures); i++)
        if (Textures[i])
            return Textures[i]->MaterialVSize();
    return 0;
}

// Adds the streamed textures of its materials. Vtable slot 28 of USCX_ALL_unlit_material; the name is invented.
void USCX_ALL_unlit_material::CollectStreamedTextures(TArray<UTexture *> &Textures)
{
    UMaterial *Children[] = { Base };
    for (INT i = 0; i < ARRAY_COUNT(Children); i++)
        if (Children[i])
            Children[i]->CollectStreamedTextures(Textures);
}

// Empties the slots that hold the material itself and marks its package as changed. Vtable slot 16 of UObject.
// The list is built once, for the first object that comes here, and serves all later ones: a bug of the game.
void USCX_ALL_unlit_material::PostEditChange()
{
    struct FMaterialSlot {
        UMaterial **Slot;

        // A slot of the material. The name is invented.
        FMaterialSlot(UMaterial *&InSlot) : Slot(&InSlot) {}
        // No slot, written as 0. The name is invented.
        FMaterialSlot(UObject *) : Slot(&GNoMaterial) {}
    };
    static FMaterialSlot Slots[] = { Base };
    for (INT i = 0; i < ARRAY_COUNT(Slots); i++)
        if (*Slots[i].Slot == this)
            *Slots[i].Slot = 0;
    UObject::PostEditChange();
    MarkOutermostDirty(this);
}

// The color of its kind in the editor. Vtable slot 46 of USCX_ALL_unlit_material; the name is invented.
bool USCX_ALL_unlit_material::GetDisplayColor(FColor &Color)
{
    Color = GDeprecatedMaterialColor;
    return true;
}

// How much light shines through, 0 to 1. Vtable slot 41 of USCX_ALL_unlit_material; the name is invented.
FLOAT USCX_ALL_unlit_material::GetLightingTranslucency()
{
    return 0.0f;
}

// Has the render interface set up its shader. Vtable slot 31 of USCX_ALL_unlit_material; the name is invented.
void USCX_ALL_unlit_material::SetupPass(FRenderInterface *RI, FMaterialPass *Pass)
{
    RI->SetMaterial(this, Pass);
}

// The bitmap that can stand for it. Vtable slot 27 of USCX_ALL_unlit_material; the name is invented.
UBitmapMaterial *USCX_ALL_unlit_material::GetSimpleBitmap(UBOOL &Glows, UBOOL &Unlit, UBOOL &TwoSided, UBOOL &Masked,
    BYTE &AlphaRef, UBOOL &Blended)
{
    UMaterial *Textures[] = { Base };
    return Cast<UBitmapMaterial>(Textures[0]);
}

// Adds its first texture. Vtable slot 24 of USCX_ALL_unlit_material; the name is invented.
void USCX_ALL_unlit_material::GetReferences(TArray<FMaterialReference> &References)
{
    UMaterial *Material = Base;
    FMaterialReference *Reference = new (References) FMaterialReference;
    Reference->Class = UMaterial::StaticClass();
    Reference->Object = Material;
}

// Adds itself and its materials. Vtable slot 29 of USCX_ALL_unlit_material; the name is invented.
void USCX_ALL_unlit_material::CollectMaterials(TArray<UMaterial *> &Materials)
{
    Materials.AddUniqueItem(this);
    UMaterial *Children[] = { Base };
    for (INT i = 0; i < ARRAY_COUNT(Children); i++)
        if (Children[i])
            Children[i]->CollectMaterials(Materials);
}

// ---- SCX_BSP_basic_material ----

// The bitmap behind the shaders of its first texture. Vtable slot 45 of USCX_BSP_basic_material; the name is invented.
UMaterial *USCX_BSP_basic_material::GetBaseMaterial()
{
    UMaterial *Material = Base;
    if (Material) {
        if (Material->IsShaderMaterial())
            return Material->GetBaseMaterial();
        return Material;
    }
    return 0;
}

// The width of its first texture. Vtable slot 25 of USCX_BSP_basic_material, the native of that name.
INT USCX_BSP_basic_material::MaterialUSize()
{
    UMaterial *Textures[] = { Base, Normal, SpecularMask };
    for (INT i = 0; i < ARRAY_COUNT(Textures); i++)
        if (Textures[i])
            return Textures[i]->MaterialUSize();
    return 0;
}

// The height of its first texture. Vtable slot 26 of USCX_BSP_basic_material, the native of that name.
INT USCX_BSP_basic_material::MaterialVSize()
{
    UMaterial *Textures[] = { Base, Normal, SpecularMask };
    for (INT i = 0; i < ARRAY_COUNT(Textures); i++)
        if (Textures[i])
            return Textures[i]->MaterialVSize();
    return 0;
}

// Adds the streamed textures of its materials. Vtable slot 28 of USCX_BSP_basic_material; the name is invented.
void USCX_BSP_basic_material::CollectStreamedTextures(TArray<UTexture *> &Textures)
{
    UMaterial *Children[] = { Base, Normal, SpecularMask };
    for (INT i = 0; i < ARRAY_COUNT(Children); i++)
        if (Children[i])
            Children[i]->CollectStreamedTextures(Textures);
}

// Empties the slots that hold the material itself and marks its package as changed. Vtable slot 16 of UObject.
// The list is built once, for the first object that comes here, and serves all later ones: a bug of the game.
void USCX_BSP_basic_material::PostEditChange()
{
    struct FMaterialSlot {
        UMaterial **Slot;

        // A slot of the material. The name is invented.
        FMaterialSlot(UMaterial *&InSlot) : Slot(&InSlot) {}
        // No slot, written as 0. The name is invented.
        FMaterialSlot(UObject *) : Slot(&GNoMaterial) {}
    };
    static FMaterialSlot Slots[] = { Base, Normal, SpecularMask };
    for (INT i = 0; i < ARRAY_COUNT(Slots); i++)
        if (*Slots[i].Slot == this)
            *Slots[i].Slot = 0;
    UObject::PostEditChange();
    MarkOutermostDirty(this);
}

// The color of its kind in the editor. Vtable slot 46 of USCX_BSP_basic_material; the name is invented.
bool USCX_BSP_basic_material::GetDisplayColor(FColor &Color)
{
    Color = GDeprecatedMaterialColor;
    return true;
}

// How much light shines through, 0 to 1. Vtable slot 41 of USCX_BSP_basic_material; the name is invented.
FLOAT USCX_BSP_basic_material::GetLightingTranslucency()
{
    return 0.0f;
}

// Has the render interface set up its shader. Vtable slot 31 of USCX_BSP_basic_material; the name is invented.
void USCX_BSP_basic_material::SetupPass(FRenderInterface *RI, FMaterialPass *Pass)
{
    RI->SetMaterial(this, Pass);
}

// The bitmap that can stand for it. Vtable slot 27 of USCX_BSP_basic_material; the name is invented.
UBitmapMaterial *USCX_BSP_basic_material::GetSimpleBitmap(UBOOL &Glows, UBOOL &Unlit, UBOOL &TwoSided, UBOOL &Masked,
    BYTE &AlphaRef, UBOOL &Blended)
{
    UMaterial *Textures[] = { Base, Normal, SpecularMask };
    return Cast<UBitmapMaterial>(Textures[0]);
}

// Adds its first texture. Vtable slot 24 of USCX_BSP_basic_material; the name is invented.
void USCX_BSP_basic_material::GetReferences(TArray<FMaterialReference> &References)
{
    UMaterial *Material = Base;
    FMaterialReference *Reference = new (References) FMaterialReference;
    Reference->Class = UMaterial::StaticClass();
    Reference->Object = Material;
}

// ---- SCX_CHR_basic_material ----

// The bitmap behind the shaders of its first texture. Vtable slot 45 of USCX_CHR_basic_material; the name is invented.
UMaterial *USCX_CHR_basic_material::GetBaseMaterial()
{
    UMaterial *Material = Base;
    if (Material) {
        if (Material->IsShaderMaterial())
            return Material->GetBaseMaterial();
        return Material;
    }
    return 0;
}

// The width of its first texture. Vtable slot 25 of USCX_CHR_basic_material, the native of that name.
INT USCX_CHR_basic_material::MaterialUSize()
{
    UMaterial *Textures[] = { Base, Normal, SpecularMask };
    for (INT i = 0; i < ARRAY_COUNT(Textures); i++)
        if (Textures[i])
            return Textures[i]->MaterialUSize();
    return 0;
}

// The height of its first texture. Vtable slot 26 of USCX_CHR_basic_material, the native of that name.
INT USCX_CHR_basic_material::MaterialVSize()
{
    UMaterial *Textures[] = { Base, Normal, SpecularMask };
    for (INT i = 0; i < ARRAY_COUNT(Textures); i++)
        if (Textures[i])
            return Textures[i]->MaterialVSize();
    return 0;
}

// Adds the streamed textures of its materials. Vtable slot 28 of USCX_CHR_basic_material; the name is invented.
void USCX_CHR_basic_material::CollectStreamedTextures(TArray<UTexture *> &Textures)
{
    UMaterial *Children[] = { Base, Normal, SpecularMask };
    for (INT i = 0; i < ARRAY_COUNT(Children); i++)
        if (Children[i])
            Children[i]->CollectStreamedTextures(Textures);
}

// Empties the slots that hold the material itself and marks its package as changed. Vtable slot 16 of UObject.
// The list is built once, for the first object that comes here, and serves all later ones: a bug of the game.
void USCX_CHR_basic_material::PostEditChange()
{
    struct FMaterialSlot {
        UMaterial **Slot;

        // A slot of the material. The name is invented.
        FMaterialSlot(UMaterial *&InSlot) : Slot(&InSlot) {}
        // No slot, written as 0. The name is invented.
        FMaterialSlot(UObject *) : Slot(&GNoMaterial) {}
    };
    static FMaterialSlot Slots[] = { Base, Normal, SpecularMask };
    for (INT i = 0; i < ARRAY_COUNT(Slots); i++)
        if (*Slots[i].Slot == this)
            *Slots[i].Slot = 0;
    UObject::PostEditChange();
    MarkOutermostDirty(this);
}

// The color of its kind in the editor. Vtable slot 46 of USCX_CHR_basic_material; the name is invented.
bool USCX_CHR_basic_material::GetDisplayColor(FColor &Color)
{
    Color = GDeprecatedMaterialColor;
    return true;
}

// How much light shines through, 0 to 1. Vtable slot 41 of USCX_CHR_basic_material; the name is invented.
FLOAT USCX_CHR_basic_material::GetLightingTranslucency()
{
    return 0.0f;
}

// Has the render interface set up its shader. Vtable slot 31 of USCX_CHR_basic_material; the name is invented.
void USCX_CHR_basic_material::SetupPass(FRenderInterface *RI, FMaterialPass *Pass)
{
    RI->SetMaterial(this, Pass);
}

// The bitmap that can stand for it. Vtable slot 27 of USCX_CHR_basic_material; the name is invented.
UBitmapMaterial *USCX_CHR_basic_material::GetSimpleBitmap(UBOOL &Glows, UBOOL &Unlit, UBOOL &TwoSided, UBOOL &Masked,
    BYTE &AlphaRef, UBOOL &Blended)
{
    UMaterial *Textures[] = { Base, Normal, SpecularMask };
    return Cast<UBitmapMaterial>(Textures[0]);
}

// Adds its first texture. Vtable slot 24 of USCX_CHR_basic_material; the name is invented.
void USCX_CHR_basic_material::GetReferences(TArray<FMaterialReference> &References)
{
    UMaterial *Material = Base;
    FMaterialReference *Reference = new (References) FMaterialReference;
    Reference->Class = UMaterial::StaticClass();
    Reference->Object = Material;
}

// ---- SCX_STM_basic_material ----

// The bitmap behind the shaders of its first texture. Vtable slot 45 of USCX_STM_basic_material; the name is invented.
UMaterial *USCX_STM_basic_material::GetBaseMaterial()
{
    UMaterial *Material = Base;
    if (Material) {
        if (Material->IsShaderMaterial())
            return Material->GetBaseMaterial();
        return Material;
    }
    return 0;
}

// The width of its first texture. Vtable slot 25 of USCX_STM_basic_material, the native of that name.
INT USCX_STM_basic_material::MaterialUSize()
{
    UMaterial *Textures[] = { Base, Normal, SpecularMask };
    for (INT i = 0; i < ARRAY_COUNT(Textures); i++)
        if (Textures[i])
            return Textures[i]->MaterialUSize();
    return 0;
}

// The height of its first texture. Vtable slot 26 of USCX_STM_basic_material, the native of that name.
INT USCX_STM_basic_material::MaterialVSize()
{
    UMaterial *Textures[] = { Base, Normal, SpecularMask };
    for (INT i = 0; i < ARRAY_COUNT(Textures); i++)
        if (Textures[i])
            return Textures[i]->MaterialVSize();
    return 0;
}

// Adds the streamed textures of its materials. Vtable slot 28 of USCX_STM_basic_material; the name is invented.
void USCX_STM_basic_material::CollectStreamedTextures(TArray<UTexture *> &Textures)
{
    UMaterial *Children[] = { Base, Normal, SpecularMask };
    for (INT i = 0; i < ARRAY_COUNT(Children); i++)
        if (Children[i])
            Children[i]->CollectStreamedTextures(Textures);
}

// Empties the slots that hold the material itself and marks its package as changed. Vtable slot 16 of UObject.
// The list is built once, for the first object that comes here, and serves all later ones: a bug of the game.
void USCX_STM_basic_material::PostEditChange()
{
    struct FMaterialSlot {
        UMaterial **Slot;

        // A slot of the material. The name is invented.
        FMaterialSlot(UMaterial *&InSlot) : Slot(&InSlot) {}
        // No slot, written as 0. The name is invented.
        FMaterialSlot(UObject *) : Slot(&GNoMaterial) {}
    };
    static FMaterialSlot Slots[] = { Base, Normal, SpecularMask };
    for (INT i = 0; i < ARRAY_COUNT(Slots); i++)
        if (*Slots[i].Slot == this)
            *Slots[i].Slot = 0;
    UObject::PostEditChange();
    MarkOutermostDirty(this);
}

// The color of its kind in the editor. Vtable slot 46 of USCX_STM_basic_material; the name is invented.
bool USCX_STM_basic_material::GetDisplayColor(FColor &Color)
{
    Color = GDeprecatedMaterialColor;
    return true;
}

// How much light shines through, 0 to 1. Vtable slot 41 of USCX_STM_basic_material; the name is invented.
FLOAT USCX_STM_basic_material::GetLightingTranslucency()
{
    return 0.0f;
}

// Has the render interface set up its shader. Vtable slot 31 of USCX_STM_basic_material; the name is invented.
void USCX_STM_basic_material::SetupPass(FRenderInterface *RI, FMaterialPass *Pass)
{
    RI->SetMaterial(this, Pass);
}

// The bitmap that can stand for it. Vtable slot 27 of USCX_STM_basic_material; the name is invented.
UBitmapMaterial *USCX_STM_basic_material::GetSimpleBitmap(UBOOL &Glows, UBOOL &Unlit, UBOOL &TwoSided, UBOOL &Masked,
    BYTE &AlphaRef, UBOOL &Blended)
{
    UMaterial *Textures[] = { Base, Normal, SpecularMask };
    return Cast<UBitmapMaterial>(Textures[0]);
}

// Adds its first texture. Vtable slot 24 of USCX_STM_basic_material; the name is invented.
void USCX_STM_basic_material::GetReferences(TArray<FMaterialReference> &References)
{
    UMaterial *Material = Base;
    FMaterialReference *Reference = new (References) FMaterialReference;
    Reference->Class = UMaterial::StaticClass();
    Reference->Object = Material;
}
