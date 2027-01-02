// magma_material_views.h -- the materials that the menus add to a package of their own
#ifndef CAMPAIGN_MENUS_MAGMA_MATERIAL_VIEWS_H
#define CAMPAIGN_MENUS_MAGMA_MATERIAL_VIEWS_H

#include "../object/object.h"
#include "../magma/interface/unreal_objects.h"

namespace magma {

// Gives a material a name that is new in the package, with the ID that goes with it. The name is invented.
String SetMaterialName(Material *material, Package *package, const String &name);      // 0x4257c0

} // namespace magma

// The material of a package with a name. The name of the function is taken over from Versus.
magma::Material *FindMgmMaterial(magma::Package *Package, const char *Name);           // 0x10d610

// VIEW: part of USCMagmaInteraction, to be joined with menus/magma_interaction.h. None reads the interaction.
class CMagmaInteractionMaterials {
public:
    bool RemoveMaterial(magma::Package *Package, const char *Name);                     // 0x10f290
    bool AddMaterial(magma::Package *Package, const char *Name, const char *FileName, const char *Option);  // 0x10fc40
    bool AddMaterial(magma::Package *Package, const char *Name, UMaterial *Texture);    // 0x10fe30
};

#endif // CAMPAIGN_MENUS_MAGMA_MATERIAL_VIEWS_H
