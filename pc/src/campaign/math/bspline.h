// bspline.h -- FBSpline, a curve that control points bend
#ifndef CAMPAIGN_MATH_BSPLINE_H
#define CAMPAIGN_MATH_BSPLINE_H

#include "../core/containers.h"

// Core.Object.BSpline: 0x24 bytes
struct FBSpline {
    INT n;
    INT t;
    TArray<INT> u;
    FLOAT increment;
    TArray<FVector> control;
};

#endif // CAMPAIGN_MATH_BSPLINE_H
