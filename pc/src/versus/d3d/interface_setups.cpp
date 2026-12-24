// interface_setups.cpp -- the functions of the Direct3D render interface that pass a
// change on to one of its setups

#include "../build.h"
#include "interface.h"

// Lights particles with the shades of green that the mode asks for.
void FD3DRenderInterface::SetGreenLight(INT Mode, UBOOL Lit, FLOAT Level)
{
    SetHeatLight(&Setup2c, this, Mode, Lit, Level);
}

// Makes one pass for every light of the list.
void FD3DRenderInterface::SetHeatPasses(FDynamicLightList *Lights)
{
    Setup30.SetHeatPasses(this, Lights);
}

// Fades by the distance between two places.
void FD3DRenderInterface::SetFade(BYTE Alpha, const FPlane &Location, const FVector &ViewLocation)
{
    Setup58.SetFade(this, Alpha, Location, ViewLocation);
}

// Sets the grey of the setup at 0x68.
void FD3DRenderInterface::SetGrey68(bool Enabled, FLOAT Level, BYTE Flag)
{
    Setup68.SetGrey(this, Level, Enabled, Flag);
}

// Sets the grey of the setup at 0x70.
void FD3DRenderInterface::SetGrey70(BYTE Enabled, FLOAT Level, BYTE Flag)
{
    Setup70.SetGrey(Flag, this, Enabled, Level);
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
inline void *operator new(unsigned int, void *Place) { return Place; }
void Driver_62180(void *Memory)
{
    Escape(new(Memory) FD3DRenderInterface);
}

// Never a unit of its own.

// The link reads the functions below as context. Other sources record them.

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
