// versus_d3d_lit_setup_ambient.cpp -- the ambient light of the lit setups
//
// Class and member names are invented unless a comment says otherwise.

#include "versus_d3d_setup_classes.h"

/*
================
FD3DLitSetup::SetAmbientLight

Half the color. A set EffectAlpha of the interface adds half of itself to each channel.
================
*/
void FD3DLitSetup::SetAmbientLight(FD3DRenderInterface *RI, FColor Color)
{
    BYTE Alpha = RI->EffectAlpha;
    Color.R /= 2;
    Color.G /= 2;
    Color.B /= 2;
    if (Alpha) {
        Color = Color + FColor(Alpha / 2, Alpha / 2, Alpha / 2, 0);
    }
    RI->RenDev->DeferredState.Ambient = Color;
    RI->CurrentState->AmbientColor = Color;
}

// Scaffolding for the link, not part of the unit.
void Escape(const void *Pointer);

void Driver_lit_setup_ambient(FD3DMaterialSetup **Setups)
{
    Escape(&GMalloc);
    Setups[0] = new(L"D3DMaterialState") FD3DLitSetup;
}
