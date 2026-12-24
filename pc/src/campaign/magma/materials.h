// materials.h -- what an image is drawn with
//
// The names are invented.
#ifndef CAMPAIGN_MAGMA_MATERIALS_H
#define CAMPAIGN_MAGMA_MATERIALS_H

#include "block_pool.h"
#include "geometry.h"
#include "visitor.h"

namespace magma {

// A picture of a package, found by its number.
class Material : public Object {
public:
    Material() : textureWidth(0), textureHeight(0) {}
    virtual void Accept(Visitor &visitor) { visitor.VisitMaterial(*this); }
    virtual void Load(Package *package, const char *directory, const char *fileName) = 0;

    // Takes one default material for another where the picture is missing.
    virtual void ChangeDefaultMaterial(Material *material, Material *previous) = 0;

    virtual int GetFormat() const { return 0; }
    virtual void OnSlot5(int, int) {}

    Id GetId() const { return id; }
    void SetId(Id value) { id = value; }
    void SetRegion(const Region &value) { region = value; }

    int GetTextureWidth() const;
    int GetTextureHeight() const;

    // The region in parts of the texture.
    float GetWidth() const;
    float GetHeight() const;
    float GetLeft() const;
    float GetTop() const;
    void SetWidth(float width);
    void SetHeight(float height);
    void SetLeft(float left);
    void SetTop(float top);

    Id id;
    Region region;
    unsigned short textureWidth;
    unsigned short textureHeight;
};

// The material of the program: a Magma picture shown by one of the engine's.
class MaterialUnreal : public Material {
public:
    DECLARE_MAGMA_POOL(MaterialUnreal)

    virtual void Load(Package *package, const char *directory, const char *fileName);
};

} // namespace magma

#endif // CAMPAIGN_MAGMA_MATERIALS_H
