// package.h -- a menu file: its areas, materials and fonts
//
// The names are invented.
#ifndef CAMPAIGN_MAGMA_PACKAGE_H
#define CAMPAIGN_MAGMA_PACKAGE_H

#include "areas.h"
#include "fonts.h"
#include <map>

namespace magma {

typedef std::vector<Area *, Allocator<Area *> > AreaVector;
typedef std::vector<Material *, Allocator<Material *> > MaterialVector;
typedef std::vector<FontReference, Allocator<FontReference> > FontVector;
typedef std::map<String, Font *, std::less<String>, Allocator<std::pair<const String,
    Font *> > > FontMap;

class Package : public Object {
public:
    DECLARE_MAGMA_ALLOCATION

    Package(const String &inName);
    virtual ~Package();
    virtual void Accept(Visitor &visitor);

    Area *FindArea(Id id) const;
    Material *FindMaterial(Id id) const;
    Material *FindMaterial(const char *name) const { return FindMaterial(HashName(name)); }
    void AddFontSubstitute(const char *fontName, Font *font);
    Font *FindFontSubstitute(const char *fontName) const;
    int FindAreaIndex(Area *area) const;
    Area *RemoveArea(Area *area);
    void InsertArea(Area *area, int index);
    void AddArea(Area *area);
    Material *RemoveMaterial(Material *material);
    void AddMaterial(Material *material);
    void SetDefaultMaterial(Material *material);
    // A substitute comes before the package's own font.
    Font *GetFont(const char *fontName) const;

    void SetPageSize(short width, short height)
    {
        pageWidth = width;
        pageHeight = height;
    }

    short GetPageWidth() const { return pageWidth; }
    short GetPageHeight() const { return pageHeight; }

    AreaVector areas;
    MaterialVector materials;
    FontVector fonts;
    FontMap fontSubstitutes;
    String name;
    Material *defaultMaterial;
    short pageWidth;
    short pageHeight;
};

// The loaded package with a name, in any case. None gives 0.
Package *FindPackage(const PackageList &packages, const char *name);

// The package that holds a material or a font, the given one first. None gives 0.
Package *FindMaterialPackage(const PackageList &packages, Package *package, Material *material);
Package *FindFontPackage(const PackageList &packages, Package *package, Font *font);

} // namespace magma

#endif // CAMPAIGN_MAGMA_PACKAGE_H
