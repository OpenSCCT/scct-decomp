// versus_d3d_projector_material.cpp -- the Direct3D render interface's setup of a projector: the
// projected texture over the base material, with the mask, the gradient and the backface test.

#define VERSUS_MATRIX_PLANES_CALLED   // retail calls the copy out of line
#include "versus_d3d_material_stages.h"
#include "versus_d3d8_interfaces.h"

enum _D3DTEXTURESTAGESTATETYPE {
    D3DTSS_BORDERCOLOR = 15
};

extern "C" FMatrix *__stdcall D3DXMatrixInverse(FMatrix *Out, FLOAT *Determinant,
    const FMatrix *M);
extern "C" FMatrix *__stdcall D3DXMatrixMultiply(FMatrix *Out, const FMatrix *A,
    const FMatrix *B);

class FBaseTexture {
public:
    virtual void VirtualSlot0();
};

// The cube map of versus_normalization_cubemap.h, which gives its members. The name is invented.
class FNormalizationCubemap : public FBaseTexture {
public:
    FNormalizationCubemap(INT InSize);

    BYTE unk_4[0x11c - 0x4];
};

// The combiner's color operations that take another material than the first.
enum EColorOperation {
    CO_Use_Color_From_Material2 = 1,
    CO_Use_Color_From_Mask = 7
};

enum ETexCoordSrc {
    TCS_Stream0,
    TCS_Stream1,
    TCS_WorldCoords = 8
};

enum ETexCoordCount {
    TCN_2DCoords,
    TCN_3DCoords
};

/*
================
UD3DRenderDevice::SetBorderColor

Sets the color that a stage shows outside its texture. The device is told only of a change.
================
*/
inline void UD3DRenderDevice::SetBorderColor(DWORD Stage, DWORD Color)
{
    if (BorderColors[Stage] != Color) {
        Direct3DDevice8->SetTextureStageState(Stage, D3DTSS_BORDERCOLOR, Color);
        BorderColors[Stage] = Color;
    }
}

/*
================
FD3DRenderInterface::SetProjectorMaterial

A static projector's vertices bring the projected coordinates with them. For the others the
coordinates come from the camera space position through the projector's matrix. The lookup of the
mask is not given the modifiers, so a chain of modifiers on the mask has no effect.
================
*/
UBOOL FD3DRenderInterface::SetProjectorMaterial(UProjectorMaterial *ProjectorMaterial,
    FModifierInfo ModifierInfo)
{
    FD3DMaterialState *State = CurrentState->Passes[0];
    INT PassIndex = 0;
    INT StageIndex = 0;
    INT ExtraStages = 0;
    INT MaxTextures = RenDev->MaxSimultaneousTextures;
    INT MaxStages = RenDev->MaxTextureBlendStages;
    UShader *Shader = Cast<UShader>(ProjectorMaterial->BaseMaterial);
    ULitSpecularMaterial *LitSpecular = Cast<ULitSpecularMaterial>(ProjectorMaterial->BaseMaterial);
    UTexture *Texture = Cast<UTexture>(ProjectorMaterial->BaseMaterial);
    UMaterial *BaseMaterial = ProjectorMaterial->BaseMaterial;
    UMaterial *Mask = 0;

    if (Texture && (Texture->bMasked || Texture->bAlphaTexture)) {
        Mask = Texture;
    } else if (Shader) {
        BaseMaterial = Shader->Diffuse;
        Mask = Shader->Opacity;
        State->TwoSided = Shader->TwoSided;
    } else if (LitSpecular) {
        Texture = CastCalled<UTexture>(LitSpecular->Diffuse);
        if (Texture && (Texture->bMasked || Texture->bAlphaTexture)) {
            Mask = LitSpecular->Diffuse;
        }
        BaseMaterial = LitSpecular->Diffuse;
        State->TwoSided = LitSpecular->TwoSided;
    }

    if (ProjectorMaterial->bStaticProjector) {
        FModifierInfo ProjectedModifierInfo;
        UBitmapMaterial *ProjectedBitmap = CheckMaterial<UBitmapMaterial>(this,
            ProjectorMaterial->Projected, &ProjectedModifierInfo, 0);
        if (ProjectedBitmap) {
            if (ProjectorMaterial->BaseMaterialBlending && BaseMaterial) {
                FModifierInfo BaseModifierInfo = ModifierInfo;
                BaseModifierInfo.TexCoordSource = TCS_Stream1;
                BaseModifierInfo.ModifyTextureTransforms = 1;
                if (!SetMaterialStages(BaseMaterial, PassIndex, StageIndex, ExtraStages,
                    BaseModifierInfo, 0, 0)) {
                    return 0;
                }
            }
            if (StageIndex >= MaxTextures + ExtraStages) {
                return 0;
            }
            SetStageTexture(ProjectedBitmap, &State->Stages[StageIndex]);
            ProjectedModifierInfo.ModifyTextureTransforms = 1;
            ProjectedModifierInfo.TexCoordSource = TCS_Stream0;
            ProjectedModifierInfo.TexCoordCount = TCN_3DCoords;
            ProjectedModifierInfo.TexCoordProjected = 1;
            SetStageTransform(&State->Stages[StageIndex], &ProjectedModifierInfo);
            switch (ProjectorMaterial->BaseMaterialBlending) {
            case PB_Modulate:
                State->Stages[StageIndex].ColorOp = D3DTOP_MODULATE2X;
                State->Stages[StageIndex].ColorArg1 = D3DTA_TEXTURE;
                State->Stages[StageIndex].ColorArg2 = D3DTA_CURRENT;
                State->Stages[StageIndex].AlphaOp = D3DTOP_SELECTARG1;
                State->Stages[StageIndex].AlphaArg1 = D3DTA_TEXTURE;
                break;
            case PB_AlphaBlend:
                State->Stages[StageIndex].ColorOp = D3DTOP_BLENDTEXTUREALPHA;
                State->Stages[StageIndex].ColorArg1 = D3DTA_TEXTURE;
                State->Stages[StageIndex].ColorArg2 = D3DTA_CURRENT;
                State->Stages[StageIndex].AlphaOp = D3DTOP_SELECTARG1;
                State->Stages[StageIndex].AlphaArg1 = D3DTA_TEXTURE;
                break;
            default:
                switch (ProjectorMaterial->FrameBufferBlending) {
                case PB_AlphaBlend:
                    State->Stages[StageIndex].ColorOp = D3DTOP_SELECTARG2;
                    State->Stages[StageIndex].ColorArg2 = D3DTA_TEXTURE;
                    State->Stages[StageIndex].AlphaOp = D3DTOP_MODULATE;
                    State->Stages[StageIndex].AlphaArg1 = D3DTA_DIFFUSE;
                    State->Stages[StageIndex].AlphaArg2 = D3DTA_TEXTURE;
                    break;
                case PB_Add:
                    State->Stages[StageIndex].ColorOp = D3DTOP_SELECTARG2;
                    State->Stages[StageIndex].ColorArg1 = D3DTA_DIFFUSE | D3DTA_ALPHAREPLICATE;
                    State->Stages[StageIndex].ColorArg2 = D3DTA_TEXTURE;
                    State->Stages[StageIndex].AlphaOp = D3DTOP_SELECTARG2;
                    State->Stages[StageIndex].AlphaArg2 = D3DTA_TEXTURE;
                    break;
                default:
                    State->Stages[StageIndex].ColorOp = D3DTOP_BLENDDIFFUSEALPHA;
                    State->Stages[StageIndex].ColorArg1 = D3DTA_TEXTURE;
                    State->Stages[StageIndex].ColorArg2 = D3DTA_TFACTOR;
                    State->Stages[StageIndex].AlphaOp = D3DTOP_SELECTARG1;
                    State->Stages[StageIndex].AlphaArg1 = D3DTA_TEXTURE;
                    State->TextureFactor = FColor(127, 127, 127, 0);
                    break;
                }
                break;
            }
            StageIndex++;
            if (ProjectorMaterial->bBorderClampMode) {
                INT ProjectedStage = StageIndex - 1;
                State->Stages[ProjectedStage].AddressU = D3DTADDRESS_BORDER;
                State->Stages[ProjectedStage].AddressV = D3DTADDRESS_BORDER;
                RenDev->SetBorderColor(ProjectedStage,
                    ProjectorMaterial->FrameBufferBlending == PB_None ||
                    ProjectorMaterial->FrameBufferBlending == PB_Modulate ? 0x808080 : 0);
            }
        } else {
            ProjectedModifierInfo.ModifyTextureTransforms = 1;
            ProjectedModifierInfo.TexCoordSource = TCS_Stream0;
            ProjectedModifierInfo.TexCoordCount = TCN_3DCoords;
            ProjectedModifierInfo.TexCoordProjected = 1;
            if (!SetMaterialStages(ProjectorMaterial->Projected, PassIndex, StageIndex,
                ExtraStages, ProjectedModifierInfo, 0, 0)) {
                return 0;
            }
            if (ProjectorMaterial->bBorderClampMode) {
                INT ProjectedStage = StageIndex - 1;
                State->Stages[ProjectedStage].AddressU = D3DTADDRESS_BORDER;
                State->Stages[ProjectedStage].AddressV = D3DTADDRESS_BORDER;
                RenDev->SetBorderColor(ProjectedStage,
                    ProjectorMaterial->FrameBufferBlending == PB_None ||
                    ProjectorMaterial->FrameBufferBlending == PB_Modulate ? 0x808080 : 0);
            }
            if (ProjectorMaterial->BaseMaterialBlending && BaseMaterial) {
                FModifierInfo BaseModifierInfo = ModifierInfo;
                UBitmapMaterial *BaseBitmap =
                    CheckMaterial<UBitmapMaterial>(this, BaseMaterial, &BaseModifierInfo, 0);
                if (!BaseBitmap) {
                    UCombiner *Combiner =
                        CheckMaterial<UCombiner>(this, BaseMaterial, &BaseModifierInfo, 0);
                    if (!Combiner) {
                        return 0;
                    }
                    switch (Combiner->CombineOperation) {
                    case CO_Use_Color_From_Material2:
                        BaseBitmap = CheckMaterial<UBitmapMaterial>(this, Combiner->Material2,
                            &BaseModifierInfo, 0);
                        break;
                    case CO_Use_Color_From_Mask:
                        BaseBitmap = CheckMaterial<UBitmapMaterial>(this, Combiner->Mask,
                            &BaseModifierInfo, 0);
                        break;
                    default:
                        BaseBitmap = CheckMaterial<UBitmapMaterial>(this, Combiner->Material1,
                            &BaseModifierInfo, 0);
                        break;
                    }
                    if (!BaseBitmap) {
                        return 0;
                    }
                }
                if (StageIndex >= MaxTextures + ExtraStages) {
                    return 0;
                }
                SetStageTexture(BaseBitmap, &State->Stages[StageIndex]);
                SetStageTransform(&State->Stages[StageIndex], &BaseModifierInfo);
                State->Stages[StageIndex].TexCoordIndex = 1;
                if (ProjectorMaterial->FrameBufferBlending == PB_AlphaBlend &&
                    Mask == BaseMaterial) {
                    State->Stages[StageIndex].AlphaOp = D3DTOP_MODULATE2X;
                    State->Stages[StageIndex].AlphaArg1 = D3DTA_TEXTURE;
                    State->Stages[StageIndex].AlphaArg2 = D3DTA_CURRENT;
                    Mask = 0;
                } else {
                    State->Stages[StageIndex].AlphaOp = D3DTOP_SELECTARG2;
                    State->Stages[StageIndex].AlphaArg1 = D3DTA_TEXTURE;
                    State->Stages[StageIndex].AlphaArg2 = D3DTA_CURRENT;
                }
                switch (ProjectorMaterial->BaseMaterialBlending) {
                case PB_Modulate:
                    State->Stages[StageIndex].ColorOp = D3DTOP_MODULATE2X;
                    State->Stages[StageIndex].ColorArg1 = D3DTA_TEXTURE;
                    State->Stages[StageIndex].ColorArg2 = D3DTA_CURRENT;
                    break;
                case PB_AlphaBlend:
                    State->Stages[StageIndex].ColorOp = D3DTOP_BLENDTEXTUREALPHA;
                    State->Stages[StageIndex].ColorArg1 = D3DTA_TEXTURE;
                    State->Stages[StageIndex].ColorArg2 = D3DTA_CURRENT;
                    break;
                default:
                    State->Stages[StageIndex].ColorOp = D3DTOP_SELECTARG1;
                    State->Stages[StageIndex].ColorArg1 = D3DTA_TEXTURE;
                    break;
                }
                StageIndex++;
            }
        }

        if (Mask) {
            if (StageIndex >= MaxTextures + ExtraStages) {
                return 0;
            }
            FModifierInfo MaskModifierInfo = ModifierInfo;
            UBitmapMaterial *MaskBitmap = CheckMaterial<UBitmapMaterial>(this, Mask, 0, 0);
            if (!MaskBitmap) {
                return 0;
            }
            SetStageTexture(MaskBitmap, &State->Stages[StageIndex]);
            SetStageTransform(&State->Stages[StageIndex], &MaskModifierInfo);
            State->Stages[StageIndex].TexCoordIndex = 1;
            switch (ProjectorMaterial->FrameBufferBlending) {
            case PB_AlphaBlend:
                State->Stages[StageIndex].ColorOp = D3DTOP_SELECTARG2;
                State->Stages[StageIndex].ColorArg2 = D3DTA_CURRENT;
                State->Stages[StageIndex].AlphaOp = D3DTOP_MODULATE;
                State->Stages[StageIndex].AlphaArg1 = D3DTA_TEXTURE;
                State->Stages[StageIndex].AlphaArg2 = D3DTA_CURRENT;
                break;
            case PB_Add:
                State->Stages[StageIndex].ColorOp = D3DTOP_MODULATE;
                State->Stages[StageIndex].ColorArg1 = D3DTA_TEXTURE | D3DTA_ALPHAREPLICATE;
                State->Stages[StageIndex].ColorArg2 = D3DTA_CURRENT;
                State->Stages[StageIndex].AlphaOp = D3DTOP_SELECTARG2;
                State->Stages[StageIndex].AlphaArg2 = D3DTA_CURRENT;
                break;
            default:
                State->Stages[StageIndex].ColorOp = D3DTOP_BLENDTEXTUREALPHA;
                State->Stages[StageIndex].ColorArg1 = D3DTA_CURRENT;
                State->Stages[StageIndex].ColorArg2 = D3DTA_TFACTOR;
                State->Stages[StageIndex].AlphaOp = D3DTOP_SELECTARG1;
                State->Stages[StageIndex].AlphaArg1 = D3DTA_CURRENT;
                State->TextureFactor = FColor(127, 127, 127, 0);
                break;
            }
            StageIndex++;
        }

        if (!RenDev->unk_4100 &&
            (ProjectorMaterial->BaseMaterialBlending || !ProjectedBitmap) &&
            (ProjectorMaterial->bGradient || !ProjectorMaterial->bProjectOnBackfaces)) {
            if (StageIndex >= MaxStages) {
                return 0;
            }
            switch (ProjectorMaterial->FrameBufferBlending) {
            case PB_AlphaBlend:
                State->Stages[StageIndex].ColorOp = D3DTOP_SELECTARG2;
                State->Stages[StageIndex].ColorArg2 = D3DTA_CURRENT;
                State->Stages[StageIndex].AlphaOp = D3DTOP_MODULATE;
                State->Stages[StageIndex].AlphaArg1 = D3DTA_DIFFUSE;
                State->Stages[StageIndex].AlphaArg2 = D3DTA_CURRENT;
                break;
            case PB_Add:
                State->Stages[StageIndex].ColorOp = D3DTOP_MODULATE;
                State->Stages[StageIndex].ColorArg1 = D3DTA_DIFFUSE | D3DTA_ALPHAREPLICATE;
                State->Stages[StageIndex].ColorArg2 = D3DTA_CURRENT;
                State->Stages[StageIndex].AlphaOp = D3DTOP_SELECTARG2;
                State->Stages[StageIndex].AlphaArg2 = D3DTA_CURRENT;
                break;
            default:
                State->Stages[StageIndex].ColorOp = D3DTOP_BLENDDIFFUSEALPHA;
                State->Stages[StageIndex].ColorArg1 = D3DTA_CURRENT;
                State->Stages[StageIndex].ColorArg2 = D3DTA_TFACTOR;
                State->Stages[StageIndex].AlphaOp = D3DTOP_SELECTARG1;
                State->Stages[StageIndex].AlphaArg1 = D3DTA_CURRENT;
                State->TextureFactor = FColor(127, 127, 127, 0);
                break;
            }
            StageIndex++;
            if (MaxStages > MaxTextures) {
                ExtraStages++;
            }
        }
    } else {
        FMatrix CameraToWorld;
        FMatrix ProjectionMatrix;
        D3DXMatrixInverse(&CameraToWorld, 0, &CurrentState->WorldToCamera);
        D3DXMatrixMultiply(&ProjectionMatrix, &CameraToWorld, &ProjectorMaterial->Matrix);
        INT ProjectedStage;
        FModifierInfo ProjectedModifierInfo;
        UBitmapMaterial *ProjectedBitmap = CheckMaterial<UBitmapMaterial>(this,
            ProjectorMaterial->Projected, &ProjectedModifierInfo, 0);
        if (ProjectedBitmap) {
            if (ProjectorMaterial->BaseMaterialBlending && BaseMaterial) {
                if (!SetMaterialStages(BaseMaterial, PassIndex, StageIndex, ExtraStages,
                    ModifierInfo, 0, 0)) {
                    return 0;
                }
            }
            if (StageIndex >= MaxTextures + ExtraStages) {
                return 0;
            }
            SetStageTexture(ProjectedBitmap, &State->Stages[StageIndex]);
            D3DXMatrixMultiply(&State->Stages[StageIndex].Matrix, &ProjectionMatrix,
                &ProjectedModifierInfo.Matrix);
            State->Stages[StageIndex].TextureTransformFlags = D3DTTFF_COUNT3;
            State->Stages[StageIndex].TexCoordIndex = D3DTSS_TCI_CAMERASPACEPOSITION;
            State->Stages[StageIndex].UseMatrix = 1;
            if (ProjectorMaterial->bProjected) {
                State->Stages[StageIndex].TextureTransformFlags |= D3DTTFF_PROJECTED;
            }
            switch (ProjectorMaterial->BaseMaterialBlending) {
            case PB_Modulate:
                State->Stages[StageIndex].ColorOp = D3DTOP_MODULATE2X;
                State->Stages[StageIndex].ColorArg1 = D3DTA_TEXTURE;
                State->Stages[StageIndex].ColorArg2 = D3DTA_CURRENT;
                State->Stages[StageIndex].AlphaOp = D3DTOP_SELECTARG1;
                State->Stages[StageIndex].AlphaArg1 = D3DTA_TEXTURE;
                break;
            case PB_AlphaBlend:
                State->Stages[StageIndex].ColorOp = D3DTOP_BLENDTEXTUREALPHA;
                State->Stages[StageIndex].ColorArg1 = D3DTA_TEXTURE;
                State->Stages[StageIndex].ColorArg2 = D3DTA_CURRENT;
                State->Stages[StageIndex].AlphaOp = D3DTOP_SELECTARG1;
                State->Stages[StageIndex].AlphaArg1 = D3DTA_TEXTURE;
                break;
            default:
                State->Stages[StageIndex].ColorOp = D3DTOP_SELECTARG1;
                State->Stages[StageIndex].ColorArg1 = D3DTA_TEXTURE;
                State->Stages[StageIndex].AlphaOp = D3DTOP_SELECTARG1;
                State->Stages[StageIndex].AlphaArg1 = D3DTA_TEXTURE;
                break;
            }
            StageIndex++;
            ProjectedStage = StageIndex - 1;
        } else {
            ProjectedModifierInfo.ModifyTextureTransforms = 1;
            ProjectedModifierInfo.TexCoordSource = TCS_WorldCoords;
            ProjectedModifierInfo.TexCoordCount = TCN_3DCoords;
            ProjectedModifierInfo.TexCoordProjected = ProjectorMaterial->bProjected;
            ProjectedModifierInfo.Matrix = ProjectorMaterial->Matrix;
            if (!SetMaterialStages(ProjectorMaterial->Projected, PassIndex, StageIndex,
                ExtraStages, ProjectedModifierInfo, 0, 0)) {
                return 0;
            }
            ProjectedStage = StageIndex - 1;
            if (ProjectorMaterial->BaseMaterialBlending && BaseMaterial) {
                FModifierInfo BaseModifierInfo = ModifierInfo;
                UBitmapMaterial *BaseBitmap =
                    CheckMaterial<UBitmapMaterial>(this, BaseMaterial, &BaseModifierInfo, 0);
                if (!BaseBitmap) {
                    UCombiner *Combiner =
                        CheckMaterial<UCombiner>(this, BaseMaterial, &BaseModifierInfo, 0);
                    if (!Combiner) {
                        return 0;
                    }
                    switch (Combiner->CombineOperation) {
                    case CO_Use_Color_From_Material2:
                        BaseBitmap = CheckMaterial<UBitmapMaterial>(this, Combiner->Material2,
                            &BaseModifierInfo, 0);
                        break;
                    case CO_Use_Color_From_Mask:
                        BaseBitmap = CheckMaterial<UBitmapMaterial>(this, Combiner->Mask,
                            &BaseModifierInfo, 0);
                        break;
                    default:
                        BaseBitmap = CheckMaterial<UBitmapMaterial>(this, Combiner->Material1,
                            &BaseModifierInfo, 0);
                        break;
                    }
                    if (!BaseBitmap) {
                        return 0;
                    }
                }
                if (StageIndex >= MaxTextures + ExtraStages) {
                    return 0;
                }
                SetStageTexture(BaseBitmap, &State->Stages[StageIndex]);
                SetStageTransform(&State->Stages[StageIndex], &BaseModifierInfo);
                switch (ProjectorMaterial->BaseMaterialBlending) {
                case PB_Modulate:
                    State->Stages[StageIndex].ColorOp = D3DTOP_MODULATE2X;
                    State->Stages[StageIndex].ColorArg1 = D3DTA_TEXTURE;
                    State->Stages[StageIndex].ColorArg2 = D3DTA_CURRENT;
                    State->Stages[StageIndex].AlphaOp = D3DTOP_MODULATE2X;
                    State->Stages[StageIndex].AlphaArg1 = D3DTA_TEXTURE;
                    State->Stages[StageIndex].AlphaArg2 = D3DTA_CURRENT;
                    break;
                case PB_AlphaBlend:
                    State->Stages[StageIndex].ColorOp = D3DTOP_BLENDTEXTUREALPHA;
                    State->Stages[StageIndex].ColorArg1 = D3DTA_TEXTURE;
                    State->Stages[StageIndex].ColorArg2 = D3DTA_CURRENT;
                    State->Stages[StageIndex].AlphaOp = D3DTOP_BLENDTEXTUREALPHA;
                    State->Stages[StageIndex].AlphaArg1 = D3DTA_TEXTURE;
                    State->Stages[StageIndex].AlphaArg2 = D3DTA_CURRENT;
                    break;
                default:
                    State->Stages[StageIndex].ColorOp = D3DTOP_SELECTARG1;
                    State->Stages[StageIndex].ColorArg1 = D3DTA_TEXTURE;
                    State->Stages[StageIndex].AlphaOp = D3DTOP_SELECTARG1;
                    State->Stages[StageIndex].AlphaArg1 = D3DTA_TEXTURE;
                    break;
                }
                StageIndex++;
            }
        }

        if (ProjectorMaterial->bBorderClampMode) {
            State->Stages[ProjectedStage].AddressU = D3DTADDRESS_BORDER;
            State->Stages[ProjectedStage].AddressV = D3DTADDRESS_BORDER;
            RenDev->SetBorderColor(ProjectedStage,
                ProjectorMaterial->FrameBufferBlending == PB_None ||
                ProjectorMaterial->FrameBufferBlending == PB_Modulate ? 0x808080 : 0);
        }

        if (ProjectorMaterial->bGradient) {
            FMatrix GradientMatrix;
            D3DXMatrixMultiply(&GradientMatrix, &CameraToWorld, &ProjectorMaterial->GradientMatrix);
            if (StageIndex < MaxTextures + ExtraStages) {
                SetStageTexture(ProjectorMaterial->Gradient, &State->Stages[StageIndex]);
                State->Stages[StageIndex].UseMatrix = 1;
                State->Stages[StageIndex].TexCoordIndex = D3DTSS_TCI_CAMERASPACEPOSITION;
                State->Stages[StageIndex].TextureTransformFlags = D3DTTFF_COUNT3;
                State->Stages[StageIndex].Matrix = GradientMatrix;
                switch (ProjectorMaterial->FrameBufferBlending) {
                case PB_AlphaBlend:
                    State->Stages[StageIndex].ColorOp = D3DTOP_SELECTARG2;
                    State->Stages[StageIndex].ColorArg2 = D3DTA_CURRENT;
                    State->Stages[StageIndex].AlphaOp = D3DTOP_MODULATE;
                    State->Stages[StageIndex].AlphaArg1 = D3DTA_TEXTURE;
                    State->Stages[StageIndex].AlphaArg2 = D3DTA_CURRENT;
                    break;
                case PB_Add:
                    State->Stages[StageIndex].ColorOp = D3DTOP_MODULATE;
                    State->Stages[StageIndex].ColorArg1 = D3DTA_TEXTURE | D3DTA_ALPHAREPLICATE;
                    State->Stages[StageIndex].ColorArg2 = D3DTA_CURRENT;
                    State->Stages[StageIndex].AlphaOp = D3DTOP_SELECTARG2;
                    State->Stages[StageIndex].AlphaArg2 = D3DTA_CURRENT;
                    break;
                default:
                    State->Stages[StageIndex].ColorOp = D3DTOP_BLENDTEXTUREALPHA;
                    State->Stages[StageIndex].ColorArg1 = D3DTA_CURRENT;
                    State->Stages[StageIndex].ColorArg2 = D3DTA_TFACTOR;
                    State->Stages[StageIndex].AlphaOp = D3DTOP_SELECTARG1;
                    State->Stages[StageIndex].AlphaArg1 = D3DTA_CURRENT;
                    State->TextureFactor = FColor(127, 127, 127, 0);
                    break;
                }
                StageIndex++;
            } else {
                return 0;
            }
        }

        if (ProjectorMaterial->bProjectOnAlpha && Mask) {
            if (StageIndex < MaxTextures + ExtraStages) {
                FModifierInfo MaskModifierInfo = ModifierInfo;
                UBitmapMaterial *MaskBitmap = CheckMaterial<UBitmapMaterial>(this, Mask, 0, 0);
                if (!MaskBitmap) {
                    return 0;
                }
                SetStageTexture(MaskBitmap, &State->Stages[StageIndex]);
                SetStageTransform(&State->Stages[StageIndex], &MaskModifierInfo);
                switch (ProjectorMaterial->FrameBufferBlending) {
                case PB_AlphaBlend:
                    State->Stages[StageIndex].ColorOp = D3DTOP_SELECTARG2;
                    State->Stages[StageIndex].ColorArg2 = D3DTA_CURRENT;
                    State->Stages[StageIndex].AlphaOp = D3DTOP_MODULATE;
                    State->Stages[StageIndex].AlphaArg1 = D3DTA_TEXTURE;
                    State->Stages[StageIndex].AlphaArg2 = D3DTA_CURRENT;
                    break;
                case PB_Add:
                    State->Stages[StageIndex].ColorOp = D3DTOP_MODULATE;
                    State->Stages[StageIndex].ColorArg1 = D3DTA_TEXTURE | D3DTA_ALPHAREPLICATE;
                    State->Stages[StageIndex].ColorArg2 = D3DTA_CURRENT;
                    State->Stages[StageIndex].AlphaOp = D3DTOP_SELECTARG2;
                    State->Stages[StageIndex].AlphaArg2 = D3DTA_CURRENT;
                    break;
                default:
                    State->Stages[StageIndex].ColorOp = D3DTOP_BLENDTEXTUREALPHA;
                    State->Stages[StageIndex].ColorArg1 = D3DTA_CURRENT;
                    State->Stages[StageIndex].ColorArg2 = D3DTA_TFACTOR;
                    State->Stages[StageIndex].AlphaOp = D3DTOP_SELECTARG1;
                    State->Stages[StageIndex].AlphaArg1 = D3DTA_CURRENT;
                    State->TextureFactor = FColor(127, 127, 127, 0);
                    break;
                }
                StageIndex++;
            } else {
                return 0;
            }
        }

        if (!ProjectorMaterial->bProjectOnBackfaces) {
            static FNormalizationCubemap NormalizationCubemap(32);
            if (StageIndex < MaxTextures + ExtraStages) {
                State->Stages[StageIndex].Texture = CacheTexture(&NormalizationCubemap);
                State->Stages[StageIndex].UseMatrix = 1;
                State->Stages[StageIndex].TexCoordIndex = D3DTSS_TCI_CAMERASPACENORMAL;
                State->Stages[StageIndex].TextureTransformFlags = D3DTTFF_COUNT3;
                State->Stages[StageIndex].AddressU = RenDev->DefaultTexAddress;
                State->Stages[StageIndex].AddressV = RenDev->DefaultTexAddress;
                State->Stages[StageIndex].AddressW = RenDev->DefaultTexAddress;
                FCoords Coords = ProjectionMatrix.Coords();
                Coords.XAxis.Normalize();
                Coords.YAxis.Normalize();
                Coords.ZAxis.Normalize();
                State->Stages[StageIndex].Matrix.M[0][0] = Coords.XAxis.X;
                State->Stages[StageIndex].Matrix.M[1][0] = Coords.XAxis.Y;
                State->Stages[StageIndex].Matrix.M[2][0] = Coords.XAxis.Z;
                State->Stages[StageIndex].Matrix.M[3][0] = 0.f;
                State->Stages[StageIndex].Matrix.M[0][1] = Coords.YAxis.X;
                State->Stages[StageIndex].Matrix.M[1][1] = Coords.YAxis.Y;
                State->Stages[StageIndex].Matrix.M[2][1] = Coords.YAxis.Z;
                State->Stages[StageIndex].Matrix.M[3][1] = 0.f;
                State->Stages[StageIndex].Matrix.M[0][2] = -Coords.ZAxis.X;
                State->Stages[StageIndex].Matrix.M[1][2] = -Coords.ZAxis.Y;
                State->Stages[StageIndex].Matrix.M[2][2] = -Coords.ZAxis.Z;
                State->Stages[StageIndex].Matrix.M[3][2] = 0.f;
                State->Stages[StageIndex].Matrix.M[2][3] = 0.f;
                State->Stages[StageIndex].Matrix.M[3][3] = 1.f;
                switch (ProjectorMaterial->FrameBufferBlending) {
                case PB_AlphaBlend:
                    State->Stages[StageIndex].ColorOp = D3DTOP_SELECTARG2;
                    State->Stages[StageIndex].ColorArg2 = D3DTA_CURRENT;
                    State->Stages[StageIndex].AlphaOp = D3DTOP_MODULATE;
                    State->Stages[StageIndex].AlphaArg1 = D3DTA_TEXTURE;
                    State->Stages[StageIndex].AlphaArg2 = D3DTA_CURRENT;
                    break;
                case PB_Add:
                    State->Stages[StageIndex].ColorOp = D3DTOP_MODULATE;
                    State->Stages[StageIndex].ColorArg1 = D3DTA_TEXTURE;
                    State->Stages[StageIndex].ColorArg2 = D3DTA_CURRENT;
                    State->Stages[StageIndex].AlphaOp = D3DTOP_SELECTARG2;
                    State->Stages[StageIndex].AlphaArg2 = D3DTA_CURRENT;
                    break;
                default:
                    State->Stages[StageIndex].ColorOp = D3DTOP_BLENDTEXTUREALPHA;
                    State->Stages[StageIndex].ColorArg1 = D3DTA_CURRENT;
                    State->Stages[StageIndex].ColorArg2 = D3DTA_TFACTOR;
                    State->Stages[StageIndex].AlphaOp = D3DTOP_SELECTARG1;
                    State->Stages[StageIndex].AlphaArg1 = D3DTA_CURRENT;
                    State->TextureFactor = FColor(127, 127, 127, 0);
                    break;
                }
                StageIndex++;
            } else {
                return 0;
            }
        }
    }

    State->TwoSided = ProjectorMaterial->bTwoSided;
    State->AlphaBlending = 1;
    State->ZWrite = 0;
    switch (ProjectorMaterial->FrameBufferBlending) {
    case PB_AlphaBlend:
        State->SrcBlend = D3DBLEND_SRCALPHA;
        State->DestBlend = D3DBLEND_INVSRCALPHA;
        break;
    case PB_Add:
        State->SrcBlend = D3DBLEND_ONE;
        State->DestBlend = D3DBLEND_ONE;
        State->OverrideFogColor = 1;
        State->FogColor = FColor(0, 0, 0, 0);
        break;
    default:
        State->SrcBlend = D3DBLEND_DESTCOLOR;
        State->DestBlend = D3DBLEND_SRCCOLOR;
        State->OverrideFogColor = 1;
        State->FogColor = FColor(127, 127, 127, 0);
        break;
    }

    CurrentState->Passes[PassIndex]->StagesUsed = StageIndex;
    PassIndex++;
    CurrentState->NumPasses = PassIndex;
    return PassIndex == 1;
}

// Scaffolding for the link, not part of the unit.
UBOOL Driver_SetProjectorMaterial(FD3DRenderInterface *RI, UProjectorMaterial *ProjectorMaterial,
    const FModifierInfo &ModifierInfo)
{
    return RI->SetProjectorMaterial(ProjectorMaterial, ModifierInfo);
}
