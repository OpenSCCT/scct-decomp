// versus_mgm_image_resource.cpp -- the resource of a Magma image, with the image it starts with

#include "versus_mgm_heap.h"
#include "unreal_types.h"

// The library's heap.
inline void *operator new(unsigned int Bytes)
{
    return MagmaMalloc(Bytes, 0);
}

// The keyframe that draws an image.
class MgmImage {
public:
    MgmImage();
    virtual ~MgmImage();

private:
    BYTE unk_04[0x34];
};

// What an element draws, with the keyframe it is at.
class MgmDrawable {
public:
    MgmDrawable() : Keyframe(0) {}
    virtual ~MgmDrawable();

protected:
    MgmImage *Keyframe;
};

// Vtable at VA 0x10bf0eb0.
class FMagmaResourceBase : public MgmDrawable {
public:
    FMagmaResourceBase();
    virtual ~FMagmaResourceBase();

private:
    DWORD unk_08;
    DWORD unk_0c;
};

// FMagmaResourceBase::FMagmaResourceBase
FMagmaResourceBase::FMagmaResourceBase()
    : unk_08(0), unk_0c(0)
{
    Keyframe = new MgmImage;
}
