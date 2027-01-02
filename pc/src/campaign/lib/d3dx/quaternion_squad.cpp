// quaternion_squad.cpp -- D3DX: the inner points of a smooth path through rotations (scalar path)

#include "math_functions.h"

// QuaternionLog: D3DXQuaternionLn of a value (invented name)
static inline void QuaternionLog(D3DXQUATERNION *out, const D3DXQUATERNION &q)
{
    D3DXQuaternionLn(out, &q);
}

// QuaternionLengthSquared: the square of the length (invented name)
static __forceinline float QuaternionLengthSquared(const D3DXQUATERNION &q)
{
    return q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w;
}

// c_D3DXQuaternionSquadSetup: the control points for D3DXQuaternionSquad between two of four rotations (scalar
// path; the name is that of the same D3DX function in Versus)
void __stdcall c_D3DXQuaternionSquadSetup(
    D3DXQUATERNION *a, D3DXQUATERNION *b, D3DXQUATERNION *c,
    const D3DXQUATERNION *q0, const D3DXQUATERNION *q1,
    const D3DXQUATERNION *q2, const D3DXQUATERNION *q3)
{
    D3DXQUATERNION t0 = *q0, t1 = *q1, t2 = *q2, t3 = *q3;

    // Choose signs so adjacent quaternions follow the shorter arc.
    if (QuaternionLengthSquared(t0 + t1) < QuaternionLengthSquared(t0 - t1))
        t0 = -t0;
    if (QuaternionLengthSquared(t1 + t2) < QuaternionLengthSquared(t1 - t2))
        t2 = -t2;
    if (QuaternionLengthSquared(t2 + t3) < QuaternionLengthSquared(t2 - t3))
        t3 = -t3;

    D3DXQUATERNION inverse, leftLog, rightLog, exponent;

    D3DXQuaternionInverse(&inverse, &t1);
    QuaternionLog(&leftLog, inverse * t0);
    QuaternionLog(&rightLog, inverse * t2);
    {
        D3DXQUATERNION tangent = (rightLog + leftLog) * -0.25f;
        D3DXQuaternionExp(&exponent, &tangent);
    }
    *a = t1 * exponent;

    D3DXQuaternionInverse(&inverse, &t2);
    QuaternionLog(&leftLog, inverse * t1);
    QuaternionLog(&rightLog, inverse * t3);
    {
        D3DXQUATERNION tangent = (rightLog + leftLog) * -0.25f;
        D3DXQuaternionExp(&exponent, &tangent);
    }
    *b = t2 * exponent;
    *c = t2;
}
