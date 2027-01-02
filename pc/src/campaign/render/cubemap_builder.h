// cubemap_builder.h -- what takes the pictures for the cubemaps of a level, and the actor that says
// where
#ifndef CAMPAIGN_RENDER_CUBEMAP_BUILDER_H
#define CAMPAIGN_RENDER_CUBEMAP_BUILDER_H

#include "../actor/level_infos.h"
#include "../materials/texture_object.h"

class ULevel;
class UModel;
class UViewport;

// Engine.CubemapSampleInfo: 0x2cc bytes. The members are those of the script class.
class ACubemapSampleInfo : public AInfo {
public:
    UCubemap *CubemapTex;                   // 0x2b4
    BITFIELD UseOriginalFaceTexFormat : 1;  // 0x2b8
    BITFIELD SkipFromCubemapRebuild : 1;
    INT CubemapSize;                        // 0x2bc
    TArrayNoInit<FName> ExclusiveObjectsList;   // 0x2c0

    DECLARE_LAZY_CLASS_IN(ACubemapSampleInfo, L"Engine")
};

// VIEW: UTexture, to be joined with materials/texture_object.h: one more function.
class UCompressedTexture : public UTexture {
public:
    void Compress(ETextureFormat NewFormat, INT Option2, INT Option3);      // 0x7a660, name invented
};

// Takes the six pictures of a cubemap with a viewport of its own: 0x74 bytes. The names of the
// class, its members and its functions are invented.
class FCubemapBuilder {
public:
    ULevel *Level;
    UModel *Model;
    UViewport *Viewport;            // 0x8
    FRotator FaceRotations[6];      // 0xc
    BYTE FaceFormats[6];            // 0x54: ETextureFormat
    UTexture *Pictures[6];          // 0x5c

    FCubemapBuilder(ULevel *InLevel, UModel *InModel, ACubemapSampleInfo *Sample);  // 0xa97e0
    void RenderFace(ACubemapSampleInfo *Sample, UTexture *Picture, INT Face);       // 0xa9610
};

#endif // CAMPAIGN_RENDER_CUBEMAP_BUILDER_H
