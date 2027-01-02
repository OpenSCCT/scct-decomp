// magma_interaction_pictures.cpp -- adding a material to a menu package from a picture file
#include "magma_material_views.h"
#include "../core/app_strings.h"
#include "../core/app_text.h"
#include "../core/target_platform.h"
#include <string.h>

// USCMagmaInteraction::AddMaterial: adds a material with a picture from the folder of the menu textures, or from a
// folder that the caller names, unless the package has one with that name. The name is invented.
bool CMagmaInteractionMaterials::AddMaterial(magma::Package *Package, const char *Name, const char *FileName,
                                             const char *Option)
{
    if (!Package || !Name || !strcmp(Name, "") || !FileName)
        return false;
    if (!FindMgmMaterial(Package, Name)) {
        magma::MaterialUnreal *Material = (magma::MaterialUnreal *)magma::GetObjectFactory()->CreateMaterial();
        if (Material) {
            magma::SetMaterialName(Material, Package, Name);
            char File[260] = {0};
            TCHAR Folder[256];
            if (Option) {
                appStrcpy(Folder, appFromAnsi(Option));
            } else {
                strcpy(File, FileName);
                if (!strstr(_strupr(File), ".DDS"))
                    strcat(File, ".DDS");
                if (GTargetPlatform == 4)
                    appSprintf(Folder, L"..\\%sMagma\\DataPC\\Textures", appDataFolder());
                else
                    appSprintf(Folder, L"%sMagma\\Data\\Textures", appDataFolder());
            }
            Material->Load(Package, appToAnsi(Folder), File);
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
