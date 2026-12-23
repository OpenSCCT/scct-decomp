// versus_d3d_stage_texture.cpp -- gives one texture stage a bitmap material and its addressing.

#define VERSUS_MATRIX_PLANES_CALLED   // retail calls the copy out of line
#include "versus_d3d_material_stages.h"

/*
================
FD3DRenderInterface::SetStageTexture
================
*/
void FD3DRenderInterface::SetStageTexture(UBitmapMaterial *Material, FD3DStageState *Stage)
{
    if (Material) {
        Stage->Texture = CacheTexture(Material->Get(LockedViewport->CurrentTime,
            LockedViewport)->GetRenderInterface());
        if (Stage->Texture->CubeTexture) {
            Stage->AddressU = RenDev->DefaultTexAddress;
            Stage->AddressV = RenDev->DefaultTexAddress;
        } else {
            switch (Material->UClampMode) {
            case TC_Wrap:
                Stage->AddressU = D3DTADDRESS_WRAP;
                break;
            case TC_Clamp:
                Stage->AddressU = D3DTADDRESS_CLAMP;
                break;
            }
            switch (Material->VClampMode) {
            case TC_Wrap:
                Stage->AddressV = D3DTADDRESS_WRAP;
                break;
            case TC_Clamp:
                Stage->AddressV = D3DTADDRESS_CLAMP;
                break;
            }
        }
        Stage->AddressW = RenDev->DefaultTexAddress;
    } else {
        Stage->Texture = 0;
    }
}
