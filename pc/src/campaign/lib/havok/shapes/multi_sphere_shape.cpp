// multi_sphere_shape.cpp -- hkMultiSphereShape, up to eight spheres that move as one shape
#include "multi_sphere_shape.h"

template struct hkCinfoFunctionsOf<hkMultiSphereShape>;

// Returns the class description of the shape.
const hkClass* hkMultiSphereShape::getClass() const
{
    return &hkMultiSphereShapeClass;
}

// Returns the number of this type of shape.
int hkMultiSphereShape::getType() const
{
    return TYPE_MULTI_SPHERE;
}

// The spheres lie in the shape, so that the caller needs no buffer.
void hkMultiSphereShape::getSpheresInfo(SpheresInfo& info) const
{
    info.m_numSpheres = m_numSpheres;
    info.m_bufferElementSize = sizeof(hkVector4);
    info.m_useBuffer = false;
}

// Returns the spheres in the shape itself.
const hkVector4* hkMultiSphereShape::getSpheres(hkVector4*) const
{
    return m_spheres;
}

// Takes the spheres from a list.
hkMultiSphereShape::hkMultiSphereShape(const hkVector4* spheres, int numSpheres)
{
    for (int i = 0; i < numSpheres; i++) {
        m_spheres[i] = spheres[i];
    }
    m_numSpheres = numSpheres;
}

// Takes the spheres from a construction record.
hkMultiSphereShape::hkMultiSphereShape(const Cinfo& cinfo) : hkSphereRepShape(cinfo)
{
    m_numSpheres = cinfo.m_spheres.getSize();
    for (int i = 0; i < m_numSpheres; i++) {
        m_spheres[i] = cinfo.m_spheres[i];
    }
}

// The box around all spheres.
void hkMultiSphereShape::getAabb(const hkTransform& transform, hkReal tolerance, hkAabb& aabb) const
{
    hkVector4 centers[MAX_SPHERES];
    hkTransformPoints(transform, m_spheres, m_numSpheres, centers);
    hkVector4 lowest;
    hkVector4 highest;
    lowest.set(FLT_MAX, FLT_MAX, FLT_MAX, FLT_MAX);
    highest.set(-FLT_MAX, -FLT_MAX, -FLT_MAX, -FLT_MAX);
    for (int i = 0; i < m_numSpheres; i++) {
        hkVector4 radius;
        radius.setAll(m_spheres[i].w);
        hkVector4 low;
        hkVector4 high;
        low.setSub(centers[i], radius);
        high.setAdd(centers[i], radius);
        lowest.setMin(lowest, low);
        highest.setMax(highest, high);
    }
    hkVector4 margin;
    margin.setAll(tolerance);
    aabb.m_min.setSub(lowest, margin);
    aabb.m_max.setAdd(highest, margin);
}

// Finds the first sphere that the ray meets.
hkBool hkMultiSphereShape::castRay(const hkShapeRayCastInput& input,
                                   hkShapeRayCastOutput& output) const
{
    hkBool isHit = false;
    for (int i = 0; i < m_numSpheres; i++) {
        const hkVector4& sphere = m_spheres[i];
        hkVector4 to = input.m_to;
        to.sub(sphere);
        hkVector4 from = input.m_from;
        from.sub(sphere);
        hkVector4 direction;
        direction.setSub(to, from);
        hkReal b = 2.0f * from.dot3(direction);
        if (b >= 0.0f) {
            continue;
        }
        hkReal a = direction.lengthSquared3();
        hkReal c = from.lengthSquared3() - sphere.w * sphere.w;
        hkReal discriminant = b * b - 4.0f * a * c;
        if (discriminant <= 0.0f) {
            continue;
        }
        hkReal t = (-b - (hkReal)sqrt(discriminant)) * 0.5f;
        if (t >= a || t < 0.0f) {
            continue;
        }
        hkReal fraction = t / a;
        if (fraction < output.m_hitFraction) {
            output.m_hitFraction = fraction;
            isHit = true;
            output.m_normal.setInterpolated(from, to, fraction);
            hkReal inverseRadius = 1.0f / m_spheres[i].w;
            output.m_shapeKey = i;
            hkScaleByIndex(output.m_normal, inverseRadius);
        }
    }
    return isHit;
}

// Finds the first sphere that the ray meets and hands it to the collector.
void hkMultiSphereShape::castRayWithCollector(const hkShapeRayCastInput& input,
                                              const hkCollisionBody& body,
                                              hkRayHitCollector& collector) const
{
    hkShapeRayCastOutput output;
    output.m_hitFraction = collector.m_earlyOutHitFraction;
    if (castRay(input, output)) {
        hkVector4& normal = output.m_normal;
        normal.setRotatedInline(body.m_motion->m_transform.m_rotation, normal);
        collector.addRayHit(body, output);
    }
}
