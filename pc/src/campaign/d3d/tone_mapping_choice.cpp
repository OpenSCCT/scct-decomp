// tone_mapping_choice.cpp -- the choice of the tone mapping and the start of the luminance
#include "../actor/controllers.h"
#include "d3d_globals.h"
#include "tone_mapping.h"

// FD3DToneMapper::FillTarget: fills a target with one color. The second render target gets a
// quarter of it. The name is invented.
void FD3DToneMapper::FillTarget(IDirect3DSurface9 *Target, const D3DXVECTOR4 &Color)
{
    RenDev->SetQuadStreams();
    RenDev->SetRenderState(D3DSI_CullMode, D3DCULL_NONE);
    SetTargets(Target, 0);
    if (RenDev->ShaderLevel >= 2 && RenDev->ShaderLevel < 4 && unk_4b0) {
        D3DXVECTOR4 Quarter = GetScaled(Color, 0.25f);
        RenDev->SetVertexShader(47, 5);
        RenDev->SetPixelShaderFamily(36);
        SetPixelVector(RenDev, 1, Quarter);
    } else {
        RenDev->SetVertexShader3(11, 5);
        RenDev->SetPlainPixelShader3(19);
    }
    SetPixelVector(RenDev, 0, Color);
    RenDev->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, 0, 4, 0, 2);
    VirtualSlot79(Viewport->SizeX, Viewport->SizeY);
}

// FD3DToneMapper::ToneMap: copies the frame to the screen with the shaders that the device has. At
// first and after a change of the night vision each set of targets gets the luminance that the
// level starts with. This is slot 81 of FD3DRenderInterface. The name is invented.
void FD3DToneMapper::ToneMap(bool Blend, bool NightVision)
{
    static INT PassesLeft = 0;                          // 0x11230420
    static bool LastNightVision = NightVision;          // 0x11230424
    if (LastNightVision != NightVision && RenDev->unk_4d4d) {
        ALevelInfo *Level = Viewport->Actor->Level;
        FLOAT Scale = !NightVision ? Level->TM_C_InitialScale : Level->TM_NV_C_InitialScale;
        FillTarget(RenDev->LuminanceSurfaces[3], D3DXVECTOR4(Scale, Scale, Scale, Scale));
        PassesLeft = RenDev->NumTargetSets - 1;
    } else if (PassesLeft && RenDev->unk_4d4d) {
        ALevelInfo *Level = Viewport->Actor->Level;
        FLOAT Scale = !NightVision ? Level->TM_C_InitialScale : Level->TM_NV_C_InitialScale;
        FillTarget(RenDev->LuminanceSurfaces[3], D3DXVECTOR4(Scale, Scale, Scale, Scale));
        PassesLeft--;
    }

    if (RenDev->ShaderLevel >= 2 && RenDev->ShaderLevel < 4)
        ToneMap2(Blend, NightVision, LastNightVision != NightVision);
    else if (RenDev->unk_4d4e)
        ToneMap3(Blend, NightVision, LastNightVision != NightVision);
    else
        ToneMap4(Blend, NightVision);
    LastNightVision = NightVision;
}
