// multi_ray_shape.cpp -- hkMultiRayShape, rays that act as a shape
#include "multi_ray_shape.h"

template struct hkCinfoFunctionsOf<hkMultiRayShape>;

// Returns the class description of the shape.
const hkClass* hkMultiRayShape::getClass() const
{
    return &hkMultiRayShapeClass;
}

// Rays do not meet rays: nothing goes to the collector.
void hkMultiRayShape::castRayWithCollector(const hkShapeRayCastInput&, const hkCollisionBody&,
                                           hkRayHitCollector&) const
{
}

// Rays do not meet rays.
hkBool hkMultiRayShape::castRay(const hkShapeRayCastInput&, hkShapeRayCastOutput&) const
{
    return false;
}

// Takes the rays from a construction record and works out their lengths.
hkMultiRayShape::hkMultiRayShape(const Cinfo& cinfo) : hkShape(cinfo)
{
    int numPoints = cinfo.m_rays.getSize();
    for (int i = 0; i < numPoints; i += 2) {
        Ray ray;
        ray.m_start = cinfo.m_rays[i];
        ray.m_end = cinfo.m_rays[i + 1];
        {
            hkVector4 direction;
            direction.setSub3(ray.m_end, ray.m_start);
            ray.m_start.w = direction.length3();
        }
        m_rays.pushBack(ray);
    }
}

// Returns the number of this type of shape.
int hkMultiRayShape::getType() const
{
    return TYPE_MULTI_RAY;
}

// Takes the rays from a list and works out their lengths.
hkMultiRayShape::hkMultiRayShape(const Ray* rays, int numRays)
{
    Ray* ray = m_rays.expandBy(numRays);
    for (int i = numRays - 1; i >= 0; i--) {
        *ray = *rays;
        hkVector4 direction;
        direction.setSub(ray->m_end, ray->m_start);
        ray->m_start(3) = direction.length3();
        ray++;
        rays++;
    }
}

// The box around all ends of rays. The tolerance plays no part.
void hkMultiRayShape::getAabb(const hkTransform& transform, hkReal, hkAabb& aabb) const
{
    hkInplaceArray<Ray, 16> rays;
    rays.setSize(m_rays.getSize());
    hkTransformPoints(transform, &m_rays[0].m_start, 2 * m_rays.getSize(), &rays[0].m_start);
    hkVector4 lowest;
    hkVector4 highest;
    lowest.set(FLT_MAX, FLT_MAX, FLT_MAX, FLT_MAX);
    highest.set(-FLT_MAX, -FLT_MAX, -FLT_MAX, -FLT_MAX);
    for (int i = 0; i < rays.getSize(); i++) {
        lowest.setMin(lowest, rays[i].m_end);
        lowest.setMin(lowest, rays[i].m_start);
        highest.setMax(highest, rays[i].m_end);
        highest.setMax(highest, rays[i].m_start);
    }
    aabb.m_min = lowest;
    aabb.m_max = highest;
}
