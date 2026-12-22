// versus_d3d_unlit_setup.cpp -- the material setup without lights: a material becomes passes that
// blend over what is already drawn
//
// The names of the functions and of the locals are invented.

#include "versus_d3d_unlit_setup.h"

inline FD3DMaterialState *PopState(FD3DMaterialStateArray &States)
{
    INT Index = States.ArrayNum - 1;
    FD3DMaterialState *State = ((FD3DMaterialState **)States.Data)[Index];
    States.Remove(Index, 1, sizeof(FD3DMaterialState *));
    return State;
}

// Takes a free state, or makes one, and copies the template to it.
// FAKEMATCH: the original is FD3DMaterialStateArray::Get, 0x68e50. The retail link expands it here
// three times and calls it once; this twin stands for the expanded uses.
__forceinline FD3DMaterialState *GetPass(FD3DMaterialStateArray &States,
    FD3DMaterialState *Template)
{
    FD3DMaterialState *State;
    if (States.ArrayNum) {
        State = PopState(States);
    } else {
        State = new(D3DMaterialStateTag) FD3DMaterialState;
    }
    if (Template) {
        appMemcpy(State, Template, sizeof(FD3DMaterialState));
    }
    State->RefCount = 1;
    return State;
}

// FAKEMATCH: the original is FArray::Add, 0x44e0. The retail link calls it once here and expands it
// once; this twin stands for the expanded use.
__forceinline INT AddPointerExpanded(FArray &Array)
{
    INT Index = Array.ArrayNum;
    Array.ArrayNum++;
    if (Array.ArrayNum > Array.ArrayMax) {
        Array.ArrayMax = Array.ArrayNum + 3 * Array.ArrayNum / 8 + 32;
        if (!Array.Data) {
            Array.Data = GMalloc->Malloc(Array.ArrayMax * 4, L"FArray::Add");
        } else {
            Array.Data = GMalloc->Realloc(Array.Data, Array.ArrayMax * 4, L"FArray");
        }
    }
    return Index;
}

// Gives up the passes of the current state. A state that nobody holds is free for reuse.
__forceinline void ReleasePasses(FD3DRenderInterface *RI)
{
    for (INT i = 0; i < RI->CurrentState->NumPasses; i++) {
        RI->CurrentState->Passes[i]->RefCount--;
        FD3DMaterialState *Pass = RI->CurrentState->Passes[i];
        if (!Pass->RefCount) {
            RI->MaterialStates.AddItem(Pass);
        }
        RI->CurrentState->Passes[i] = 0;
    }
}

/*
================
UnnamedMaterialSetup_10c0bec8::SetMaterial

Turns the material into passes. When its class cannot be drawn on this card, the material falls back
to a simpler one and the setup starts again. Fog that was suspended becomes a last pass that blends
the fog's color in by the distance from the camera.
================
*/
void UnnamedMaterialSetup_10c0bec8::SetMaterial(FD3DRenderInterface *RI, UMaterial *Material,
    INT *NumPasses)
{
    ReleasePasses(RI);
    RI->CurrentState->NumPasses = 1;

    if (!Material || !RI->unk_2b354) {
        Material = GetDefault<UMaterial>()->DefaultMaterial;
    }

    RI->CurrentState->Passes[0] = GetPass(RI->MaterialStates, &RI->DefaultMaterialState);

    UBOOL UsedShader = 0;
    FModifierInfo ModifierInfo;

    for (;;) {
        // The material behind the modifiers, whatever its class.
        UMaterial *Rendered;
        UBOOL Result;

        if ((Rendered = CheckMaterial<UBitmapMaterial>(RI, Material, &ModifierInfo, 1)) != 0) {
            Result = RI->SetBitmapMaterial(Rendered, ModifierInfo);
        } else if ((Rendered = CheckMaterial<ULitSpecularMaterial>(RI, Material, &ModifierInfo,
                    1)) != 0) {
            ULitSpecularMaterial *LitSpecular = (ULitSpecularMaterial *)Rendered;
            Result = SetLitSpecularMaterial(RI, LitSpecular, ModifierInfo);
            if (LitSpecular->SelfIllumination) {
                FModifierInfo StageInfo = ModifierInfo;
                UBitmapMaterial *Light = CheckMaterial<UBitmapMaterial>(RI,
                    LitSpecular->SelfIllumination, &StageInfo, 0);
                if (Light) {
                    RI->CurrentState->NumPasses = 2;
                    RI->CurrentState->Passes[1] =
                        RI->MaterialStates.Get(&RI->DefaultMaterialState);
                    RI->CurrentState->Passes[1]->ZWrite = 0;
                    // The byte in all four channels of the texture factor.
                    RI->CurrentState->Passes[1]->TextureFactor =
                        (((((RI->unk_104 << 8) | RI->unk_104) << 8) | RI->unk_104) << 8) |
                        RI->unk_104;
                    RI->SetStageTexture(Light, &RI->CurrentState->Passes[1]->Stages[0]);
                    RI->CurrentState->Passes[1]->Stages[0].AlphaArg1 = D3DTA_TEXTURE;
                    RI->CurrentState->Passes[1]->Stages[0].AlphaOp = D3DTOP_SELECTARG1;
                    RI->CurrentState->Passes[1]->Stages[0].ColorArg1 = D3DTA_TEXTURE;
                    RI->CurrentState->Passes[1]->Stages[0].ColorArg2 = D3DTA_TFACTOR;
                    RI->CurrentState->Passes[1]->Stages[0].ColorOp = D3DTOP_MODULATE;
                    RI->SetStageTransform(&RI->CurrentState->Passes[1]->Stages[0], &StageInfo);
                    RI->CurrentState->Passes[1]->TwoSided = RI->CurrentState->Passes[0]->TwoSided;
                    RI->CurrentState->Passes[1]->SrcBlend = D3DBLEND_SRCALPHA;
                    RI->CurrentState->Passes[1]->DestBlend = D3DBLEND_INVSRCALPHA;
                    RI->CurrentState->Passes[1]->AlphaBlending = 1;
                    RI->CurrentState->Passes[1]->StagesUsed = 1;
                    if (LitSpecular->SelfIlluminationMask != LitSpecular->SelfIllumination) {
                        StageInfo = ModifierInfo;
                        UBitmapMaterial *Mask = CheckMaterial<UBitmapMaterial>(RI,
                            LitSpecular->SelfIlluminationMask, &StageInfo, 0);
                        if (Mask) {
                            FD3DStageState *Stage = &RI->CurrentState->Passes[1]->Stages[1];
                            RI->SetStageTexture(Mask, Stage);
                            Stage->AlphaArg1 = D3DTA_TEXTURE;
                            Stage->AlphaArg2 = D3DTA_CURRENT;
                            Stage->AlphaOp = D3DTOP_SELECTARG1;
                            Stage->ColorArg2 = D3DTA_CURRENT;
                            Stage->ColorOp = D3DTOP_SELECTARG2;
                            RI->SetStageTransform(&RI->CurrentState->Passes[1]->Stages[1],
                                &StageInfo);
                            RI->CurrentState->Passes[1]->StagesUsed = 2;
                        }
                    }
                }
            }
        } else if ((Rendered = CheckMaterial<UShader>(RI, Material, &ModifierInfo, 1)) != 0) {
            Result = SetShaderMaterial(RI, (UShader *)Rendered, ModifierInfo);
            UsedShader = 1;
        } else if ((Rendered = CheckMaterial<UCombiner>(RI, Material, &ModifierInfo, 1)) != 0) {
            Result = RI->SetBitmapMaterial(Rendered, ModifierInfo);
        } else if ((Rendered = CheckMaterial<UParticleMaterial>(RI, Material, &ModifierInfo,
                    1)) != 0) {
            Result = RI->SetParticleMaterial((UParticleMaterial *)Rendered, ModifierInfo);
        } else if ((Rendered = CheckMaterial<UProjectorMaterial>(RI, Material, &ModifierInfo,
                    1)) != 0) {
            Result = RI->SetProjectorMaterial((UProjectorMaterial *)Rendered, ModifierInfo);
        } else if ((Rendered = CheckMaterial<UConstantMaterial>(RI, Material, &ModifierInfo,
                    1)) != 0) {
            Result = RI->SetBitmapMaterial(Rendered, ModifierInfo);
        } else {
            break;
        }
        if (Result) {
            break;
        }

        if (ModifierInfo.UsedModifier) {
            ModifierInfo.UsedModifier->UseFallback = 1;
        } else if (Rendered->VirtualSlot34()) {
            Rendered->UseFallback = 1;
        } else {
            Material = GetDefault<UMaterial>()->DefaultMaterial;
        }

        for (INT i = 0; RI->CurrentState->Passes[i]; i++) {
            FD3DMaterialState *Pass = RI->CurrentState->Passes[i];
            INT Index = AddPointerExpanded(RI->MaterialStates);
            ((FD3DMaterialState **)RI->MaterialStates.Data)[Index] = Pass;
            RI->CurrentState->Passes[i] = 0;
        }
        RI->CurrentState->Passes[0] = GetPass(RI->MaterialStates, &RI->DefaultMaterialState);
        RI->CurrentState->NumPasses = 1;
    }

    // FAKEMATCH: the original of this loop is not known. Retail aligns the code below like the head
    // of a loop but has no jump back to it, as the compiler does when a flag ends the first round.
    UBOOL Done = 0;
    while (!Done) {
        if (!UsedShader) {
            RI->CurrentState->Passes[0]->AlphaBlending = 1;
            RI->CurrentState->Passes[0]->SrcBlend = D3DBLEND_DESTCOLOR;
            if (RI->CurrentState->LightingModulate2X) {
                RI->CurrentState->Passes[0]->DestBlend = D3DBLEND_SRCCOLOR;
            } else {
                RI->CurrentState->Passes[0]->DestBlend = D3DBLEND_ZERO;
            }
            RI->CurrentState->Passes[0]->ZWrite = 0;
            RI->CurrentState->Passes[0]->ZTest = 2;
        }
        Done = 1;
    }

    if (RI->CurrentState->SavedFogEnabled && RI->CurrentState->NumPasses < 8) {
        INT PassIndex = RI->CurrentState->NumPasses++;
        RI->CurrentState->Passes[PassIndex] =
            GetPass(RI->MaterialStates, &RI->DefaultMaterialState);
        FD3DMaterialState *Pass = RI->CurrentState->Passes[PassIndex];
        Pass->ZWrite = 0;
        Pass->AlphaTest = 0;
        Pass->AlphaBlending = 1;
        Pass->SrcBlend = D3DBLEND_SRCALPHA;
        Pass->DestBlend = D3DBLEND_INVSRCALPHA;
        Pass->ZTest = 2;
        Pass->PixelShader = RI->RenDev->FogShader;
        Pass->PixelShaderConstants[0] = FPlane(RI->CurrentState->SavedFogColor.R / 255.f,
            RI->CurrentState->SavedFogColor.G / 255.f, RI->CurrentState->SavedFogColor.B / 255.f,
            255.f);
        Pass->NumPixelShaderConstants = 1;
        Pass->StagesUsed = 1;
        FLOAT Scale = 1.f / (RI->CurrentState->FogEnd - RI->CurrentState->FogStart);
        Pass->Stages[0].Matrix = FMatrix(1, 0, 0, 0, 0, 1, 0, 0, 0, 0, Scale, 0,
            0, 0, -RI->CurrentState->FogStart * Scale, 1);
        Pass->Stages[0].UseMatrix = 1;
        Pass->Stages[0].TexCoordIndex = D3DTSS_TCI_CAMERASPACEPOSITION;
        Pass->Stages[0].TextureTransformFlags = D3DTTFF_COUNT3;
        Pass->Stages[0].Texture = 0;
    }

    if (NumPasses) {
        *NumPasses = RI->CurrentState->NumPasses;
    }
    RI->CurrentState->unk_558 = 0;
}

// Scaffolding for the link, not part of the unit.
void Escape(const void *Pointer);

void Driver_unlit_setup(UnnamedMaterialSetup_10c0bec8 **Setups)
{
    Escape(&GMalloc);
    Escape(&FMatrix::Identity);
    Setups[0] = new(D3DMaterialStateTag) UnnamedMaterialSetup_10c0bec8;
}
