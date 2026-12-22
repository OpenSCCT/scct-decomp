// versus_convex_volume_checks.h -- FConvexVolume as its sphere and box tests see it (Versus)
#ifndef VERSUS_CONVEX_VOLUME_CHECKS_H
#define VERSUS_CONVEX_VOLUME_CHECKS_H

#include <xmmintrin.h>

typedef unsigned char BYTE;
typedef int INT;
typedef unsigned long DWORD;
typedef unsigned long UBOOL;
typedef float FLOAT;

extern UBOOL GIsSSE;

struct FVector {
    FLOAT X, Y, Z;

    FLOAT operator|(const FVector &V) const { return X * V.X + Y * V.Y + Z * V.Z; }
};

struct FPlane : public FVector {
    FLOAT W;

    FLOAT PlaneDot(const FVector &P) const { return X * P.X + Y * P.Y + Z * P.Z - W; }
};

struct FSphere : public FPlane {
};

enum { CF_Inside = 0x01, CF_Outside = 0x02 };

class FConvexVolume {
public:
    FPlane BoundingPlanes[32];
    INT NumPlanes;

    BYTE SphereCheck(const FSphere &Sphere) const;
    BYTE BoxCheck(const FVector &Origin, const FVector &Extent) const;
};

#endif
