// bounding_sphere.cpp -- the smallest sphere round a set of points
#include "bounding_sphere.h"

// Asks for room for numElements elements that the block itself knows the size of.
template<class T> inline T* hkAllocateBlock(int numElements, int use)
{
    return static_cast<T*>(hkMemoryInstance->allocate(numElements * sizeof(T), use));
}

// hkGetBoundingSphere: the smallest sphere round some points, larger by tolerance. The name is
// invented.
hkSphere hkGetBoundingSphere(const hkStridedPoints& points, hkReal tolerance)
{
    hkVector4* copies = hkAllocateBlock<hkVector4>(points.m_numPoints, 7);
    int stride = points.m_stride / 4;
    for (int i = 0; i < points.m_numPoints; ++i) {
        copies[i](0) = points.m_points[i * stride];
        copies[i](1) = points.m_points[i * stride + 1];
        copies[i](2) = points.m_points[i * stride + 2];
    }
    hkSphere sphere = hkGetSphereOfPoints(copies, points.m_numPoints, 0, tolerance);
    hkMemoryInstance->deallocate(copies);
    return sphere;
}
