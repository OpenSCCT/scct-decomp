// spline_views.h -- the members of FBSpline that work out points of the curve
#ifndef CAMPAIGN_MATH_SPLINE_VIEWS_H
#define CAMPAIGN_MATH_SPLINE_VIEWS_H

#include "core_math.h"
#include "../core/containers.h"

// VIEW: part of FBSpline, to be joined with bspline.h. The member functions' names are invented.
struct FBSpline {
    INT n;
    INT t;
    TArray<INT> u;
    FLOAT increment;
    TArray<FVector> control;

    FLOAT Blend(INT k, INT Degree, TArray<INT> &Knots, FLOAT v);                // 0x3fdc00
    void FillKnots(TArray<INT> &Knots, INT Count, INT Degree) const;            // 0x3fddb0
    void ComputePoint(FLOAT v, FVector *Out);                                   // 0x3fde10
    void Init(INT InN, INT InT, const TArray<FVector> &InControl, INT Steps);   // 0x400d80
};

#endif // CAMPAIGN_MATH_SPLINE_VIEWS_H
