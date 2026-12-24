// package.h -- a menu file: its areas, materials and fonts
//
// The names are invented.
#ifndef CAMPAIGN_MAGMA_PACKAGE_H
#define CAMPAIGN_MAGMA_PACKAGE_H

#include "areas.h"
#include <map>

namespace magma {

typedef std::vector<Area *, Allocator<Area *> > AreaVector;
typedef std::vector<Material *, Allocator<Material *> > MaterialVector;
typedef std::vector<Font *, Allocator<Font *> > FontVector;
typedef std::map<Id, Font *, std::less<Id>, Allocator<std::pair<const Id, Font *> > > FontMap;

class Package : public Object {
public:
    DECLARE_MAGMA_ALLOCATION

    Package();
    virtual ~Package();
    virtual void Accept(Visitor &visitor);

    Area *FindArea(Id id) const;
    int FindAreaIndex(Area *area) const;
    Area *RemoveArea(Area *area);
    void InsertArea(Area *area, int index);
    void AddArea(Area *area);
    Material *RemoveMaterial(Material *material);
    void AddMaterial(Material *material);
    void SetDefaultMaterial(Material *material);
    Font *GetFont(Id id);

    AreaVector areas;
    MaterialVector materials;
    FontVector fonts;
    FontMap fontSubstitutes;
    String name;
    Material *defaultMaterial;
};

// The loaded package with a name, in any case. None gives 0.
Package *FindPackage(const PackageList &packages, const char *name);

} // namespace magma

#endif // CAMPAIGN_MAGMA_PACKAGE_H
