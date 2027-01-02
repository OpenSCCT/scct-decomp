// shape_descriptions.cpp -- what the library knows about its shapes
//
// Each class hands five functions and a list of members to its description.
#include "shape_descriptions.h"

// Returns the description of the class.
const hkClass* hkBoxShape::getClass() const
{
    return &s_class;
}

// Constructor of the construction record: a cube with edges of two units.
hkBoxShape::Cinfo::Cinfo()
{
    m_halfExtents.set(1.0f, 1.0f, 1.0f);
}

template void hkCinfoFunctionsOf<hkBoxShape>::getCinfoFunc(const void* object, void* cinfo);
template void hkCinfoFunctionsOf<hkBoxShape>::updateFromCinfoFunc(void* object, const void* cinfo);
template void hkCinfoFunctionsOf<hkBoxShape>::destroyCinfoFunc(void* cinfo);
template void hkCinfoFunctionsOf<hkBoxShape>::initCinfoFunc(void* cinfo);

// Returns the description of the class.
const hkClass* hkConvexVerticesShape::getClass() const
{
    return &s_class;
}

template void hkCinfoFunctionsOf<hkConvexVerticesShape>::getCinfoFunc(const void* object, void* cinfo);
template void hkCinfoFunctionsOf<hkConvexVerticesShape>::updateFromCinfoFunc(void* object, const void* cinfo);
template void hkCinfoFunctionsOf<hkConvexVerticesShape>::destroyCinfoFunc(void* cinfo);
template void hkCinfoFunctionsOf<hkConvexVerticesShape>::initCinfoFunc(void* cinfo);

// Returns the description of the class.
const hkClass* hkCapsuleShape::getClass() const
{
    return &s_class;
}

// Constructor of the construction record: a capsule of one unit along x.
hkCapsuleShape::Cinfo::Cinfo()
{
    m_vertexA.set(0.0f, 0.0f, 0.0f);
    m_vertexB.set(1.0f, 0.0f, 0.0f);
}

template void hkCinfoFunctionsOf<hkCapsuleShape>::getCinfoFunc(const void* object, void* cinfo);
template void hkCinfoFunctionsOf<hkCapsuleShape>::updateFromCinfoFunc(void* object, const void* cinfo);
template void hkCinfoFunctionsOf<hkCapsuleShape>::destroyCinfoFunc(void* cinfo);
template void hkCinfoFunctionsOf<hkCapsuleShape>::initCinfoFunc(void* cinfo);

// Returns the description of the class.
const hkClass* hkSphereShape::getClass() const
{
    return &s_class;
}

template void hkCinfoFunctionsOf<hkSphereShape>::getCinfoFunc(const void* object, void* cinfo);
template void hkCinfoFunctionsOf<hkSphereShape>::updateFromCinfoFunc(void* object, const void* cinfo);
template void hkCinfoFunctionsOf<hkSphereShape>::destroyCinfoFunc(void* cinfo);
template void hkCinfoFunctionsOf<hkSphereShape>::initCinfoFunc(void* cinfo);

// Returns the description of the class.
const hkClass* hkTransformShape::getClass() const
{
    return &s_class;
}

// Constructor of the construction record: no shape, at the origin.
hkTransformShape::Cinfo::Cinfo()
{
    m_childShape = 0;
    m_transform.setIdentity();
}

template void* hkCinfoFunctionsOf<hkTransformShape>::createFunc(const void* cinfo);
template void hkCinfoFunctionsOf<hkTransformShape>::getCinfoFunc(const void* object, void* cinfo);
template void hkCinfoFunctionsOf<hkTransformShape>::updateFromCinfoFunc(void* object, const void* cinfo);
template void hkCinfoFunctionsOf<hkTransformShape>::destroyCinfoFunc(void* cinfo);
template void hkCinfoFunctionsOf<hkTransformShape>::initCinfoFunc(void* cinfo);

// Returns the description of the class.
const hkClass* hkListShape::getClass() const
{
    return &s_class;
}

template void hkCinfoFunctionsOf<hkListShape>::getCinfoFunc(const void* object, void* cinfo);
template void hkCinfoFunctionsOf<hkListShape>::updateFromCinfoFunc(void* object, const void* cinfo);
template void hkCinfoFunctionsOf<hkListShape>::destroyCinfoFunc(void* cinfo);
template void hkCinfoFunctionsOf<hkListShape>::initCinfoFunc(void* cinfo);
