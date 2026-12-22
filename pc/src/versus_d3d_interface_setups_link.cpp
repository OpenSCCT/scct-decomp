// versus_d3d_interface_setups_link.cpp -- the functions of the setups that the Direct3D render
// interface calls, linked in as context
//
// Never a unit of its own.
#include "versus_build.h"
#include "versus_d3d_interface.h"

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
