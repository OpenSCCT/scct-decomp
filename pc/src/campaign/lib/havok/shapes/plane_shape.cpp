// plane_shape.cpp -- hkHeightFieldShape and hkPlaneShape, the part of a plane that lies in a box
#include "plane_shape.h"

template struct hkCinfoFunctionsOf<hkPlaneShape>;

// Returns the class description of the shape.
const hkClass* hkPlaneShape::getClass() const
{
    return &hkPlaneShapeClass;
}

// Returns the class description of the shape.
const hkClass* hkHeightFieldShape::getClass() const
{
    return &hkHeightFieldShapeClass;
}

// Returns the number of this type of shape.
int hkPlaneShape::getType() const
{
    return TYPE_PLANE;
}

// Fills the construction record of the shape.
void hkPlaneShape::getCinfo(Cinfo& cinfo) const
{
    hkShape::getCinfo(cinfo);
    cinfo.m_plane = m_plane;
    cinfo.m_aabbCenter = m_aabbCenter;
    cinfo.m_aabbHalfExtents = m_aabbHalfExtents;
}

// Finds where the ray meets the plane and hands it to the collector.
void hkPlaneShape::castRayWithCollector(const hkShapeRayCastInput& input,
                                        const hkCollisionBody& body,
                                        hkRayHitCollector& collector) const
{
    hkShapeRayCastOutput output;
    output.m_hitFraction = collector.m_earlyOutHitFraction;
    if (castRay(input, output)) {
        output.m_normal.setMul(body.m_motion->m_transform.m_rotation, output.m_normal);
        collector.addRayHit(body, output);
    }
}

// The distance of a point from a plane.
static __forceinline hkReal getPlaneDistance(const hkVector4& plane, const hkVector4& point)
{
    hkReal productX = point.x * plane.x;
    hkReal productY = plane.y * point.y;
    hkReal productZ = plane.z * point.z;
    return productX + productY + productZ + plane.w;
}

// The plane for each sphere with the distance as the last number, which is the largest one beside
// the box.
void hkPlaneShape::collideSpheres(const hkSphereList& spheres, hkVector4* planes) const
{
    const hkVector4* sphere = spheres.m_spheres;
    hkVector4* plane = planes;
    for (int i = spheres.m_numSpheres - 1; i >= 0; i--) {
        hkVector4 offset;
        offset.setSub(*sphere, m_aabbCenter);
        if (isInside(offset)) {
            *plane = m_plane;
            (*plane)(3) = getPlaneDistance(m_plane, *sphere);
        } else {
            (*plane)(3) = FLT_MAX;
        }
        plane++;
        sphere++;
    }
}

// An empty surface; the class gives the real ones their start.
hkHeightFieldShape::hkHeightFieldShape()
{
}

// Returns the number of this type of shape.
int hkHeightFieldShape::getType() const
{
    return TYPE_HEIGHT_FIELD;
}

// The middle between two points.
static __forceinline void setMiddle(hkVector4& middle, const hkVector4& a, const hkVector4& b)
{
    middle.x = (a.x + b.x) * 0.5f;
    middle.y = (a.y + b.y) * 0.5f;
    middle.z = (a.z + b.z) * 0.5f;
    middle.w = (a.w + b.w) * 0.5f;
}

// The part of a plane that lies in a box.
hkPlaneShape::hkPlaneShape(const hkVector4& plane, const hkAabb& aabb)
{
    m_plane = plane;
    m_aabbHalfExtents.setSub(aabb.m_max, aabb.m_min);
    hkScaleByIndex(m_aabbHalfExtents, 0.5f);
    setMiddle(m_aabbCenter, aabb.m_min, aabb.m_max);
}

// The plane through the middle of a box.
hkPlaneShape::hkPlaneShape(const hkVector4& normal, const hkVector4& center,
                           const hkVector4& halfExtents)
{
    m_plane = normal;
    m_plane(3) = -center.dot3(normal);
    m_aabbCenter = center;
    m_aabbHalfExtents = halfExtents;
}

// The box around the turned box.
void hkPlaneShape::getAabb(const hkTransform& transform, hkReal tolerance, hkAabb& aabb) const
{
    hkCalcBoxAabb(transform, m_aabbHalfExtents, m_aabbCenter, tolerance, aabb);
}

// Finds where the ray meets the plane from above.
hkBool hkPlaneShape::castRay(const hkShapeRayCastInput& input, hkShapeRayCastOutput& output) const
{
    hkReal fromDistance = getDistance(input.m_from);
    if (fromDistance < 0.0f) {
        return false;
    }
    hkReal toDistance =
        input.m_to.x * m_plane.x + input.m_to.y * m_plane.y + input.m_to.z * m_plane.z + m_plane.w;
    if (toDistance >= 0.0f) {
        return false;
    }
    hkReal fraction = fromDistance / (fromDistance - toDistance);
    hkVector4 point;
    point.setInterpolated(input.m_from, input.m_to, fraction);
    point.sub(m_aabbCenter);
    if (!isInside(point)) {
        return false;
    }
    output.m_hitFraction = fraction;
    output.m_normal = m_plane;
    output.m_shapeKey = 0xffffffff;
    return true;
}

// Takes the record of the shape below it.
hkHeightFieldShape::hkHeightFieldShape(const Cinfo& cinfo) : hkShape(cinfo)
{
}

// Takes plane and box from a construction record.
hkPlaneShape::hkPlaneShape(const Cinfo& cinfo) : hkHeightFieldShape(cinfo)
{
    m_plane = cinfo.m_plane;
    m_plane(3) = -cinfo.m_plane.dot3(cinfo.m_aabbCenter);
    m_aabbCenter = cinfo.m_aabbCenter;
    m_aabbHalfExtents = cinfo.m_aabbHalfExtents;
}
