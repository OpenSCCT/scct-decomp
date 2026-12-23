// interface_blurred_screen.cpp -- the function of the Direct3D render interface that draws
// the blurred picture over the screen
#include "../build.h"
#include "interface.h"
#include "../core/array_free.h"

// A vertex in screen coordinates with one colour and one set of texture coordinates.
struct FScreenColorVertex {
    FLOAT X, Y, Z, RHW;
    DWORD Color;
    FLOAT U, V;
};

// FD3DRenderInterface::Slot84
// Draws the blurred texture over the screen.
void FD3DRenderInterface::Slot84(INT SizeX, INT SizeY, FLOAT Amount)
{
    PushState();
    SizeX = (INT)(SizeX * Viewport->ScaleX);
    SizeY = (INT)(SizeY * Viewport->ScaleY);
    ReleasePasses();
    CurrentState->Passes[0] = MaterialStates.Get(&DefaultMaterialState);
    CurrentState->Passes[0]->TwoSided = 1;
    CurrentState->Passes[0]->AlphaBlending = 1;
    CurrentState->Passes[0]->SrcBlend = D3DBLEND_SRCALPHA;
    CurrentState->Passes[0]->DestBlend = D3DBLEND_INVSRCALPHA;
    CurrentState->Passes[0]->ZTest = 0;
    CurrentState->Passes[0]->ZWrite = 0;
    CurrentState->Passes[0]->StagesUsed = 1;
    CurrentState->Passes[0]->Stages[0].ColorOp = D3DTOP_SELECTARG1;
    CurrentState->Passes[0]->Stages[0].ColorArg1 = D3DTA_TEXTURE;
    CurrentState->Passes[0]->Stages[0].ColorArg2 = D3DTA_DIFFUSE;
    CurrentState->Passes[0]->Stages[0].TexCoordIndex = 0;
    CurrentState->Passes[0]->Stages[0].AlphaOp = D3DTOP_SELECTARG2;
    CurrentState->Passes[0]->Stages[0].AlphaArg1 = D3DTA_TEXTURE;
    CurrentState->Passes[0]->Stages[0].AlphaArg2 = D3DTA_DIFFUSE;
    CurrentState->Passes[0]->Stages[0].Texture = 0;
    SetMaterialState(CurrentState->Passes[0], CurrentState->CullMode);
    CurrentState->NumPasses = 1;

    RenDev->DeferredState.Textures[0] = RenDev->unk_30e64;
    if (RenDev->EffectActive) {
        RenDev->DeferredState.PixelShader = RenDev->unk_30fa0;
    } else {
        RenDev->DeferredState.PixelShader = RenDev->unk_30f9c;
    }
    RenDev->DeferredState.SetStream(0, 0, 0);
    RenDev->DeferredState.VertexShader = D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1;
    RenDev->DeferredState.Commit();

    FScreenColorVertex Verts[4];
    Verts[0].Z = Verts[1].Z = Verts[2].Z = Verts[3].Z = 0.0f;
    Verts[0].RHW = Verts[1].RHW = Verts[2].RHW = Verts[3].RHW = 0.9f;
    Verts[0].X = Verts[2].X = -0.5f;
    Verts[1].X = Verts[3].X = (FLOAT)SizeX - 0.5f;
    Verts[0].Y = Verts[1].Y = -0.5f;
    Verts[2].Y = Verts[3].Y = (FLOAT)SizeY - 0.5f;
    Verts[0].Color = Verts[1].Color = Verts[2].Color = Verts[3].Color = (INT)(Amount * 255.0f) << 24;
    Verts[0].U = Verts[2].U = 0.0f;
    Verts[1].U = Verts[3].U = 1.0f;
    Verts[0].V = Verts[1].V = 0.0f;
    Verts[2].V = Verts[3].V = 1.0f;
    RenDev->Direct3DDevice8->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, Verts,
        sizeof(FScreenColorVertex));
    PopState();
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
inline void *operator new(unsigned int, void *Place) { return Place; }
void Driver_62a70(void *Memory)
{
    Escape(new(Memory) FD3DRenderInterface);
}
