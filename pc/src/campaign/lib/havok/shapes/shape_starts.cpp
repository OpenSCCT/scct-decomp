// shape_starts.cpp -- the constructors that the classes of shapes share
//
// They stand in the declarations of the classes. The image also has each of them as a function of its own.
#include "solid_shapes.h"

#pragma inline_depth(0)
// A class on top of each shape makes the compiler give out the constructors. None of this is part of the image.
struct hkKeptShape : public hkShape {
    hkKeptShape();
    hkKeptShape(const Cinfo& cinfo);
};
hkKeptShape::hkKeptShape() {}
hkKeptShape::hkKeptShape(const Cinfo& cinfo) : hkShape(cinfo) {}

struct hkKeptCollection : public hkShapeCollection {
    hkKeptCollection();
};
hkKeptCollection::hkKeptCollection() {}

struct hkKeptSphereRepShape : public hkSphereRepShape {
    hkKeptSphereRepShape();
};
hkKeptSphereRepShape::hkKeptSphereRepShape() {}

struct hkKeptConvexShape : public hkConvexShape {
    hkKeptConvexShape(hkReal radius);
    hkKeptConvexShape(const Cinfo& cinfo);
};
hkKeptConvexShape::hkKeptConvexShape(hkReal radius) : hkConvexShape(radius) {}
hkKeptConvexShape::hkKeptConvexShape(const Cinfo& cinfo) : hkConvexShape(cinfo) {}

struct hkKeptTriangleShape : public hkTriangleShape {
    hkKeptTriangleShape(hkReal radius);
};
hkKeptTriangleShape::hkKeptTriangleShape(hkReal radius) : hkTriangleShape(radius)
{
    setVertex(0, m_vertexB);
}

struct hkKeptTreeShape : public hkBvTreeShape {
    hkKeptTreeShape(const hkShapeCollection* collection);
    hkKeptTreeShape(const Cinfo& cinfo);
};
hkKeptTreeShape::hkKeptTreeShape(const hkShapeCollection* collection) : hkBvTreeShape(collection) {}
hkKeptTreeShape::hkKeptTreeShape(const Cinfo& cinfo) : hkBvTreeShape(cinfo) {}
#pragma inline_depth()
