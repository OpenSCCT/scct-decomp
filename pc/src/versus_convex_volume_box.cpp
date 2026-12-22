// versus_convex_volume_box.cpp -- the box a convex volume reports
#include "versus_build.h"
#include "unreal_types.h"

struct FVector {
    FLOAT X, Y, Z;
};

struct FBox {
    FVector Min, Max;

    FBox(const FBox &Other)
    {
        Min.X = Other.Min.X;
        Min.Y = Other.Min.Y;
        Min.Z = Other.Min.Z;
        Max.X = Other.Max.X;
        Max.Y = Other.Max.Y;
        Max.Z = Other.Max.Z;
    }
};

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
