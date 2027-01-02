// shape_mass_properties.cpp -- adds the mass properties of any shape to those of a body
//
// The name is invented.
#include "mass_properties.h"
#include "collision_dispatcher.h"
#include "rigid_body.h"
#include "shapes.h"

// Adds a shape of density 1 in some place to the result.
void addShape(const hkShape* shape, const hkTransform& transform, hkMassProperties& result)
{
    hkMassProperties properties;
    switch (shape->getType()) {
    case HK_SHAPE_SPHERE: {
        const hkSphereShape* sphere = static_cast<const hkSphereShape*>(shape);
        hkComputeSphereMassProperties(sphere->m_radius, 1.0f, properties);
        break;
    }
    case HK_SHAPE_BOX: {
        const hkBoxShape* box = static_cast<const hkBoxShape*>(shape);
        hkVector4 halfExtents = box->m_halfExtents;
        hkComputeBoxMassProperties(halfExtents, 1.0f, properties);
        break;
    }
    case HK_SHAPE_CONVEX_VERTICES: {
        const hkConvexShape* convex = static_cast<const hkConvexShape*>(shape);
        hkSphereRepShape::SpheresInfo info;
        convex->getSpheresInfo(info);
        hkArray<hkVector4> buffer;
        if (info.m_useBuffer) {
            buffer.setSize(info.m_numSpheres);
        }
        const hkVector4* spheres = convex->getSpheres(buffer.begin());
        hkArray<hkVector4> points;
        points.setSize(info.m_numSpheres);
        for (int i = 0; i < info.m_numSpheres; i++) {
            points[i] = spheres[i];
        }
        hkComputeHullMassProperties(
            &points[0].x, sizeof(hkVector4), points.getSize(), 1.0f, properties);
        break;
    }
    case HK_SHAPE_TRIANGLE: {
        const hkTriangleShape* triangle = static_cast<const hkTriangleShape*>(shape);
        hkVector4 a = triangle->m_vertexA;
        hkVector4 b = triangle->m_vertexB;
        hkVector4 c = triangle->m_vertexC;
        hkComputeTriangleMassProperties(a, b, c, 1.0f, triangle->m_radius, properties);
        break;
    }
    case HK_SHAPE_BV: {
        const hkBvShape* bv = static_cast<const hkBvShape*>(shape);
        addShape(bv->m_childShape, transform, result);
        return;
    }
    case HK_SHAPE_TRANSFORM: {
        const hkTransformShape* moved = static_cast<const hkTransformShape*>(shape);
        hkTransform childTransform;
        childTransform.setMul(transform, moved->m_transform);
        addShape(moved->m_childShape, childTransform, result);
        return;
    }
    case HK_SHAPE_MULTI_SPHERE: {
        const hkMultiSphereShape* spheres = static_cast<const hkMultiSphereShape*>(shape);
        for (int i = 0; i < spheres->m_numSpheres; i++) {
            hkTransform sphereTransform = transform;
            const hkVector4& center = spheres->m_spheres[i];
            sphereTransform.m_translation.setTransformedPoint(sphereTransform, center);
            hkSphereShape sphere(center(3));
            addShape(&sphere, sphereTransform, result);
        }
        return;
    }
    case HK_SHAPE_COLLECTION:
    case HK_SHAPE_BV_TREE:
    case HK_SHAPE_LIST:
    case HK_SHAPE_MOPP: {
        if (shape->getType() == HK_SHAPE_BV_TREE || shape->getType() == HK_SHAPE_MOPP) {
            shape = static_cast<const hkBvTreeShape*>(shape)->m_collection;
        }
        const hkShapeCollection* collection = static_cast<const hkShapeCollection*>(shape);
        for (int key = collection->getFirstKey(); key != -1; key = collection->getNextKey(key)) {
            hkShapeBuffer buffer;
            const hkShape* child = collection->getChildShape(key, buffer);
            if (child) {
                addShape(child, transform, result);
            }
        }
        return;
    }
    case HK_SHAPE_CAPSULE: {
        const hkCapsuleShape* capsule = static_cast<const hkCapsuleShape*>(shape);
        hkComputeCapsuleMassProperties(
            capsule->m_vertexA, capsule->m_vertexB, capsule->m_radius, 1.0f, properties);
        break;
    }
    case HK_SHAPE_PLANE:
        break;
    case HK_SHAPE_CONVEX_SWEEP:
        addShape(static_cast<const hkConvexSweepShape*>(shape)->m_childShape, transform, result);
        return;
    default:
        return;
    }
    if (properties.m_volume != 0.0f) {
        hkScaleMass(properties.m_volume, properties);
        hkArray<hkMassElement> elements;
        {
            hkMassElement before;
            before.m_properties = result;
            elements.expandOne() = before;
        }
        {
            hkMassElement added;
            added.m_properties = properties;
            added.m_transform = transform;
            elements.expandOne() = added;
        }
        hkCombineMassProperties(elements, result);
    }
}
