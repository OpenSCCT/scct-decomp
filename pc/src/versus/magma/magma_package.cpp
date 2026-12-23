// magma_package.cpp -- the Magma library's cache of loaded fonts
#include <string.h>
#include "../build.h"
#include "interface/library.h"
#include "magma_globals.h"
#include "contents.h"
#include "../../unreal_types.h"
#include "names.h"
#include "heap.h"
#include "files.h"

// MgmPackage::~MgmPackage
MgmPackage::~MgmPackage()
{
    INT i;
    for (i = 0; i < Areas.size(); i++)
        delete Areas[i];
    Areas.clear();
    for (i = 0; i < Materials.size(); i++)
        delete Materials[i];
    Materials.clear();
    Fonts.clear();
    GetMgmFontCache()->RemoveUnused();
    for (MgmFontMap::iterator It = FontSubstitutes.begin(); It != FontSubstitutes.end(); ++It)
        delete It->second;
    FontSubstitutes.clear();
}

// basic_string::append(const basic_string &, pos, count)
template MagmaString &MagmaString::append(const MagmaString &, size_t, size_t);

// basic_string::append(const char *, count)
template MagmaString &MagmaString::append(const char *, size_t);

// operator+(const basic_string &, const char *)
template MagmaString std::operator+(const MagmaString &, const char *);

// basic_string::substr(pos, count)
template MagmaString MagmaString::substr(size_t, size_t) const;

// MgmFontCache::Create
MgmFontBase *MgmFontCache::Create(INT Kind)
{
    return Factory->Create(Kind);
}

// MgmFontCache::Find: the font with this name, or none.
MgmFontReference MgmFontCache::Find(const char *Name)
{
    for (MgmFontVector::iterator It = Fonts.begin(); It != Fonts.end(); ++It) {
        if (_stricmp((*It)->Name, Name) == 0)
            return *It;
    }
    return 0;
}

// MgmFontCache::MgmFontCache
MgmFontCache::MgmFontCache(MgmFontFactory *InFactory)
    : Factory(InFactory)
{
}

// MgmFontCache::~MgmFontCache
MgmFontCache::~MgmFontCache()
{
    delete Factory;
}

// MgmFontCache::RemoveUnused: drops every font nobody else refers to.
void MgmFontCache::RemoveUnused()
{
    MgmFontVector::iterator It = Fonts.begin();
    while (It != Fonts.end()) {
        if ((*It)->References > 1)
            ++It;
        else
            It = Fonts.erase(It);
    }
}

// MgmFontCache::Load: makes a font, loads it and keeps it when that succeeds.
MgmFontReference MgmFontCache::Load(const char *Name, INT Kind, MgmPackage *Package)
{
    MgmFontReference Font = Factory->Create(Kind);
    if (!Font.Object || !Font->Load(Directory.c_str(), Name, Package))
        return 0;
    Fonts.push_back(Font);
    return Font;
}

// CreateMgmFontCache
void CreateMgmFontCache(MgmFontFactory *Factory)
{
    GMgmFontCache = new MgmFontCache(Factory);
}

// MagmaShutdownB
void MagmaShutdownB()
{
    delete GMgmFontCache;
    GMgmFontCache = 0;
}

// MgmFontCache::Get: the font with this name, loaded on first use.
MgmFontReference MgmFontCache::Get(const char *Name, INT Kind, MgmPackage *Package)
{
    MgmFontReference Font = Find(Name);
    if (Font.Object)
        return Font;
    return Load(Name, Kind, Package);
}

// MgmChild::GetId
MgmId MgmChild::GetId() const
{
    return Id;
}

// MgmArea::GetId
MgmId MgmArea::GetId() const
{
    return Id;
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

// MgmPackage::MgmPackage
MgmPackage::MgmPackage(const MagmaString &InName)
    : Name(InName), DefaultMaterial(0), PageWidth(640), PageHeight(480)
{
    Areas.clear();
    Materials.clear();
}

// GetMgmName
const char *GetMgmName(INT Table, INT Index)
{
    return GMgmNames[Table][Index];
}

// FindMgmNameIndex
INT FindMgmNameIndex(INT Table, const char *Name)
{
    for (INT i = 0; i < GMgmNameCounts[Table]; i++) {
        if (_stricmp(Name, GMgmNames[Table][i]) == 0)
            return i;
    }
    return -1;
}

// Class and member names are invented.

// MgmResourceName::Resolve: a name without an area resolves to the package alone.
bool MgmResourceName::Resolve(MgmPackage **OutPackage, MgmArea **OutArea, MgmPackage *Package,
    MgmPackageList &Packages)
{
    *OutPackage = 0;
    *OutArea = 0;
    if (_stricmp(PackageName.c_str(), Package->Name.c_str()) == 0)
        *OutPackage = Package;
    else
        *OutPackage = FindMgmPackage(Packages, PackageName.c_str());
    if (PackageName.size() && !*OutPackage)
        return false;
    if (!AreaId.Value)
        return true;
    *OutArea = *OutPackage ? (*OutPackage)->FindArea(AreaId) : 0;
    return *OutArea != 0;
}

// MgmResourceName::MgmResourceName
MgmResourceName::MgmResourceName()
{
}
