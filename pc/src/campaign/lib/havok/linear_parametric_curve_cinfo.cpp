// linear_parametric_curve_cinfo.cpp -- the construction record of hkLinearParametricCurve
#include "linear_parametric_curve.h"

// The record of an open path without points.
hkLinearParametricCurve::Cinfo::Cinfo()
{
    m_smoothingFactor = 0.01f;
    m_closedLoop = false;
}

// The functions of the class description.
template struct hkCinfoFunctionsOf<hkLinearParametricCurve>;
