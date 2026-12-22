#ifndef VERSUS_D3D_SETUP_CLASSES_H
#define VERSUS_D3D_SETUP_CLASSES_H

// versus_d3d_setup_classes.h -- the material setups of the Direct3D render interface
//
// The interface keeps one object of each class from offset 0x28 on. The class names are invented: a
// number is the offset of the object in the interface. The order of the virtual functions is that of
// the retail vtables (0x30be78 to 0x30c1c0).

#include "versus_d3d_setups.h"

extern INT GVersusGameMode;
extern INT GShadowDetail;
extern const FVector *GMath_Zero;
extern const TCHAR D3DMaterialStateTag[];       // L"D3DMaterialState"
extern const TCHAR FD3DVertexStreamTag[];       // L"FD3DVertexStream"

// FAKEMATCH: the original has one constructor of FModifierInfo. The retail link expands the first use
// in a function and calls the out-of-line copy from later ones; this twin stands for the called uses.
struct FModifierInfoCalled : public FModifierInfo {
    FModifierInfoCalled();
};

// Takes a free state, or makes one, and copies the template to it.
// FAKEMATCH: the original is FD3DMaterialStateArray::Get, 0x68e50. The retail link expands it in the
// setups and calls it from the render interface; this twin stands for the expanded uses.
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

template<class T> inline T *LoadObject(UObject *Outer, FName PackageName, FName GroupName,
    FName ObjectName, const TCHAR *Filename, DWORD LoadFlags, UPackageMap *Sandbox)
{
    return (T *)UObject::StaticLoadObject(T::StaticClass(), Outer, PackageName, GroupName,
        ObjectName, Filename, LoadFlags, Sandbox);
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

// FAKEMATCH: the original is ReleasePasses with FArray::Add, 0x118f0, expanded in it. The retail link
// expands Add in some of the setups and calls it in others; this twin stands for the first kind.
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

__forceinline void ReleasePassesExpanded(FD3DRenderInterface *RI)
{
    for (INT i = 0; i < RI->CurrentState->NumPasses; i++) {
        RI->CurrentState->Passes[i]->RefCount--;
        FD3DMaterialState *Pass = RI->CurrentState->Passes[i];
        if (!Pass->RefCount) {
            INT Index = AddPointerExpanded(RI->MaterialStates);
            ((FD3DMaterialState **)RI->MaterialStates.Data)[Index] = Pass;
        }
        RI->CurrentState->Passes[i] = 0;
    }
}

// Switches the device's eight lights off.
__forceinline void DisableLights(FD3DRenderInterface *RI)
{
    for (INT i = 0; i < 8; i++) {
        RI->RenDev->DeferredState.LightEnabled[i] = 0;
        RI->CurrentState->LightEnabled[i] = 0;
    }
}

// What the interface draws a shadow or a spotlight for. The members are named by offset.
class AShadowSource {
public:
    BYTE unk_0[0x144];
    UEchelonLightingMaterial *unk_144;  // 0x144
    FLOAT unk_148;                      // 0x148
    FLOAT unk_14c;                      // 0x14c
    BYTE unk_150[0x2e8 - 0x150];
    DWORD unk_2e8;                      // 0x2e8
};

class AEffectSource {
public:
    AShadowSource *unk_0;               // 0x000
    BYTE unk_4[0x24 - 4];
    FVector unk_24;                     // 0x024
    BYTE unk_30[4];
    DWORD unk_34;                       // 0x034
    BYTE unk_38[8];
    INT unk_40;                         // 0x040
    FVector unk_44;                     // 0x044
    BYTE unk_50[0x160 - 0x50];
    FMatrix unk_160;                    // 0x160
    FMatrix unk_1a0;                    // 0x1a0
    FMatrix unk_1e0;                    // 0x1e0
    BYTE unk_220[0x260 - 0x220];
    FVector unk_260;                    // 0x260
    FVector unk_26c;                    // 0x26c
    FLOAT unk_278;                      // 0x278
    FLOAT unk_27c;                      // 0x27c
};

// Hands the matrices and the vertex streams to the fixed function pipeline.
class FD3DFixedFunctionSetup : public FD3DMaterialSetup {
public:
    virtual void SetTransform(FD3DRenderInterface *RI, INT Type, const FMatrix &Matrix);
    virtual INT SetVertexStreams(FD3DRenderInterface *RI, INT Type, FVertexStream **Streams,
        INT NumStreams);
    virtual INT SetDynamicStream(FD3DRenderInterface *RI, INT Type, FVertexStream *Stream);
    void SetOpacityStage(FD3DRenderInterface *RI, UMaterial *Material, FD3DMaterialState *Pass);
};

// The same with a pass for every material. guess: a class of its own; the retail vtables would also
// allow SetMaterial to be a member of FD3DFixedFunctionSetup.
class FD3DMaterialPassSetup : public FD3DFixedFunctionSetup {
public:
    virtual void SetMaterial(FD3DRenderInterface *RI, UMaterial *Material, INT *NumPasses);
};

// The same with the device's lights.
class FD3DLitSetup : public FD3DMaterialPassSetup {
public:
    virtual void SetLight(FD3DRenderInterface *RI, INT Index, class FDynamicLight *Light);
    virtual void SetAmbientLight(FD3DRenderInterface *RI, FColor Color);
    virtual void EnableLighting(FD3DRenderInterface *RI, UBOOL UseDynamic, UBOOL UseStatic,
        FBaseTexture *Lightmap, UBOOL LightingOnly, FSphere LitSphere);
};

// Hands the matrices to a vertex shader (vtable 0x30c088).
class FD3DVertexShaderSetup : public FD3DMaterialSetup {
public:
    virtual void SetTransform(FD3DRenderInterface *RI, INT Type, const FMatrix &Matrix);
    virtual INT SetVertexStreams(FD3DRenderInterface *RI, INT Type, FVertexStream **Streams,
        INT NumStreams);
    virtual INT SetDynamicStream(FD3DRenderInterface *RI, INT Type, FVertexStream *Stream);
    virtual void SetTransformConstants(FD3DRenderInterface *RI);
    virtual void Set(FD3DRenderInterface *RI);
    virtual void Restore(FD3DRenderInterface *RI);
    virtual void SetMaterial(FD3DRenderInterface *RI, UMaterial *Material, INT *NumPasses);

    void SetShaderTransforms(FD3DRenderInterface *RI);
};

// vtable 0x30bea4: ignores the lights.
class FD3DUnlitSetup : public FD3DLitSetup {
public:
    virtual void EnableLighting(FD3DRenderInterface *RI, UBOOL UseDynamic, UBOOL UseStatic,
        FBaseTexture *Lightmap, UBOOL LightingOnly, FSphere LitSphere);
    virtual void SetMaterial(FD3DRenderInterface *RI, UMaterial *Material, INT *NumPasses);
};

// vtable 0x30bf54: also draws the material's opacity on its own.
class FD3DLitSetupB : public FD3DLitSetup {
public:
    virtual void SetMaterial(FD3DRenderInterface *RI, UMaterial *Material, INT *NumPasses);
};

class FD3DSetup3c : public FD3DFixedFunctionSetup {
public:
    virtual void Set(FD3DRenderInterface *RI);
    virtual void Restore(FD3DRenderInterface *RI);
    virtual void SetMaterial(FD3DRenderInterface *RI, UMaterial *Material, INT *NumPasses);
};

class FD3DSetup40 : public FD3DSetup3c {
public:
    virtual void Set(FD3DRenderInterface *RI);
    virtual void Restore(FD3DRenderInterface *RI);
    virtual void SetMaterial(FD3DRenderInterface *RI, UMaterial *Material, INT *NumPasses);
    void SetSpotlightStage(FD3DRenderInterface *RI, INT Stage);
};

class FD3DSetup4c : public FD3DFixedFunctionSetup {
public:
    virtual void Set(FD3DRenderInterface *RI);
    virtual void Restore(FD3DRenderInterface *RI);
    virtual void EnableLighting(FD3DRenderInterface *RI, UBOOL UseDynamic, UBOOL UseStatic,
        FBaseTexture *Lightmap, UBOOL LightingOnly, FSphere LitSphere);
    virtual void SetMaterial(FD3DRenderInterface *RI, UMaterial *Material, INT *NumPasses);
    virtual void VirtualSlot10(FD3DRenderInterface *RI);
};

class FD3DSetup50 : public FD3DSetup4c {
public:
    virtual void Set(FD3DRenderInterface *RI);
    virtual void SetMaterial(FD3DRenderInterface *RI, UMaterial *Material, INT *NumPasses);
};

class FD3DSetup64 : public FD3DFixedFunctionSetup {
public:
    virtual void Set(FD3DRenderInterface *RI);
    virtual void Restore(FD3DRenderInterface *RI);
    virtual void SetMaterial(FD3DRenderInterface *RI, UMaterial *Material, INT *NumPasses);
};

class FD3DSetup58 : public FD3DVertexShaderSetup {
public:
    virtual void Set(FD3DRenderInterface *RI);
    virtual void Restore(FD3DRenderInterface *RI);
    virtual INT SetVertexStreams(FD3DRenderInterface *RI, INT Type, FVertexStream **Streams,
        INT NumStreams);
    virtual INT SetDynamicStream(FD3DRenderInterface *RI, INT Type, FVertexStream *Stream);
    virtual void SetTransformConstants(FD3DRenderInterface *RI);
    void SetFade(FD3DRenderInterface *RI, BYTE Alpha, const FVector &Location,
        const FVector &ViewLocation);

    FLOAT unk_4;                        // 0x4
    FLOAT unk_8;                        // 0x8
};

class FD3DSetup7c : public FD3DMaterialPassSetup {
public:
    virtual void Set(FD3DRenderInterface *RI);
    virtual void EnableLighting(FD3DRenderInterface *RI, UBOOL UseDynamic, UBOOL UseStatic,
        FBaseTexture *Lightmap, UBOOL LightingOnly, FSphere LitSphere);
    virtual void SetMaterial(FD3DRenderInterface *RI, UMaterial *Material, INT *NumPasses);

    class FDynamicLight *Light;         // 0x04
    FMatrix WorldToLight;               // 0x08, name invented
};

class FD3DSetup2c : public FD3DFixedFunctionSetup {
public:
    virtual void Set(FD3DRenderInterface *RI);
    virtual void Restore(FD3DRenderInterface *RI);
    virtual void SetMaterial(FD3DRenderInterface *RI, UMaterial *Material, INT *NumPasses);
    void InitPass(FD3DRenderInterface *RI);
    void SetParticleStages(FD3DRenderInterface *RI, UParticleMaterial *ParticleMaterial,
        FModifierInfo ModifierInfo);
    void SetGreenLight(FD3DRenderInterface *RI, INT Mode, UBOOL Lit, FLOAT Level);
};

class FD3DSetup30 : public FD3DFixedFunctionSetup {
public:
    virtual void Set(FD3DRenderInterface *RI);
    virtual void Restore(FD3DRenderInterface *RI);
    virtual void SetMaterial(FD3DRenderInterface *RI, UMaterial *Material, INT *NumPasses);
    void SetHeatPasses(FD3DRenderInterface *RI, struct FDynamicLightList *Lights);
};

class FD3DSetup34 : public FD3DFixedFunctionSetup {
public:
    virtual void Set(FD3DRenderInterface *RI);
    virtual void Restore(FD3DRenderInterface *RI);
    virtual void SetMaterial(FD3DRenderInterface *RI, UMaterial *Material, INT *NumPasses);
    void ResetStage(FD3DRenderInterface *RI, INT Index);
    void SetParticleStages(FD3DRenderInterface *RI, UParticleMaterial *ParticleMaterial,
        FModifierInfo ModifierInfo);

    FLOAT unk_4;                        // 0x04
};

class FD3DSetup68 : public FD3DFixedFunctionSetup {
public:
    virtual void Set(FD3DRenderInterface *RI);
    virtual void SetMaterial(FD3DRenderInterface *RI, UMaterial *Material, INT *NumPasses);

    BYTE unk_4;                         // 0x04
    BYTE unk_5;                         // 0x05
};

class FD3DSetup70 : public FD3DFixedFunctionSetup {
public:
    virtual void Set(FD3DRenderInterface *RI);
    virtual void SetMaterial(FD3DRenderInterface *RI, UMaterial *Material, INT *NumPasses);

    BYTE unk_4;                         // 0x04
    BYTE unk_5;                         // 0x05
};

#endif
