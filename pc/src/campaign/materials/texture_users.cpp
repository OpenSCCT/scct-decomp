// texture_users.cpp -- UTexture: the textures that streaming and the editor need with it
#include "static_textures.h"

// The textures of an animation that were met so far; an animation may run in a circle. The name is invented.
extern TArray<UTexture *> GSeenTextures;       // 0x111f5ff0

// UTexture::CollectStreamedTextures: adds this texture and those of its animation, if they can be streamed
void UTexture::CollectStreamedTextures(TArray<UTexture *> &Textures)
{
    if (!AnimNext) {
        if (bStreamable)
            Textures.AddUniqueItem(this);
        return;
    }
    GSeenTextures.ArrayNum = 0;
    for (UTexture *Texture = this; Texture; Texture = Texture->AnimNext) {
        if (GSeenTextures.FindItemIndex(Texture) != -1)
            break;
        GSeenTextures.AddItem(Texture);
        if (Texture->bStreamable)
            Textures.AddUniqueItem(Texture);
    }
}

// UTexture::CollectMaterials: adds this texture and those of its animation
void UTexture::CollectMaterials(TArray<UMaterial *> &Materials)
{
    if (!AnimNext) {
        Materials.AddUniqueItem(this);
        return;
    }
    GSeenTextures.ArrayNum = 0;
    for (UTexture *Texture = this; Texture; Texture = Texture->AnimNext) {
        if (GSeenTextures.FindItemIndex(Texture) != -1)
            break;
        GSeenTextures.AddItem(Texture);
        Materials.AddUniqueItem(Texture);
    }
}
