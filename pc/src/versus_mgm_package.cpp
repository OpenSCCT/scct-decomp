// versus_mgm_package.cpp -- constructor, fonts and default material of a loaded Magma menu file

#include "versus_mgm_heap.h"
#include "versus_mgm_files.h"

// MgmPackage::MgmPackage
MgmPackage::MgmPackage(const MagmaString &InName)
    : Name(InName), DefaultMaterial(0), PageWidth(640), PageHeight(480)
{
    Areas.clear();
    Materials.clear();
}

// MgmPackage::SetDefaultMaterial
void MgmPackage::SetDefaultMaterial(MgmMaterial *Material)
{
    for (MgmMaterialVector::iterator It = Materials.begin(); It != Materials.end(); ++It)
        (*It)->ChangeDefaultMaterial(Material, DefaultMaterial);
    DefaultMaterial = Material;
}

// MgmPackage::FindFontSubstitute
MgmFontBase *MgmPackage::FindFontSubstitute(const char *Replaced)
{
    MgmFontMap::iterator It = FontSubstitutes.find(Replaced);
    if (It != FontSubstitutes.end())
        return It->second;
    return 0;
}

// MgmPackage::FindFont
MgmFontBase *MgmPackage::FindFont(const char *FontName)
{
    MgmFontBase *Font = FindFontSubstitute(FontName);
    if (Font)
        return Font;
    for (MgmFontVector::iterator It = Fonts.begin(); It != Fonts.end(); ++It)
        if (_stricmp(It->Object->Name, FontName) == 0)
            return It->Object;
    return 0;
}

// MgmPackage::AddFontSubstitute
void MgmPackage::AddFontSubstitute(const char *Replaced, MgmFontBase *Font)
{
    FontSubstitutes.insert(MgmFontMap::value_type(Replaced, Font));
}
