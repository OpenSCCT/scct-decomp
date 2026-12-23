// versus_mgm_image_resource.cpp -- the resource of a Magma image, with the image it starts with

#include "versus_mgm_heap.h"
#include "unreal_types.h"
#include "versus_mgm_contents.h"

// MgmImage::MgmImage
MgmImage::MgmImage()
    : Material(0), Blending(0)
{
    Keyframe = new MgmImageKeyframe;
}
