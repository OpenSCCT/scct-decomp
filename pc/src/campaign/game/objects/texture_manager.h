// texture_manager.h -- UETextureManager
#ifndef CAMPAIGN_GAME_OBJECTS_TEXTURE_MANAGER_H
#define CAMPAIGN_GAME_OBJECTS_TEXTURE_MANAGER_H

#include "../../object/object.h"

class UECanvas;
class UTexture;

// Echelon.ETextureManager.EPos: 0x8 bytes
struct FEPos {
    FLOAT X;
    FLOAT Y;
};

// Echelon.ETextureManager.ETextureInfo: 0x20 bytes
struct FETextureInfo {
    FString TextureName;
    UTexture *TextureOwner;
    FEPos Origin;
    FEPos Size;
};

// Echelon.ETextureManager: 0x38 bytes, 24 virtual functions
class UETextureManager : public UObject {
public:
    TArrayNoInit<FETextureInfo> ArrayTexture;
    INT pixel;

    virtual ~UETextureManager() { ConditionalDestroy(); }

    void DrawTileFromManager(UECanvas *Canvas, INT TextureIndex, FLOAT XL, FLOAT YL, FLOAT U,
        FLOAT V, FLOAT UL, FLOAT VL);
    void GetTextureInfo(INT TextureIndex, UTexture **TexOwner, FLOAT *OriginX, FLOAT *OriginY,
        FLOAT *XL, FLOAT *YL);
    INT GetHeight(INT TextureIndex);
    INT GetWidth(INT TextureIndex);
    INT GetOriginX(INT TextureIndex);
    INT GetOriginY(INT TextureIndex);

    // Functions that scripts call.
    void execDrawTileFromManager(FFrame &Stack, void *const Result);
    void execGetTextureInfo(FFrame &Stack, void *const Result);
    void execGetWidth(FFrame &Stack, void *const Result);
    void execGetHeight(FFrame &Stack, void *const Result);
    void execGetOriginX(FFrame &Stack, void *const Result);
    void execGetOriginY(FFrame &Stack, void *const Result);

    DECLARE_LAZY_CLASS_IN(UETextureManager, L"Echelon")
};

#endif // CAMPAIGN_GAME_OBJECTS_TEXTURE_MANAGER_H
