// versus_convex_volume_box.cpp -- the box a convex volume reports
#include "versus_build.h"
#include "unreal_types.h"
#include "versus_core_math.h"

class UConvexVolume {
public:
    virtual FBox GetRenderBoundingBox(const class AActor *Owner);

    BYTE unk_4[0x68 - 0x4];
    FBox VolumeBox;
};

// UConvexVolume::GetRenderBoundingBox
FBox UConvexVolume::GetRenderBoundingBox(const AActor *Owner)
{
    return VolumeBox;
}
