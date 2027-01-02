// d3d_water_material.cpp -- how the Direct3D interface draws open water
#include "../actor/ocean_water_info.h"
#include "../materials/color_conversion.h"
#include "../water/ocean_patches.h"
#include "d3d_basic_material.h"
#include "d3d_material_passes.h"
#include "shader_vectors.h"

extern "C" double __cdecl cos(double X);
extern "C" double __cdecl sin(double X);
#pragma intrinsic(cos, sin)

// FD3DRenderInterface::SetMaterial: draws open water with its material (slot 24 of the table
// 0x11110d98). The vertex shader gets four waves and the grid is drawn square by square.
void FD3DRenderInterface::SetMaterial(USCX_water_material *Material, FMaterialPass *Pass)
{
    TShaderConstants<0x14, 0x12> Constants;
    SetVector(Constants[0x14], 0.f, 0.f, 0.f, 0.f);
    SetVector(Constants[0x15], 0.f, 0.f, 0.f, 0.f);
    SetVector(Constants[0x17], Material->m_Min.X, Material->m_Min.Y, Material->m_Max.X,
              Material->m_Max.Y);
    SetVector(Constants[0x16], State.Transforms[0].M[3][0], State.Transforms[0].M[3][1], 0.f, 0.f);

    AEOceanWaterInfo *Info = Material->m_oceanwater_info;
    if (unk_484) {
        // The thermal view: only the depth counts.
        RenDev->SetVertexShader(92, Pass->Kind);
        RenDev->SetPlainPixelShader(66);
        RenDev->SetTexture(0, 0);
        FLOAT Scale = 1.f / Material->fThermalFar;
        Constants[0x21].x = Scale * State.Transforms[2].M[0][2];
        Constants[0x21].y = Scale * State.Transforms[2].M[1][2];
        Constants[0x21].z = Scale * State.Transforms[2].M[2][2];
        Constants[0x21].w = Scale * State.Transforms[2].M[3][2];
    } else {
        RenDev->SetVertexShader(91, Pass->Kind);
        if (UsesSecondTarget())
            RenDev->SetPixelShaderFamily(48);
        else
            RenDev->SetPlainPixelShader(68);
        IDirect3DBaseTexture9 *Refraction =
            GetTexture(Material->Refraction ? Material->Refraction : GetSharedTexture(1))->Texture;
        IDirect3DBaseTexture9 *Environment =
            GetTexture(Material->Environment ? Material->Environment : GetSharedTexture(1))
                ->CubeTexture;
        RenDev->SetTexture(0, Refraction);
        RenDev->SetTexture(3, Environment);

        FPlane Water =
            FGetHSV(Material->WaterHue, Material->WaterSaturation, Material->WaterBrightness);
        const FColor &Fog =
            Info->DistanceBlendingEnabled ? Info->DistanceBlendingColor : State.FogColor;
        if (Material->m_bWireFrame) {
            TShaderConstants<0, 2> Colors;
            SetVector(Colors[0], 1.f, 1.f, 1.f, 0.f);
            SetVector(Colors[1], Fog.R * (1.f / 255.f), Fog.G * (1.f / 255.f),
                      Fog.B * (1.f / 255.f), 0.f);
            RenDev->SetPixelShaderConstants(0, &Colors[0].x, Colors.GetCount());
        } else {
            TShaderConstants<0, 2> Colors;
            SetVector(Colors[0], Water.X, Water.Y, Water.Z, 0.f);
            SetVector(Colors[1], Fog.R * (1.f / 255.f), Fog.G * (1.f / 255.f),
                      Fog.B * (1.f / 255.f), 0.f);
            RenDev->SetPixelShaderConstants(0, &Colors[0].x, Colors.GetCount());
        }

        // How far a point is in the fog, by its depth in the view
        FLOAT FogAlpha = 1.f;
        if (Info->DistanceBlendingEnabled) {
            FLOAT Range = Info->DistanceBlendingEnd - Info->DistanceBlendingStart;
            FLOAT Scale = 0.f;
            FLOAT Offset = 1.f;
            if (Range > 0.f) {
                Scale = 1.f / Range;
                Offset = -(Scale * Info->DistanceBlendingStart);
            }
            Constants[0x25].x = Scale * State.Transforms[2].M[0][2];
            Constants[0x25].y = Scale * State.Transforms[2].M[1][2];
            Constants[0x25].z = Scale * State.Transforms[2].M[2][2];
            Constants[0x25].w = Scale * State.Transforms[2].M[3][2] + Offset;
        } else {
            FLOAT Scale = 0.f;
            FLOAT Offset = 1.f;
            if (State.FogEnd - State.FogStart > 0.f) {
                Scale = 1.f / (State.FogEnd - State.FogStart);
                Offset = -(Scale * State.FogStart);
            }
            Constants[0x25].x = Scale * State.Transforms[2].M[0][2];
            Constants[0x25].y = Scale * State.Transforms[2].M[1][2];
            Constants[0x25].z = Scale * State.Transforms[2].M[2][2];
            Constants[0x25].w = Scale * State.Transforms[2].M[3][2] + Offset;
            FogAlpha = State.FogEnabled ? State.unk_16c * (1.f / 255.f) : 0.f;
        }

        FPlane RefractionColor =
            FGetHSV(Material->RefrHue, Material->RefrSaturation, Material->RefrBrightness);
        RefractionColor.X += unk_180.X;
        RefractionColor.Y += unk_180.Y;
        RefractionColor.Z += unk_180.Z;
        (FPlane &)Constants[0x21] = RefractionColor;
        FPlane EnvironmentColor =
            FGetHSV(Material->EnvHue, Material->EnvSaturation, Material->EnvBrightness);
        (FPlane &)Constants[0x22] = EnvironmentColor;
        FLOAT Fresnel = Material->Fresnel * (1.f / 255.f);
        SetVector(Constants[0x23], 1.f - Fresnel, Fresnel, FogAlpha, 0.f);
        SetVector(Constants[0x24], -1.f / Material->RefrAttenuation, 1.f,
                  1.f / Material->RefrTexSize, Material->RefrDepth);
    }

    // The heights of the waves, scaled to the height that all of them may reach together
    FLOAT HeightSum = Info->WaveInfo[0].Height;
    HeightSum += Info->WaveInfo[1].Height;
    HeightSum += Info->WaveInfo[2].Height;
    HeightSum += Info->WaveInfo[3].Height;
    FLOAT HeightScale = HeightSum > 0.001f ? Info->WaveHeight / HeightSum : 0.f;
    FLOAT Angle[4], Frequency[4], Height[4];
    for (INT i = 0; i < 4; i++) {
        Angle[i] = (Info->WaveInfo[i].Angle + Info->WaveAngle) * ((FLOAT)PI / 180.f);
        Frequency[i] = Info->WaveInfo[i].Length != 0.f ? 1.f / Info->WaveInfo[i].Length : 0.f;
        Height[i] = HeightScale * Info->WaveInfo[i].Height;
    }

    FLOAT Time = Info->WaveSpeed * Viewport->LevelTime;
    SetVector(Constants[0x18], Time * Info->WaveInfo[0].Speed, Time * Info->WaveInfo[1].Speed,
              Time * Info->WaveInfo[2].Speed, Time * Info->WaveInfo[3].Speed);
    Constants[0x19].x = (FLOAT)cos(Angle[0]) * Frequency[0];
    Constants[0x19].y = (FLOAT)cos(Angle[1]) * Frequency[1];
    Constants[0x19].z = (FLOAT)cos(Angle[2]) * Frequency[2];
    Constants[0x19].w = (FLOAT)cos(Angle[3]) * Frequency[3];
    Constants[0x1a].x = (FLOAT)sin(Angle[0]) * Frequency[0];
    Constants[0x1a].y = (FLOAT)sin(Angle[1]) * Frequency[1];
    Constants[0x1a].z = (FLOAT)sin(Angle[2]) * Frequency[2];
    Constants[0x1a].w = (FLOAT)sin(Angle[3]) * Frequency[3];

    // A wave is t * (1 - t) * (1 - 2 * t) for t from 0 to 1, scaled to the height 1. Its slope is
    // 1 - 6 * t + 6 * t * t, scaled to 4. These are the factors of the powers of t.
    const FLOAT RootOfThree = 1.7320508f;
    static FLOAT WaveLinear = 6.f * RootOfThree;
    static FLOAT WaveSquare = -18.f * RootOfThree;
    static FLOAT WaveCube = 12.f * RootOfThree;
    Constants[0x1b].x = Height[0] * WaveLinear;
    Constants[0x1b].y = Height[1] * WaveLinear;
    Constants[0x1b].z = Height[2] * WaveLinear;
    Constants[0x1b].w = Height[3] * WaveLinear;
    Constants[0x1c].x = Height[0] * WaveSquare;
    Constants[0x1c].y = Height[1] * WaveSquare;
    Constants[0x1c].z = Height[2] * WaveSquare;
    Constants[0x1c].w = Height[3] * WaveSquare;
    Constants[0x1d].x = Height[0] * WaveCube;
    Constants[0x1d].y = Height[1] * WaveCube;
    Constants[0x1d].z = Height[2] * WaveCube;
    Constants[0x1d].w = Height[3] * WaveCube;
    Constants[0x1e].x = Height[0] * 4.f;
    Constants[0x1e].y = Height[1] * 4.f;
    Constants[0x1e].z = Height[2] * 4.f;
    Constants[0x1e].w = Height[3] * 4.f;
    Constants[0x1f].x = Height[0] * -24.f;
    Constants[0x1f].y = Height[1] * -24.f;
    Constants[0x1f].z = Height[2] * -24.f;
    Constants[0x1f].w = Height[3] * -24.f;
    Constants[0x20].x = Height[0] * 24.f;
    Constants[0x20].y = Height[1] * 24.f;
    Constants[0x20].z = Height[2] * 24.f;
    Constants[0x20].w = Height[3] * 24.f;
    RenDev->SetVertexShaderConstants(0x14, &Constants[0x14].x, Constants.GetCount());

    if (VirtualSlot100()) {
        if (Info->DistanceBlendingEnabled) {
            if (UsesSecondTarget()) {
                RenDev->SetRenderState(D3DSI_SeparateAlphaBlendEnable, 1);
                RenDev->SetRenderState(D3DSI_SrcBlendAlpha, D3DBLEND_ZERO);
                RenDev->SetRenderState(D3DSI_DestBlendAlpha, D3DBLEND_ONE);
            } else {
                RenDev->SetRenderState(D3DSI_ColorWriteEnable, 7);
            }
        } else {
            RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 1);
            RenDev->SetRenderState(D3DSI_SrcBlend, D3DBLEND_ONE);
            RenDev->SetRenderState(D3DSI_DestBlend, D3DBLEND_ZERO);
            RenDev->SetRenderState(D3DSI_SeparateAlphaBlendEnable, 1);
            RenDev->SetRenderState(D3DSI_SrcBlendAlpha, D3DBLEND_ZERO);
            RenDev->SetRenderState(D3DSI_DestBlendAlpha, D3DBLEND_ZERO);
        }
    }
    if (Material->m_bWireFrame)
        RenDev->SetRenderState(D3DSI_FillMode, D3DFILL_WIREFRAME);
    RenDev->SetRenderState(D3DSI_CullMode, D3DCULL_CW);
    if (Info->DistanceBlendingEnabled) {
        RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 1);
        RenDev->SetRenderState(D3DSI_SrcBlend, D3DBLEND_INVSRCALPHA);
        RenDev->SetRenderState(D3DSI_DestBlend, D3DBLEND_SRCALPHA);
    }

    UOceanPatchSet *Grid = (UOceanPatchSet *)Material->m_patchSet;
    for (DWORD Y = 0; Y < Grid->Height; Y++) {
        for (DWORD X = 0; X < Grid->Width; X++) {
            FOceanPatchCell &Cell = Grid->Cells[Y * Grid->Width + X];
            if (!Cell.Patch)
                continue;
            FVertexStream *Stream = &Grid->Shapes->Streams[Cell.Patch->Level];
            SetVertexStreams(&Stream, 1, &Cell.Patch->IndexBuffer, 0);

            // Turns the square, scales it and moves it to its place around the middle of the grid.
            FLOAT Sines[4] = { 0.f, 1.f, 0.f, -1.f };
            FLOAT Cosines[4] = { 1.f, 0.f, -1.f, 0.f };
            FLOAT Sine = Sines[Cell.Turns];
            FLOAT Cosine = Cosines[Cell.Turns];
            FLOAT Scale = (60 << Cell.Patch->Level) / 2;
            TShaderConstants<0x14, 2> Place;
            SetVector(Place[0x14], Cosine * Scale, -(Sine * Scale),
                      ((FLOAT)X - (FLOAT)(Grid->Width / 2) + 0.5f) * 2880.f, 0.f);
            SetVector(Place[0x15], Sine * Scale, Cosine * Scale,
                      ((FLOAT)Y - (FLOAT)(Grid->Height / 2) + 0.5f) * 2880.f, 0.f);
            RenDev->SetVertexShaderConstants(0x14, &Place[0x14].x, Place.GetCount());
            Pass->VirtualSlot1(Cell.Patch->TriangleCount,
                               Grid->Shapes->Streams[Cell.Patch->Level].GetVertexCount());
            Pass->Draw(this);
        }
    }

    if (Info->DistanceBlendingEnabled)
        RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 0);
    if (Material->m_bWireFrame)
        RenDev->SetRenderState(D3DSI_FillMode, D3DFILL_SOLID);
    if (VirtualSlot100()) {
        if (Info->DistanceBlendingEnabled) {
            // Retail sets 1 here again, where the other materials set 0.
            if (UsesSecondTarget())
                RenDev->SetRenderState(D3DSI_SeparateAlphaBlendEnable, 1);
            else
                RenDev->SetRenderState(D3DSI_ColorWriteEnable, 0xf);
        } else {
            RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 0);
            RenDev->SetRenderState(D3DSI_SeparateAlphaBlendEnable, 0);
        }
    }
}
