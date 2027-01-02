// spline_curve_setup.cpp -- FBSplineCurve: a B-spline that owns its control points and its knots
#include "spline_views.h"

// VIEW: part of FBSplineCurve, to be joined with bspline.h. The names come from render/level_info_views.h,
// where they are invented.
struct FBSplineCurve : public FBSpline {
    FBSplineCurve();                                                                                // 0x400e50
    void Empty();                                                                                   // 0x400e00
    void Init(INT Points, INT Degree, const TArray<FVector> &ControlPoints, INT Resolution);        // 0x400d80
};

// FBSplineCurve::Init: takes the control points and works out the knots and the step between two points
// FAKEMATCH: an inline method of the array that sets its count to zero, in place of the pointer
void FBSplineCurve::Init(INT Points, INT Degree, const TArray<FVector> &ControlPoints, INT Resolution)
{
    n = Points;
    t = Degree;
    control = ControlPoints;
    INT *Num = &u.ArrayNum;
    *Num = 0;
    u.AddZeroed(n + t + 1);
    FillKnots(u, n, t);
    increment = (FLOAT)(n - t + 2) / (Resolution - 1);
}

// FBSplineCurve::Empty: lets go of both arrays. The name is invented.
void FBSplineCurve::Empty()
{
    control.Empty();
    u.Empty();
}

// FBSplineCurve::FBSplineCurve
FBSplineCurve::FBSplineCurve()
{
    increment = 0.f;
    t = 0;
    n = 0;
}
