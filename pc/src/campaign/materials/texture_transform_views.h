// texture_transform_views.h -- the texture transforms with their constructors
#ifndef CAMPAIGN_MATERIALS_TEXTURE_TRANSFORM_VIEWS_H
#define CAMPAIGN_MATERIALS_TEXTURE_TRANSFORM_VIEWS_H

#include "../core/containers.h"
#include "../object/class.h"

struct FTexFlipParams;

// Two rows of four, for texture coordinates.
struct FMatrix24 {
    FLOAT M[2][4];
};

extern FMatrix24 GIdentityTexTransform;             // 0x111b1a20: changes nothing; the name is invented

// VIEW: part of UTexTransform, to be joined with shader_materials.h
class UTexTransform : public UObject {
public:
    UTexTransform();
    virtual void Update(DOUBLE Time);                   // 24, the name is invented
    virtual void GetFlipParams(FTexFlipParams &Params); // 25
    static void InternalConstructor(void *Place);

    FMatrix24 m_transform;  // 0x28
    FLOAT m_lastUpdateTime;  // 0x48

    DECLARE_LAZY_CLASS(UTexTransform)
};

// VIEW: part of UTexTransformBasic, to be joined with texture_transforms.h
class UTexTransformBasic : public UTexTransform {
public:
    UTexTransformBasic();
    virtual void Update(DOUBLE Time);
    virtual void GetFlipParams(FTexFlipParams &Params);
    static void InternalConstructor(void *Place);

    DECLARE_LAZY_CLASS(UTexTransformBasic)
};

// VIEW: part of UTexTransformOscillator, to be joined with texture_transforms.h
class UTexTransformOscillator : public UTexTransform {
public:
    UTexTransformOscillator();
    virtual void Update(DOUBLE Time);
    virtual void GetFlipParams(FTexFlipParams &Params);
    static void InternalConstructor(void *Place);

    DECLARE_LAZY_CLASS(UTexTransformOscillator)
};

#endif // CAMPAIGN_MATERIALS_TEXTURE_TRANSFORM_VIEWS_H
