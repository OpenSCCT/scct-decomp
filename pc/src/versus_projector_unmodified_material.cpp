// versus_projector_unmodified_material.cpp -- the material under the special vision modifiers
//
// The projector materials (0xc5360) and the projector render batch (0x14a9c0) read a base
// material through this function. The class and member names are the script classes'.

#include "versus_d3d_vision_modifiers.h"

// GetUnmodifiedMaterial (invented name): the material that a special vision, heat or EMF modifier
// covers. A heat modifier over an EMF modifier, or the reverse, counts as one step.
__declspec(noinline) UMaterial *GetUnmodifiedMaterial(UMaterial *Material)
{
    if (Material) {
        if (Material->IsA(USpecialVisionTextureModifier::StaticClass())) {
            Material = ((USpecialVisionTextureModifier *)Material)->Material;
        } else if (Material->IsA(UHeatTextureModifier::StaticClass())) {
            UMaterial *Covered = ((UHeatTextureModifier *)Material)->Material;
            UEMFTextureModifier *EMFModifier = Cast<UEMFTextureModifier>(Covered);
            if (!EMFModifier) {
                Material = Covered;
            } else {
                Material = EMFModifier->Material;
            }
        } else if (Material->IsA(UEMFTextureModifier::StaticClass())) {
            UMaterial *Covered = ((UEMFTextureModifier *)Material)->Material;
            UHeatTextureModifier *HeatModifier = Cast<UHeatTextureModifier>(Covered);
            if (HeatModifier) {
                Material = HeatModifier->Material;
            } else {
                Material = Covered;
            }
        }
    }
    return Material;
}

// Scaffolding for the link, not part of the unit.
void Driver_GetUnmodifiedMaterial(UMaterial **Out, UMaterial *Material)
{
    Out[0] = GetUnmodifiedMaterial(Material);
    Out[1] = GetUnmodifiedMaterial(Out[2]);
}
