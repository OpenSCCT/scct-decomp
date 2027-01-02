// spline_points.cpp -- FBSpline: the weight of each control point, points of the curve, and its setup
#include "spline_views.h"

// FBSpline::Blend: the weight of control point k at v, worked out from the weights one degree lower. The name is invented.
FLOAT FBSpline::Blend(INT k, INT Degree, TArray<INT> &Knots, FLOAT v)
{
    if (Degree == 1) {
        if (Knots(k) <= v && v < Knots(k + 1))
            return 1.f;
        return 0.f;
    }
    if (Knots(k + Degree - 1) == Knots(k) && Knots(k + Degree) == Knots(k + 1))
        return 0.f;
    if (Knots(k + Degree - 1) == Knots(k))
        return (Knots(k + Degree) - v) / (Knots(k + Degree) - Knots(k + 1)) * Blend(k + 1, Degree - 1, Knots, v);
    if (Knots(k + Degree) == Knots(k + 1))
        return (v - Knots(k)) / (Knots(k + Degree - 1) - Knots(k)) * Blend(k, Degree - 1, Knots, v);
    return (v - Knots(k)) / (Knots(k + Degree - 1) - Knots(k)) * Blend(k, Degree - 1, Knots, v)
        + (Knots(k + Degree) - v) / (Knots(k + Degree) - Knots(k + 1)) * Blend(k + 1, Degree - 1, Knots, v);
}

// FBSpline::ComputePoint: the point of the curve at v. The name is invented.
void FBSpline::ComputePoint(FLOAT v, FVector *Out)
{
    Out->X = Out->Y = Out->Z = 0.f;
    for (INT k = 0; k <= n; k++)
        *Out = *Out + control(k) * Blend(k, t, u, v);
}
