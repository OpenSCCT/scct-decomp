// package.cpp -- the areas, materials and fonts of one file
#include "package.h"
#include "factories.h"
#include <string.h>
#include <algorithm>

namespace magma {

// Package::FindArea
Area *Package::FindArea(Id id) const
{
    for (AreaVector::const_iterator it = areas.begin(); it != areas.end(); ++it) {
        if ((*it)->id == id)
            return *it;
    }
    return 0;
}

// Package::FindMaterial
Material *Package::FindMaterial(Id id) const
{
    for (MaterialVector::const_iterator it = materials.begin(); it != materials.end(); ++it) {
        if ((*it)->id == id)
            return *it;
    }
    return 0;
}

// Package::SetDefaultMaterial
void Package::SetDefaultMaterial(Material *material)
{
    for (MaterialVector::iterator it = materials.begin(); it != materials.end(); ++it)
        (*it)->ChangeDefaultMaterial(material, defaultMaterial);
    defaultMaterial = material;
}

// Package::FindAreaIndex
int Package::FindAreaIndex(Area *area) const
{
    for (unsigned int i = 0; i < areas.size(); ++i) {
        if (areas[i] == area)
            return i;
    }
    return -1;
}

// Package::RemoveMaterial
Material *Package::RemoveMaterial(Material *material)
{
    MaterialVector::iterator it = std::find(materials.begin(), materials.end(), material);
    if (it != materials.end()) {
        materials.erase(it);
        return material;
    }
    return 0;
}

// Package::RemoveArea
Area *Package::RemoveArea(Area *area)
{
    AreaVector::iterator it = std::find(areas.begin(), areas.end(), area);
    if (it != areas.end()) {
        areas.erase(it);
        return area;
    }
    return 0;
}

// Package::FindFontSubstitute
Font *Package::FindFontSubstitute(const char *fontName) const
{
    FontMap::const_iterator it = fontSubstitutes.find(fontName);
    if (it != fontSubstitutes.end())
        return it->second;
    return 0;
}

// Package::AddMaterial
void Package::AddMaterial(Material *material)
{
    materials.push_back(material);
}

// Package::InsertArea
void Package::InsertArea(Area *area, int index)
{
    areas.insert(areas.begin() + index, area);
}

// Package::GetFont
Font *Package::GetFont(const char *fontName) const
{
    Font *font = FindFontSubstitute(fontName);
    if (font)
        return font;
    for (FontVector::const_iterator it = fonts.begin(); it != fonts.end(); ++it) {
        if (_stricmp((*it)->name, fontName) == 0)
            return it->object;
    }
    return 0;
}

// Package::AddArea
void Package::AddArea(Area *area)
{
    areas.push_back(area);
}

// Package::AddFontSubstitute
void Package::AddFontSubstitute(const char *fontName, Font *font)
{
    fontSubstitutes.insert(FontMap::value_type(fontName, font));
}

// Package::~Package
Package::~Package()
{
    unsigned int i;
    for (i = 0; i < areas.size(); ++i)
        delete areas[i];
    areas.clear();
    for (i = 0; i < materials.size(); ++i)
        delete materials[i];
    materials.clear();
    fonts.clear();
    GetFontManager()->RemoveUnused();
    for (FontMap::iterator it = fontSubstitutes.begin(); it != fontSubstitutes.end(); ++it)
        delete it->second;
    fontSubstitutes.clear();
}

// Package::Package
Package::Package(const String &inName)
    : name(inName), defaultMaterial(0), pageWidth(640), pageHeight(480)
{
    areas.clear();
    materials.clear();
}

} // namespace magma
