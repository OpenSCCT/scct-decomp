// procedural_texture_visibility.cpp -- the level's list of the procedural textures that are on the screen
#include "procedural_texture_object.h"
#include "../actor/level_infos.h"
#include "../actor/controllers.h"
#include "../level/level.h"
#include "../engine/viewport.h"

// VIEW: part of ALevelInfo, to be joined with level_infos.h. The name is invented; the member that it fills is the
// script's visibleProceduralTextures.
class AVisibleTexturesLevelInfo : public ALevelInfo {
public:
    void AddVisibleProceduralTexture(UProceduralTexture *Texture);      // 0x1aa530
};

// UProceduralTexture::Get: a procedural texture that somebody wants to draw is entered in the list of the level.
UBitmapMaterial *UProceduralTexture::Get(DOUBLE Time, UViewport *Viewport, INT Option)
{
    ((AVisibleTexturesLevelInfo *)Viewport->Actor->XLevel->Actors(0))->AddVisibleProceduralTexture(this);
    return this;
}
