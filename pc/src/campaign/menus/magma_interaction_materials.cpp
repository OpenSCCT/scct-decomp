// magma_interaction_materials.cpp -- finding, adding and removing materials of a menu package by name
#include "magma_material_views.h"

// FindMgmMaterial
magma::Material *FindMgmMaterial(magma::Package *Package, const char *Name)
{
    return Package->FindMaterial(Name);
}

// USCMagmaInteraction::RemoveMaterial: deletes the material with a name. The name is invented.
bool CMagmaInteractionMaterials::RemoveMaterial(magma::Package *Package, const char *Name)
{
    if (!Package || !Name)
        return false;
    for (magma::MaterialVector::iterator It = Package->materials.begin(); It != Package->materials.end(); ++It) {
        if ((*It)->GetId() == magma::HashName(Name)) {
            delete *It;
            Package->materials.erase(It);
            return true;
        }
    }
    return false;
}

// USCMagmaInteraction::AddMaterial: adds a material that shows a texture of the engine, unless the package has one
// with that name. The name is invented.
bool CMagmaInteractionMaterials::AddMaterial(magma::Package *Package, const char *Name, UMaterial *Texture)
{
    if (!Package || !Name || !strcmp(Name, ""))
        return false;
    if (!Package->FindMaterial(Name)) {
        magma::MaterialUnreal *Material = (magma::MaterialUnreal *)magma::GetObjectFactory()->CreateMaterial();
        if (Material) {
            magma::SetMaterialName(Material, Package, Name);
            Material->SetMaterial(Texture);
            if (Material->GetTexture()) {
                Package->materials.push_back(Material);
            } else {
                delete Material;
                return false;
            }
        }
    }
    return true;
}
