// image_resource.cpp -- the resource of a Magma image, with the image it starts with

#include "heap.h"
#include "../../unreal_types.h"
#include "contents.h"

// MgmImage::MgmImage
MgmImage::MgmImage()
    : Material(0), Blending(0)
{
    Keyframe = new MgmImageKeyframe;
}
