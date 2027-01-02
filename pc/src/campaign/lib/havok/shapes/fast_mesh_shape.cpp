// fast_mesh_shape.cpp -- hkFastMeshShape, a mesh of one subpart with 16-bit indices
#include "mesh_shape.h"

template struct hkCinfoFunctionsOf<hkFastMeshShape>;

// Returns the class description of the mesh (0x1131b654).
const hkClass* hkFastMeshShape::getClass() const
{
    return &hkFastMeshShapeClass;
}

// Makes the triangle of a key in the buffer. The key is the number of the triangle.
const hkShape* hkFastMeshShape::getChildShape(hkShapeKey key, hkShapeBuffer& buffer) const
{
    const Subpart& subpart = m_subparts[0];
    const unsigned short* index =
        static_cast<const unsigned short*>(hkAddByteOffset(subpart.m_indexBase,
                                                           subpart.m_indexStriding * key));
    const char* vertices = reinterpret_cast<const char*>(subpart.m_vertexBase);
    int striding = subpart.m_vertexStriding;
    const hkVector4* vertexA = reinterpret_cast<const hkVector4*>(vertices + index[0] * striding);
    const hkVector4* vertexB = reinterpret_cast<const hkVector4*>(vertices + index[1] * striding);
    const hkVector4* vertexC = reinterpret_cast<const hkVector4*>(vertices + index[2] * striding);
    hkTriangleShape* triangle = ::new (&buffer) hkTriangleShape(m_radius);
    triangle->getVertex(0).setMul4(m_scaling, *vertexA);
    triangle->getVertex(1).setMul4(*vertexB, m_scaling);
    triangle->getVertex(2).setMul4(m_scaling, *vertexC);
    return triangle;
}
