// basic_material_values.cpp -- collects what the Direct3D interface needs to draw a basic material
#include "d3d_basic_material.h"
#include "glass_shader_views.h"

// VIEW: part of FD3DBasicMaterial, to be joined with d3d/d3d_basic_material.h
// How far the rain has come: members 0x40 to 0x48 of the material. The bytes need the first store to
// go through an address of its own, which a structure with a method gives. The names are invented.
struct FD3DRainValues {
    FLOAT Fade;                             // 0x0
    FLOAT Fade2;                            // 0x4
    bool IsRaining;                         // 0x8

    // Takes the values from the render interface.
    __forceinline void Read(FD3DRenderInterface *RI)
    {
        Fade = RI->GetRainFade();
        Fade2 = RI->GetRainFade2();
        IsRaining = !IsNotNegative(Fade2);
    }
};

// ReadBasicMaterial: collects what a draw call needs of a basic material: its textures, its state
// between dry and wet, and what the pass says about the reflection. The name is invented.
void ReadBasicMaterial(FD3DBasicMaterial &Out, USCX_basic_material *Material,
                       FD3DRenderInterface *RI, FMaterialPass *Pass)
{
    ((FD3DRainValues &)Out.RainFade).Read(RI);
    const FSurfaceConstants *Constants = (const FSurfaceConstants *)Pass->Constants;
    Out.Base = Material->Base ? Material->Base : RI->GetSharedTexture(1);
    Out.Normal = Material->Normal ? Material->Normal : RI->GetSharedTexture(4);
    Out.RainNormal = Material->RainNormal && !Out.IsRaining ? Material->RainNormal
                                                            : RI->GetSharedTexture(4);
    Out.SpecularMask = Material->SpecularMask;
    UBitmapMaterial *Environment = Constants->Environment;
    Out.Environment = Material->Environment && Environment ? Environment : Material->Environment;
    Out.HeightMap = Material->HeightMap;
    Out.HDRMask = Material->HDRMask;
    Out.SpecularSource = Material->SpecularSource;
    Out.RainScale = Material->RainScale;
    Out.HeightScale = Material->HeightScale;
    Out.HDRMaskMapFactor = Material->HDRMaskMapFactor;
    Out.HDRMaskLevel = Material->HDRMaskLevel;
    Out.HDRScale = Constants->HDRScale;
    Out.unk_3c = Material->Normal && Constants->unk_38;
    Out.WrapBrightness = Material->WrapBrightness;
    Out.WrapHue = Material->WrapHue;
    Out.WrapSaturation = Material->WrapSaturation;
    Out.WrapLevel = Material->WrapLevel;

    INT First = RI->unk_160.First;
    INT Second = RI->unk_160.Second;
    FLOAT Alpha = RI->unk_160.Alpha;
    FSCX_basic_material_state Dry;
    const FSCX_basic_material_state *States[3] = {
        &Dry, &Material->StateWet, &Material->StateRain
    };
    if (First != Second && Alpha != 0.f) {
        if (First == 0 || Second == 0)
            ReadState(Dry, Material);
        BlendStates(Out.State, States[First], States[Second], Alpha);
    } else if (First == 0) {
        ReadState(Out.State, Material);
    } else {
        ReadState(Out.State, States[First]);
    }

    BYTE &Brightness = Out.State.EnvironmentBrightness;
    Brightness = (BYTE)(Brightness * Constants->EnvironmentScale);
    Brightness = (BYTE)((1.f - (1.f - Constants->EnvironmentKeep) * Constants->EnvironmentFade)
                        * Brightness);
    if (Out.State.LightingTranslucency) {
        Out.BackLight = Out.State.LightingTranslucency * (-1.f / 255.f);
        Out.BackLightScale = -1.f / (Out.BackLight * Out.BackLight);
    } else {
        Out.BackLight = Out.BackLightScale = 0.f;
    }
}
