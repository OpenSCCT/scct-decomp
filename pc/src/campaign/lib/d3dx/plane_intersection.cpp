// plane_intersection.cpp -- D3DX: where a line meets a plane (scalar path)

#include "math_types.h"

#include <float.h>

// c_D3DXPlaneIntersectLine: the point where a line meets a plane, or null if it does not (scalar path; the name
// is that of the same D3DX function in Versus)
D3DXVECTOR3 *__stdcall c_D3DXPlaneIntersectLine(
    D3DXVECTOR3 *out, const D3DXPLANE *plane, const D3DXVECTOR3 *a, const D3DXVECTOR3 *b)
{
    FLOAT startDistance = plane->a * a->x + plane->b * a->y + plane->c * a->z;
    FLOAT endDistance = plane->a * b->x + plane->b * b->y + plane->c * b->z;
    FLOAT difference = startDistance - endDistance;
    if (!difference)
        return 0;
    FLOAT t = (startDistance + plane->d) / difference;
    if (!_finite(t))
        return 0;
    out->x = a->x + t * (b->x - a->x);
    out->y = a->y + t * (b->y - a->y);
    out->z = a->z + t * (b->z - a->z);
    return out;
}
