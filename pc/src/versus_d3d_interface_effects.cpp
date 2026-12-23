// versus_d3d_interface_effects.cpp -- the functions of the Direct3D render interface that start and
// end the simple screen effects
#include "versus_build.h"
#include "versus_d3d_interface.h"
#include "versus_d3d_shadow_globals.h"

extern INT dat_10c78ba8;
extern INT dat_10c78bc0;

// Draws to the texture of the effect source's channel from now on, and clears it.
void FD3DRenderInterface::Slot70()
{
    IDirect3DSurface8 *Surface = 0;
    INT Channel = EffectSource->Channel;
    if (Channel == -1 || Channel == -2) {
        Channel = 0;
    }
    if (RenDev->unk_30e30[Channel]) {
        RenDev->unk_30e30[Channel]->GetSurfaceLevel(0, &Surface);
    }
    if (GShadowMapFormat == 21) {
        RenDev->Direct3DDevice8->SetRenderTarget(Surface, RenDev->unk_30e2c);
    } else {
        RenDev->Direct3DDevice8->SetRenderTarget(RenDev->unk_30e2c, Surface);
    }
    Surface->Release();
    if (unk_24) {
        RenDev->Direct3DDevice8->Clear(0, 0, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER, 0xff000000, 0.0f,
            0);
    } else {
        RenDev->Direct3DDevice8->Clear(0, 0, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER, 0xff000000, 1.0f,
            0);
    }
}

// Draws to the shared effect texture from now on, and clears it when that was asked for.
void FD3DRenderInterface::Slot74()
{
    IDirect3DSurface8 *Surface;
    RenDev->unk_30e5c->GetSurfaceLevel(0, &Surface);
    RenDev->Direct3DDevice8->SetRenderTarget(Surface, RenDev->unk_30e60);
    Surface->Release();
    if (unk_1c) {
        RenDev->Direct3DDevice8->Clear(0, 0, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER, 0x8000, 1.0f, 0);
        unk_1c = 0;
    }
}

// Lets the current setup turn the lights on or off.
__declspec(noinline) void FD3DRenderInterface::EnableLighting(UBOOL UseDynamic,
    UBOOL UseStatic, UBOOL Modulate2X, FBaseTexture *Lightmap, UBOOL LightingOnly,
    FPlane LitSphere)
{
    Setup->EnableLighting(this, UseDynamic, UseStatic, Lightmap, LightingOnly, LitSphere);
}

// Blurs the screen's texture.
void FD3DRenderInterface::Slot80(INT SizeX, INT SizeY)
{
    PushState();
    ReleasePasses();
    CurrentState->Passes[0] = MaterialStates.Get(&DefaultMaterialState);
    CurrentState->NumPasses = 1;
    CurrentState->Passes[0]->TwoSided = 1;
    SetMaterialState(CurrentState->Passes[0], CurrentState->CullMode);
    Blur(RenDev->GlowTextures[1], RenDev->unk_30e24, RenDev->unk_30e64, 0,
        &FScreenRect(0, 0, dat_10c78bc0, dat_10c78ba8), 0);
    UpdateEffects();
    PopState();
    RenDev->EffectActive = Fading;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
inline void *operator new(unsigned int, void *Place) { return Place; }
void Driver_62720(FD3DRenderInterface *RI, void *Memory, FBaseTexture *Lightmap,
    const FPlane &Sphere)
{
    Escape(new(Memory) FD3DRenderInterface);
    RI->EnableLighting(0, 1, 0, Lightmap, 0, Sphere);
    RI->EnableLighting(1, 0, 1, Lightmap, 1, Sphere);
}
