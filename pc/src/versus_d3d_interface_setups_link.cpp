// versus_d3d_interface_setups_link.cpp -- the functions of the setups that the Direct3D render
// interface calls, linked in as context
//
// Never a unit of its own.
#include "versus_build.h"
#include "versus_d3d_interface.h"

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)

enum {
    D3DMCS_MATERIAL = 0,
    D3DMCS_COLOR2 = 2
};

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector operator*(FLOAT Scale) const { return FVector(X * Scale, Y * Scale, Z * Scale); }
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
};

class FBaseTexture;

// The current frame of a texture. The other virtual functions are not used here.
class UBitmapMaterial {
public:
    virtual void VirtualSlot0(); virtual void VirtualSlot1(); virtual void VirtualSlot2();
    virtual void VirtualSlot3(); virtual void VirtualSlot4(); virtual void VirtualSlot5();
    virtual void VirtualSlot6(); virtual void VirtualSlot7(); virtual void VirtualSlot8();
    virtual void VirtualSlot9(); virtual void VirtualSlot10(); virtual void VirtualSlot11();
    virtual void VirtualSlot12(); virtual void VirtualSlot13(); virtual void VirtualSlot14();
    virtual void VirtualSlot15(); virtual void VirtualSlot16(); virtual void VirtualSlot17();
    virtual void VirtualSlot18(); virtual void VirtualSlot19(); virtual void VirtualSlot20();
    virtual void VirtualSlot21(); virtual void VirtualSlot22(); virtual void VirtualSlot23();
    virtual void VirtualSlot24(); virtual void VirtualSlot25(); virtual void VirtualSlot26();
    virtual void VirtualSlot27(); virtual void VirtualSlot28(); virtual void VirtualSlot29();
    virtual void VirtualSlot30(); virtual void VirtualSlot31(); virtual void VirtualSlot32();
    virtual void VirtualSlot33(); virtual void VirtualSlot34();
    virtual FBaseTexture *GetRenderInterface();                         // 0x8c
    virtual UBitmapMaterial *Get(DOUBLE Time, UViewport *Viewport);     // 0x90
};

class ALevelInfo {
public:
    BYTE unk_000[0x34c];
    UBitmapMaterial *unk_34c;           // 0x34c
};

class AActor {
public:
    BYTE unk_000[0x80];
    FVector Location;                   // 0x080
    BYTE unk_08c[0x174 - 0x8c];
    FLOAT unk_174;                      // 0x174
    FLOAT unk_178;                      // 0x178
    BYTE unk_17c[0x1a0 - 0x17c];
    ALevelInfo *Level;                  // 0x1a0
};

struct FDynamicLight {
    AActor *Actor;                      // 0x00
};

struct FDynamicLightList {
    FDynamicLight *Light;               // 0x00
    FDynamicLightList *Next;            // 0x04
};

// 0x4fe60 and 0x620f0. Both keep the usual convention in retail, so they are only declared.
FPlane TransformPlane(const FMatrix *Matrix, const FPlane &P);
FD3DTexture *__stdcall CacheTexture(FD3DRenderInterface *RI, FBaseTexture *Texture);

// FAKEMATCH: the original is 0x74d30, not matched yet. The branches and the values follow the
// retail code.
__declspec(noinline) void FD3DSetup2c::SetGreenLight(FD3DRenderInterface *RI, INT Mode, UBOOL Lit, FLOAT Level)
{
    RI->CurrentState->Passes[0]->Stages[3].TexCoordIndex = Mode == 2;
    _D3DLIGHT8 *Light = &RI->CurrentState->Lights[0];
    if (Lit && Mode != 3 && Mode != 2) {
        Light->Diffuse.g = Level * 0.7f;
        Light->Ambient.g = Level * 0.3f;
    } else if (Mode == 2) {
        RI->RenDev->DeferredState.Lighting = 0;
        RI->RenDev->Direct3DDevice8->SetRenderState(D3DRS_DIFFUSEMATERIALSOURCE, D3DMCS_COLOR2);
        return;
    } else if (Lit || Mode) {
        RI->RenDev->DeferredState.LightEnabled[0] = 0;
        RI->RenDev->DeferredState.Lighting = 1;
        RI->RenDev->Direct3DDevice8->SetRenderState(D3DRS_DIFFUSEMATERIALSOURCE,
            D3DMCS_MATERIAL);
        return;
    } else {
        Light->Diffuse.g = 0.0f;
        Light->Ambient.g = Level;
    }
    Light->Diffuse.r = 0.0f;
    Light->Diffuse.b = 0.0f;
    Light->Ambient.r = 0.0f;
    Light->Ambient.b = 0.0f;
    appMemcpy(&RI->RenDev->DeferredState.Lights[0], Light, sizeof(_D3DLIGHT8));
    RI->RenDev->DeferredState.LightEnabled[0] = 1;
    RI->CurrentState->LightEnabled[0] = 1;
    RI->RenDev->DeferredState.Lighting = 1;
    RI->RenDev->Direct3DDevice8->SetRenderState(D3DRS_DIFFUSEMATERIALSOURCE, D3DMCS_MATERIAL);
}

// FAKEMATCH: the original is 0x76950, not matched yet. The steps follow the retail code. The time
// comes from 0x130 of the viewport, which the interface's header does not name.
__declspec(noinline) void FD3DSetup30::SetHeatPasses(FD3DRenderInterface *RI,
    FDynamicLightList *Lights)
{
    FD3DTexture *Texture = RI->CurrentState->Passes[0]->Stages[0].Texture;
    if (!Texture) {
        DOUBLE Time = *(DOUBLE *)((BYTE *)RI->Viewport + 0x130);
        Texture = CacheTexture(RI, Lights->Light->Actor->Level->unk_34c->Get(Time, RI->Viewport)
            ->GetRenderInterface());
        RI->CurrentState->Passes[0]->Stages[0].Texture = Texture;
    }
    RI->CurrentState->NumPasses = 0;
    for (; Lights; Lights = Lights->Next) {
        if (RI->CurrentState->NumPasses >= 8) {
            break;
        }
        FD3DMaterialState *Pass = RI->CurrentState->Passes[RI->CurrentState->NumPasses];
        FDynamicLight *Light = Lights->Light;
        FLOAT Scale = 0.5f / Light->Actor->unk_174;
        FPlane Place = TransformPlane(&RI->CurrentState->WorldToCamera,
            FPlane(Light->Actor->Location.X, Light->Actor->Location.Y, Light->Actor->Location.Z,
                1.0f));
        FVector Scaled = FVector(Place.X, Place.Y, Place.Z) * Scale;
        Pass->Stages[0].Matrix.M[1][1] = Scale;
        Pass->Stages[1].Texture = Texture;
        Pass->Stages[0].Texture = Texture;
        Pass->Stages[0].Matrix.M[2][2] = Scale;
        Pass->Stages[1].Matrix.M[0][0] = Scale;
        FVector Offset = FVector(0.5f, 0.5f, 0.5f) - Scaled;
        Pass->Stages[1].Matrix.M[3][0] = Offset.Z;
        Pass->Stages[0].Matrix.M[3][1] = Offset.Y;
        Pass->Stages[0].Matrix.M[3][0] = Offset.X;
        Pass->PixelShaderConstants[0] = FPlane(0.0f, Light->Actor->unk_178, 0.0f, 0.0f);
        RI->CurrentState->NumPasses++;
    }
}

// FAKEMATCH: the original is 0x77130, not matched yet. The values follow the retail code.
void FD3DSetup58::SetFade(FD3DRenderInterface *RI, BYTE Alpha, const FVector &Location,
    const FVector &ViewLocation)
{
    unk_4 = Alpha * (1.0f / 255.0f);
    FLOAT X = Location.X - ViewLocation.X;
    FLOAT Y = Location.Y - ViewLocation.Y;
    FLOAT Z = Location.Z - ViewLocation.Z;
    FLOAT Distance = (FLOAT)sqrt(X * X + Y * Y + Z * Z);
    unk_8 = Distance >= 1500.0f ? 0.0f : 1.0f - Distance * (1.0f / 1500.0f);
    RI->CurrentState->Passes[0]->TextureFactor = (INT)(unk_8 * 255.0f) << 24 | 0x7f997f;
    RI->CurrentState->CommittedPass = 0;
}

inline FLOAT Clamp(FLOAT X, FLOAT Min, FLOAT Max)
{
    return X < Min ? Min : X > Max ? Max : X;
}

// 0x77750, as the recorded unit versus-vd-77750 has it.
void FD3DSetup68::SetGrey(FD3DRenderInterface *RI, FLOAT Level, bool Enabled, BYTE InFlag)
{
    unk_5 = InFlag;
    unk_4 = !Enabled;
    if (Enabled) {
        Level = Clamp(Level, 0.0f, 1.0f);
    } else {
        Level = 0.0f;
    }
    INT Grey = (INT)((1.0f - Level) * 255.0f);
    FD3DMaterialState *Pass = RI->CurrentState->Passes[0];
    if (Pass) {
        Pass->TextureFactor = (Grey & 0xff) | ((Grey & 0xff) << 8) | ((Grey & 0xff) << 16);
    }
}

// 0x77ec0, as the recorded unit versus-vd-77ec0 has it.
void FD3DSetup70::SetGrey(BYTE InFlag, FD3DRenderInterface *RI, BYTE Enabled, FLOAT Level)
{
    unk_5 = InFlag;
    unk_4 = Enabled == 0;
    if (Level < 0.0f) {
        Level = 0.0f;
    } else if (Level > 1.0f) {
        Level = 1.0f;
    }
    DWORD Grey = (DWORD)(INT)(Level * 255.0f);
    DWORD Low = Grey & 0xff;
    RI->CurrentState->Passes[0]->TextureFactor = (((Grey << 8 | Low) << 8 | Low) << 8) | Low;
}
