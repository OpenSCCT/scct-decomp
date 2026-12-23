// core_convex_volume_face.h -- one side of a convex volume (Versus)
#ifndef VERSUS_MATH_CORE_CONVEX_VOLUME_FACE_H
#define VERSUS_MATH_CORE_CONVEX_VOLUME_FACE_H

// The includer brings FQuat, FVector and TArray. The name is invented.

struct FConvexVolumeFace {
    FConvexVolumeFace();                                    // RVA 0x10c150
    ~FConvexVolumeFace();                                   // RVA 0x10c140

    FQuat Plane;
    TArray<FVector> Points;                                 // +0x10
};

#endif
