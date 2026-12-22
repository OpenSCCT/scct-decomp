// versus_cubemap_face_texture.cpp -- the texture of one face of a static cubemap
#include "versus_texture_layout.h"

class FStaticCubemap : public FCubemap {
public:
    virtual FTexture *GetFace(INT Face);

    UCubemap *Owner;
};

// FStaticCubemap::GetFace: the render interface of the face's current animation frame.
FTexture *FStaticCubemap::GetFace(INT Face)
{
    if (Owner->Faces[Face]) {
        DOUBLE Time = Owner->__LastUpdateTime;
        return (FTexture *)Owner->Faces[Face]->Get(Time, 0)->GetRenderInterface();
    }
    return 0;
}
