// versus_d3d_lit_set_material.cpp -- how the lit setup turns a material into passes
//
// Class, function and local names are invented unless a comment says otherwise.

#define VERSUS_MATRIX_PLANES_CALLED   // retail calls the copy out of line
#include "versus_d3d_lit_set_material.h"

// The setup that draws a material with its lighting. The vtable is at 0x30be78. Only what this file
// needs of the class is declared.
class FD3DLitSetup {
public:
    virtual void Set(FD3DRenderInterface *RI);
    virtual void SetMaterial(FD3DRenderInterface *RI, UMaterial *Material, INT *NumPasses);
};

// Takes a free state, or makes one, and copies the template to it.
// FAKEMATCH: the original is FD3DMaterialStateArray::Get, 0x68e50. The retail link expands it here
// twice and calls it once; this twin stands for the expanded uses.
__forceinline FD3DMaterialState *GetPass(FD3DMaterialStateArray &States,
    FD3DMaterialState *Template)
{
    FD3DMaterialState *State;
    if (States.ArrayNum) {
        State = States.Pop();
    } else {
        State = new(L"D3DMaterialState") FD3DMaterialState;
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

// Gives all passes back and starts again with one that holds the default state.
__forceinline void RestartPasses(FD3DRenderInterface *RI)
{
    for (INT i = 0; RI->CurrentState->Passes[i]; i++) {
        FD3DMaterialState *Pass = RI->CurrentState->Passes[i];
        INT Index = AddPointerExpanded(RI->MaterialStates);
        ((FD3DMaterialState **)RI->MaterialStates.Data)[Index] = Pass;
        RI->CurrentState->Passes[i] = 0;
    }
    RI->CurrentState->Passes[0] = GetPass(RI->MaterialStates, &RI->DefaultMaterialState);
    RI->CurrentState->NumPasses = 1;
}

// Fills the passes from the material below the modifiers, by its class. Returns 0 when the card
// cannot draw it. A material of no known class keeps the default pass.
__forceinline UBOOL TryMaterial(FD3DRenderInterface *RI, UMaterial *Material,
    FModifierInfo &ModifierInfo, UMaterial *&Supported)
{
    UBOOL Success;

    Material->CheckFallback()->VirtualSlot25(RI->LockedViewport->Actor->Level->TimeSeconds);

    if ((Supported = CheckMaterial<UBitmapMaterial>(RI, Material, &ModifierInfo, 1)) != 0) {
        Success = RI->SetBitmapMaterial(Supported, ModifierInfo);
    } else if ((Supported = CheckMaterial<ULitSpecularMaterial>(RI, Material, &ModifierInfo,
        1)) != 0) {
        ULitSpecularMaterial *LitSpecular = (ULitSpecularMaterial *)Supported;
        Success = RI->SetLitSpecularMaterial(LitSpecular, ModifierInfo);
        // The self-illumination blends over the lit pass in a pass of its own.
        if (LitSpecular->SelfIllumination) {
            FModifierInfo GlowInfo = ModifierInfo;
            UBitmapMaterial *Glow = CheckMaterial<UBitmapMaterial>(RI,
                LitSpecular->SelfIllumination, &GlowInfo, 0);
            if (Glow) {
                RI->CurrentState->NumPasses = 2;
                RI->CurrentState->Passes[1] = RI->MaterialStates.Get(&RI->DefaultMaterialState);
                RI->CurrentState->Passes[1]->ZWrite = 0;
                RI->SetStageTexture(Glow, &RI->CurrentState->Passes[1]->Stages[0]);
                RI->CurrentState->Passes[1]->Stages[0].AlphaArg1 = D3DTA_TEXTURE;
                RI->CurrentState->Passes[1]->Stages[0].AlphaOp = D3DTOP_SELECTARG1;
                RI->CurrentState->Passes[1]->Stages[0].ColorArg1 = D3DTA_TEXTURE;
                RI->CurrentState->Passes[1]->Stages[0].ColorOp = D3DTOP_SELECTARG1;
                RI->SetStageTransform(&RI->CurrentState->Passes[1]->Stages[0], &GlowInfo);
                RI->CurrentState->Passes[1]->TwoSided = RI->CurrentState->Passes[0]->TwoSided;
                RI->CurrentState->Passes[1]->SrcBlend = D3DBLEND_SRCALPHA;
                RI->CurrentState->Passes[1]->DestBlend = D3DBLEND_INVSRCALPHA;
                RI->CurrentState->Passes[1]->AlphaBlending = 1;
                RI->CurrentState->Passes[1]->StagesUsed = 1;
                if (LitSpecular->SelfIlluminationMask != LitSpecular->SelfIllumination) {
                    GlowInfo = ModifierInfo;
                    UBitmapMaterial *Mask = CheckMaterial<UBitmapMaterial>(RI,
                        LitSpecular->SelfIlluminationMask, &GlowInfo, 0);
                    if (Mask) {
                        FD3DStageState *Stage = &RI->CurrentState->Passes[1]->Stages[1];
                        RI->SetStageTexture(Mask, Stage);
                        Stage->AlphaArg2 = D3DTA_CURRENT;
                        Stage->ColorArg2 = D3DTA_CURRENT;
                        Stage->AlphaArg1 = D3DTA_TEXTURE;
                        Stage->AlphaOp = D3DTOP_SELECTARG1;
                        Stage->ColorOp = D3DTOP_SELECTARG2;
                        RI->SetStageTransform(&RI->CurrentState->Passes[1]->Stages[1], &GlowInfo);
                        RI->CurrentState->Passes[1]->StagesUsed = 2;
                    }
                }
            }
        }
    } else if ((Supported = CheckMaterial<UShader>(RI, Material, &ModifierInfo, 1)) != 0) {
        Success = RI->SetShaderMaterial((UShader *)Supported, ModifierInfo);
    } else if ((Supported = CheckMaterial<UCombiner>(RI, Material, &ModifierInfo, 1)) != 0) {
        Success = RI->SetBitmapMaterial(Supported, ModifierInfo);
    } else if ((Supported = CheckMaterial<UParticleMaterial>(RI, Material, &ModifierInfo,
        1)) != 0) {
        Success = RI->SetParticleMaterial((UParticleMaterial *)Supported, ModifierInfo);
    } else if ((Supported = CheckMaterial<UProjectorMaterial>(RI, Material, &ModifierInfo,
        1)) != 0) {
        Success = RI->SetProjectorMaterial((UProjectorMaterial *)Supported, ModifierInfo);
    } else if ((Supported = CheckMaterial<UConstantMaterial>(RI, Material, &ModifierInfo,
        1)) != 0) {
        Success = RI->SetBitmapMaterial(Supported, ModifierInfo);
    } else {
        Success = 1;
    }
    return Success;
}

// The material to draw in place of one that is missing or that the card cannot draw.
inline UMaterial *GetDefaultMaterial()
{
    return Cast<UMaterial>(UMaterial::StaticClass()->GetDefaultObject())->DefaultMaterial;
}

/*
================
FD3DLitSetup::SetMaterial

Fills the passes of the current state from the material under its modifiers. A material that the
card cannot draw is marked for its fallback, or gives way to the default material, and is tried
again.
================
*/
void FD3DLitSetup::SetMaterial(FD3DRenderInterface *RI, UMaterial *Material, INT *NumPasses)
{
    for (INT i = 0; i < RI->CurrentState->NumPasses; i++) {
        RI->CurrentState->Passes[i]->RefCount--;
        FD3DMaterialState *Pass = RI->CurrentState->Passes[i];
        if (!Pass->RefCount) {
            RI->MaterialStates.AddItem(Pass);
        }
        RI->CurrentState->Passes[i] = 0;
    }
    RI->CurrentState->NumPasses = 1;

    if (!Material || !RI->unk_2b354) {
        Material = GetDefaultMaterial();
    }

    RI->CurrentState->Passes[0] = GetPass(RI->MaterialStates, &RI->DefaultMaterialState);

    UBOOL Success = 0;
    if (RI->CurrentState->LightingOnly) {
        RI->SetLightingOnly();
        Success = 1;
    }

    while (!Success) {
        FModifierInfo ModifierInfo;
        UMaterial *Supported;

        Success = TryMaterial(RI, Material, ModifierInfo, Supported);
        if (!Success) {
            if (ModifierInfo.UsedModifier) {
                ModifierInfo.UsedModifier->UseFallback = 1;
            } else if (Supported->VirtualSlot34()) {
                Supported->UseFallback = 1;
            } else {
                Material = GetDefaultMaterial();
            }
            RestartPasses(RI);
        }
    }

    // FAKEMATCH: the original of this block is not known. The loop above ends only with success and
    // the compiler removes the block. Retail still shows that dead code of about this size stood
    // here: the code below is aligned like the head of a removed loop, and the operand order in
    // both loops over the passes is that of a longer function. A last try with the default material
    // reproduces all of it.
    if (!Success) {
        FModifierInfo ModifierInfo;
        UMaterial *Supported;

        Material = GetDefaultMaterial();
        RestartPasses(RI);
        TryMaterial(RI, Material, ModifierInfo, Supported);
    }

    if (NumPasses) {
        *NumPasses = RI->CurrentState->NumPasses;
    }
    RI->CurrentState->unk_558 = 0;
}

// Scaffolding for the link, not part of the unit.
void Escape(const void *Pointer);

void Driver_lit_set_material(FD3DLitSetup **Setups)
{
    Escape(&GMalloc);
    Setups[0] = new(L"D3DMaterialState") FD3DLitSetup;
}
