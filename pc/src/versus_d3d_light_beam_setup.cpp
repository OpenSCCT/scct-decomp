// versus_d3d_light_beam_setup.cpp -- the setup that draws the beam of a spotlight
//
// Class and member names are invented unless a comment says otherwise.

#include "versus_d3d_light_beam_setup.h"

// guess: what the bits of the source mean. The names are invented.
#define SUF_Parallel 4
#define SUF_ShapeMask 0xc
#define SUF_ShadowMap 0x10

// What the vertex shader of a beam has to compute.
#define LBF_Lighting 1
#define LBF_Effect 2
#define LBF_Shadow 4
#define LBF_Parallel 8
#define LBF_ShadowDepth 0x10

// Gives up the passes of the current state. A state that nobody holds is free for reuse.
__forceinline void ReleasePasses(FD3DRenderInterface *RI)
{
    for (INT i = 0; i < RI->CurrentState->NumPasses; i++) {
        FRenderState *State = RI->CurrentState;
        State->Passes[i]->RefCount--;
        FD3DMaterialState *Pass = RI->CurrentState->Passes[i];
        if (!Pass->RefCount) {
            RI->MaterialStates.AddItem(Pass);
        }
        RI->CurrentState->Passes[i] = 0;
    }
}

// Takes a free state, or makes one, and copies the template to it.
// FAKEMATCH: the original is FD3DMaterialStateArray::Get, 0x68e50. The retail link expands it in the
// setups and calls it from the render interface; this twin stands for the expanded use.
__forceinline FD3DMaterialState *GetPass(FD3DMaterialStateArray &States,
    FD3DMaterialState *Template)
{
    FD3DMaterialState *State;
    if (States.ArrayNum) {
        INT Index = States.ArrayNum - 1;
        State = ((FD3DMaterialState **)States.Data)[Index];
        States.Remove(Index, 1, sizeof(FD3DMaterialState *));
    } else {
        State = new(D3DMaterialStateTag) FD3DMaterialState;
    }
    if (Template) {
        appMemcpy(State, Template, sizeof(FD3DMaterialState));
    }
    State->RefCount = 1;
    return State;
}

// guess: the four textures at 0x30e30 are shadow maps, and each light says which one it uses.
inline void *GetShadowMap(UD3DRenderDevice *RenDev, INT Index)
{
    void *Texture = 0;
    if (Index != -2 && Index != -1) {
        Texture = RenDev->unk_30e30[Index];
    }
    return Texture;
}

/*
================
FD3DLightBeamSetup::SetMaterial

One pass that blends the beam into the picture: the shadow map, the two textures that the light
projects, and in game mode 0x15 a second look at the depth. The material does not matter.
================
*/
void FD3DLightBeamSetup::SetMaterial(FD3DRenderInterface *RI, UMaterial *Material, INT *NumPasses)
{
    // The beam takes no light itself.
    FSphere NoSphere(GMath_Zero, 0);
    RI->Setup->EnableLighting(RI, 0, 0, 0, 0, NoSphere);
    ReleasePasses(RI);
    RI->CurrentState->NumPasses = 1;
    RI->CurrentState->Passes[0] = GetPass(RI->MaterialStates, &RI->DefaultMaterialState);

    AEffectSource *Source = RI->unk_18;
    AActor *Light = Source->Light;
    FD3DMaterialState *Pass = RI->CurrentState->Passes[0];
    UEchelonLightingMaterial *LightMaterial = Light->EchelonLightMaterial;
    Pass->AlphaBlending = 1;
    Pass->SrcBlend = D3DBLEND_ONE;
    Pass->DestBlend = D3DBLEND_INVSRCCOLOR;
    Pass->ZWrite = 0;
    Pass->ZTest = 1;
    Pass->TwoSided = 1;
    Pass->AlphaTest = 1;
    Pass->AlphaRef = 0;
    Pass->PixelShader = 0;

    INT StageIndex = 0;
    DWORD Flags = 0;
    Flags |= LightMaterial && LightMaterial->ProjectedLightingTexture ? LBF_Lighting : 0;
    Flags |= LightMaterial && LightMaterial->ProjectedEffectTexture ? LBF_Effect : 0;
    Flags |= Source->unk_34 & SUF_ShadowMap ? LBF_Shadow : 0;

    // Stage 0: the shadow map.
    if (Flags & LBF_Shadow) {
        FMatrix Matrix = Source->unk_220;
        D3DXMatrixMultiply(&Pass->Stages[0].Matrix, &RI->CurrentState->LocalToWorld, &Matrix);
        Pass->Stages[0].UseMatrix = 1;
        RI->RenDev->SetBorderColor(0, 0);
        Pass->Stages[0].AddressU = D3DTADDRESS_BORDER;
        Pass->Stages[0].AddressV = D3DTADDRESS_BORDER;
        Pass->Stages[0].TextureTransformFlags = D3DTTFF_PROJECTED;
        Pass->Stages[0].ColorArg1 = D3DTA_TEXTURE;
        Pass->Stages[0].ColorArg2 = D3DTA_CURRENT;
        Pass->Stages[0].ColorOp =
            Flags & (LBF_Lighting | LBF_Effect) ? D3DTOP_MODULATE : D3DTOP_MODULATE2X;
        Pass->Stages[0].AlphaArg1 = D3DTA_TEXTURE;
        Pass->Stages[0].AlphaArg2 = D3DTA_CURRENT;
        Pass->Stages[0].AlphaOp = D3DTOP_MODULATE;
        RI->RenDev->DeferredState.SetTexture(0, GetShadowMap(RI->RenDev, Source->unk_40));
        Pass->Stages[0].Texture = 0;
        StageIndex++;
    }
    // The next stages: the two textures that the light projects.
    if (Flags & LBF_Lighting) {
        FD3DStageState *Stage = &Pass->Stages[StageIndex];
        UBitmapMaterial *Texture = LightMaterial->ProjectedLightingTexture;
        Stage->Texture = RI->CacheTexture(Texture->Get(RI->LockedViewport->CurrentTime,
            RI->LockedViewport)->GetRenderInterface());
        Stage->AddressU = D3DTADDRESS_CLAMP;
        Stage->AddressV = D3DTADDRESS_CLAMP;
        Stage->AddressW = RI->RenDev->DefaultTexAddress;
        Stage->TextureTransformFlags = D3DTTFF_PROJECTED;
        Stage->ColorArg1 = D3DTA_TEXTURE;
        Stage->ColorArg2 = D3DTA_CURRENT;
        Stage->ColorOp = D3DTOP_MODULATE2X;
        Stage->AlphaArg1 = D3DTA_TEXTURE;
        Stage->AlphaArg2 = D3DTA_CURRENT;
        Stage->AlphaOp = D3DTOP_MODULATE;
        StageIndex++;
    }
    if (Flags & LBF_Effect) {
        Flags |= LBF_Effect;
        FD3DStageState *Stage = &Pass->Stages[StageIndex];
        UBitmapMaterial *Texture = LightMaterial->ProjectedEffectTexture;
        Stage->Texture = RI->CacheTexture(Texture->Get(RI->LockedViewport->CurrentTime,
            RI->LockedViewport)->GetRenderInterface());
        Stage->AddressU = D3DTADDRESS_CLAMP;
        Stage->AddressV = D3DTADDRESS_CLAMP;
        Stage->AddressW = RI->RenDev->DefaultTexAddress;
        Stage->TextureTransformFlags = D3DTTFF_PROJECTED;
        Stage->ColorArg1 = D3DTA_TEXTURE;
        Stage->ColorArg2 = D3DTA_CURRENT;
        Stage->ColorOp = Flags & LBF_Lighting ? D3DTOP_MODULATE : D3DTOP_MODULATE2X;
        Stage->AlphaArg1 = D3DTA_TEXTURE;
        Stage->AlphaArg2 = D3DTA_CURRENT;
        Stage->AlphaOp = D3DTOP_MODULATE;
        StageIndex++;
    }
    // Stage 3: a texture of the device, looked up with the depth in the shadow map. The pixel
    // shader reads all four stages. A white dot stands for a missing texture.
    if (Flags & LBF_Shadow && GShadowMapFormat == 0x15) {
        if (!(Source->unk_34 & SUF_ShapeMask)) {
            Pass->PixelShader = RI->RenDev->unk_30e54;
        } else {
            Pass->PixelShader = RI->RenDev->unk_30e58;
        }
        RI->RenDev->DeferredState.SetTexture(3, RI->RenDev->unk_30e40);
        Pass->Stages[3].Texture = 0;
        Pass->Stages[3].TexCoordIndex = D3DTSS_TCI_CAMERASPACEPOSITION;
        Pass->Stages[3].TextureTransformFlags = D3DTTFF_PROJECTED;
        Pass->Stages[3].ColorOp = D3DTOP_SELECTARG1;
        Pass->Stages[3].ColorArg1 = D3DTA_TEXTURE;
        Pass->Stages[3].AlphaOp = D3DTOP_SELECTARG2;
        Pass->Stages[3].AlphaArg2 = D3DTA_CURRENT;
        Pass->Stages[3].AddressU = D3DTADDRESS_CLAMP;
        Pass->Stages[3].AddressV = D3DTADDRESS_CLAMP;
        Pass->Stages[3].UseMatrix = 1;
        FMatrix *Depth = &Pass->Stages[3].Matrix;
        FMatrix *Shadow = &Pass->Stages[0].Matrix;
        Depth->M[0][0] = Shadow->M[0][2];
        Depth->M[1][0] = Shadow->M[1][2];
        Depth->M[2][0] = Shadow->M[2][2];
        Depth->M[3][0] = Shadow->M[3][2];
        Depth->M[0][1] = Shadow->M[0][2];
        Depth->M[1][1] = Shadow->M[1][2];
        Depth->M[2][1] = Shadow->M[2][2];
        Depth->M[3][1] = Shadow->M[3][2];
        Depth->M[0][2] = 0.f;
        Depth->M[1][2] = 0.f;
        Depth->M[2][2] = 1.f;
        Depth->M[3][2] = 0.f;
        Depth->M[0][3] = Shadow->M[0][3];
        Depth->M[1][3] = Shadow->M[1][3];
        Depth->M[2][3] = Shadow->M[2][3];
        Depth->M[3][3] = Shadow->M[3][3];
        RI->RenDev->Direct3DDevice8->SetTextureStageState(3, D3DTSS_MINFILTER, 1);
        RI->RenDev->Direct3DDevice8->SetTextureStageState(3, D3DTSS_MAGFILTER, 1);
        Flags |= LBF_ShadowDepth;
        if (!(Flags & LBF_Lighting)) {
            Pass->Stages[1].Texture = RI->CacheTexture(
                RI->LockedViewport->Actor->Level->pWhiteDotTexture->Get(
                    RI->LockedViewport->CurrentTime, RI->LockedViewport)->GetRenderInterface());
            Pass->Stages[1].ColorOp = D3DTOP_SELECTARG1;
            Pass->Stages[1].ColorArg1 = D3DTA_TEXTURE;
            Pass->Stages[1].AlphaOp = D3DTOP_SELECTARG1;
            Pass->Stages[1].AlphaArg1 = D3DTA_TEXTURE;
            Flags |= LBF_Lighting;
        }
        if (!(Flags & LBF_Effect)) {
            Pass->Stages[2].Texture = RI->CacheTexture(
                RI->LockedViewport->Actor->Level->pWhiteDotTexture->Get(
                    RI->LockedViewport->CurrentTime, RI->LockedViewport)->GetRenderInterface());
            Pass->Stages[2].ColorOp = D3DTOP_SELECTARG1;
            Pass->Stages[2].ColorArg1 = D3DTA_TEXTURE;
            Pass->Stages[2].AlphaOp = D3DTOP_SELECTARG1;
            Pass->Stages[2].AlphaArg1 = D3DTA_TEXTURE;
            Flags |= LBF_Effect;
        }
        StageIndex = 4;
    }
    Pass->StagesUsed = StageIndex;
    RI->CurrentState->NumPasses = 1;

    // The size of the beam at its end, and at the near plane unless the light is parallel.
    FLOAT Width = Light->SpotWidth;
    FLOAT Height = Light->SpotHeight;
    FLOAT Range = Light->EchelonRange * Light->LightBeamFalloffScale;
    if ((Source->unk_34 & SUF_ShapeMask) == SUF_Parallel) {
        FPlane Constant;
        Constant.X = Range;
        Constant.Y = Width;
        Constant.Z = Height;
        RI->RenDev->Direct3DDevice8->SetVertexShaderConstant(0x1c, &Constant, 1);
    } else {
        FLOAT NearRatio = Light->NearPlaneRatio;
        FLOAT Falloff = (1.f - NearRatio) * Light->LightBeamFalloffScale;
        FPlane Constants[2];
        Constants[0].X = Range;
        Constants[0].Y = Falloff * Width;
        Constants[0].Z = Falloff * Height;
        Constants[1].Y = NearRatio * Width;
        Constants[1].Z = NearRatio * Height;
        RI->RenDev->Direct3DDevice8->SetVertexShaderConstant(0x1c, Constants, 2);
    }

    FPlane Color = FGetHSV(Light->LightHue, Light->LightSaturation, Light->LightBeamInitialAlpha);
    Color *= Source->unk_14;
    RI->RenDev->Direct3DDevice8->SetVertexShaderConstant(0x1e, &Color, 1);

    if (Flags & (LBF_Lighting | LBF_Effect)) {
        FMatrix Matrix = Source->unk_1a0;
        D3DXMatrixMultiply(&Matrix, &RI->CurrentState->LocalToWorld, &Matrix);
        D3DXMatrixTranspose(&Matrix, &Matrix);
        RI->RenDev->Direct3DDevice8->SetVertexShaderConstant(8, &Matrix, 4);
    }
    if ((Source->unk_34 & SUF_ShapeMask) == SUF_Parallel) {
        Flags |= LBF_Parallel;
    }
    RI->RenDev->DeferredState.VertexShader = GetVertexShader(RI, Flags)->Handle;
    if (NumPasses) {
        *NumPasses = RI->CurrentState->NumPasses;
    }
    RI->CurrentState->unk_558 = 0;
}

// Scaffolding for the link, not part of the unit.
void Escape(const void *Pointer);

void Driver_light_beam(FD3DMaterialSetup **Setups)
{
    Escape(&GMalloc);
    Escape(&GShadowMapFormat);
    Escape(&FMatrix::Identity);
    Setups[0] = new(D3DMaterialStateTag) FD3DLightBeamSetup;
}
