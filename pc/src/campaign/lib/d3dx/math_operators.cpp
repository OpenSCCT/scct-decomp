// math_operators.cpp -- D3DX 9: the inline functions of the math header (d3dxmath.obj)
//
// The compiler writes out each inline function that a file uses, also where every call is expanded in
// place. Retail holds these copies. The functions below are scaffolding: they only use the inline
// functions once, and no unit is recorded for them.

#include "math_inline.h"

// UseVectorOperators: scaffolding.
FLOAT UseVectorOperators(D3DXVECTOR2 *v2, D3DXVECTOR3 *v3, D3DXVECTOR4 *v4, FLOAT s)
{
    *v2 = *v2 / s;
    *v3 /= s;
    *v3 = (*v3 - v3[1]) / s;
    *v4 = *v4 / s;
    D3DXVec3Subtract(v3, v3, v3 + 1);
    D3DXVec3Lerp(v3, v3, v3 + 1, s);
    return D3DXVec2LengthSq(v2) + D3DXVec3LengthSq(v3) + D3DXVec3Dot(v3, v3 + 1)
        + D3DXVec4LengthSq(v4);
}

// UseQuaternionOperators: scaffolding.
FLOAT UseQuaternionOperators(D3DXQUATERNION *q, D3DXPLANE *plane, D3DXMATRIX *matrix, FLOAT s)
{
    *q /= s;
    *q = -((*q + q[1]) - q[2] * s) / s;
    *plane = -*plane;
    D3DXMatrixIdentity(matrix);
    D3DXQuaternionConjugate(q, q + 1);
    return D3DXQuaternionLengthSq(q) + D3DXQuaternionDot(q, q + 1);
}

// UsePlaneFunctions: scaffolding.
FLOAT UsePlaneFunctions(const D3DXPLANE *plane, const D3DXVECTOR4 *v4, const D3DXVECTOR3 *v3)
{
    return D3DXPlaneDot(plane, v4) + D3DXPlaneDotCoord(plane, v3) + D3DXPlaneDotNormal(plane, v3);
}
