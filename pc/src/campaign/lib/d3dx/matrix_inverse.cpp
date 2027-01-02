// matrix_inverse.cpp -- D3DX: the inverse of a matrix (scalar path)

#include "math_types.h"
#include <float.h>

/* c_D3DXMatrixInverse: the inverse, or null if there is none (scalar path; the name is that of the same D3DX
   function in Versus). The 2-by-2 minors of columns 0 and 1 give the last two rows of the
   adjugate and the minors of columns 2 and 3 the first two. Several variables serve twice: z2 to
   z4 and y2 to y4 end up holding adjugate elements, and minor13 the reciprocal of the
   determinant. */
D3DXMATRIX *__stdcall c_D3DXMatrixInverse(
    D3DXMATRIX *out, FLOAT *determinant, const D3DXMATRIX *matrix)
{
    FLOAT x1, x2, x3, x4, y1, y2, y3, y4, z1, z2, z3, z4;
    FLOAT minor12, minor13, minor14, minor23, minor24, minor34;
    FLOAT a11, a21, a31, a32, a33, a34, a41, a42, a43, a44;
    FLOAT det;

    x1 = matrix->m[0][0];
    y1 = matrix->m[0][1];
    x2 = matrix->m[1][0];
    y2 = matrix->m[1][1];
    x3 = matrix->m[2][0];
    y3 = matrix->m[2][1];
    x4 = matrix->m[3][0];
    y4 = matrix->m[3][1];

    minor12 = x1 * y2 - x2 * y1;
    minor13 = x1 * y3 - x3 * y1;
    minor14 = x1 * y4 - x4 * y1;
    minor23 = x2 * y3 - x3 * y2;
    minor24 = x2 * y4 - x4 * y2;
    minor34 = x3 * y4 - x4 * y3;

    z1 = matrix->m[0][2];
    y1 = matrix->m[0][3];
    z2 = matrix->m[1][2];
    y2 = matrix->m[1][3];
    z3 = matrix->m[2][2];
    y3 = matrix->m[2][3];
    z4 = matrix->m[3][2];
    y4 = matrix->m[3][3];
    a44 = z1 * minor23 - z2 * minor13 + z3 * minor12;
    a43 = z2 * minor14 - z4 * minor12 - z1 * minor24;
    a42 = z1 * minor34 - z3 * minor14 + z4 * minor13;
    a41 = z3 * minor24 - z4 * minor23 - z2 * minor34;
    a34 = y2 * minor13 - y3 * minor12 - y1 * minor23;
    a33 = y1 * minor24 - y2 * minor14 + y4 * minor12;
    a32 = y3 * minor14 - y4 * minor13 - y1 * minor34;
    a31 = y2 * minor34 - y3 * minor24 + y4 * minor23;

    minor12 = z1 * y2 - z2 * y1;
    minor13 = z1 * y3 - z3 * y1;
    minor14 = z1 * y4 - z4 * y1;
    minor23 = z2 * y3 - z3 * y2;
    minor24 = z2 * y4 - z4 * y2;
    minor34 = z3 * y4 - z4 * y3;

    x1 = matrix->m[0][0];
    y1 = matrix->m[0][1];
    x2 = matrix->m[1][0];
    y2 = matrix->m[1][1];
    x3 = matrix->m[2][0];
    y3 = matrix->m[2][1];
    x4 = matrix->m[3][0];
    y4 = matrix->m[3][1];
    z4 = y2 * minor13 - y3 * minor12 - y1 * minor23;
    z3 = y1 * minor24 - y2 * minor14 + y4 * minor12;
    z2 = y3 * minor14 - y4 * minor13 - y1 * minor34;
    a11 = y2 * minor34 - y3 * minor24 + y4 * minor23;
    y4 = x1 * minor23 - x2 * minor13 + x3 * minor12;
    y3 = x2 * minor14 - x4 * minor12 - x1 * minor24;
    y2 = x1 * minor34 - x3 * minor14 + x4 * minor13;
    a21 = x3 * minor24 - x4 * minor23 - x2 * minor34;

    det = x4 * z4;
    det += x3 * z3;
    det += x2 * z2;
    det += x1 * a11;
    if (determinant)
        *determinant = det;

    if (0.0f == det)
        return 0;

    minor13 = 1.0f / det;
    if (!_finite(minor13))
        return 0;

    out->m[0][0] = a11 * minor13;
    out->m[0][1] = z2 * minor13;
    out->m[0][2] = z3 * minor13;
    out->m[0][3] = z4 * minor13;
    out->m[1][0] = a21 * minor13;
    out->m[1][1] = y2 * minor13;
    out->m[1][2] = y3 * minor13;
    out->m[1][3] = y4 * minor13;
    out->m[2][0] = a31 * minor13;
    out->m[2][1] = a32 * minor13;
    out->m[2][2] = a33 * minor13;
    out->m[2][3] = a34 * minor13;
    out->m[3][0] = a41 * minor13;
    out->m[3][1] = a42 * minor13;
    out->m[3][2] = a43 * minor13;
    out->m[3][3] = a44 * minor13;
    return out;
}
