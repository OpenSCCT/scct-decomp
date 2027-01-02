// mesh_shape.cpp -- hkMeshShape, the triangles of a mesh in the caller's memory
#include "mesh_shape.h"

// 0x111dfeac: a triangle whose cross product has a smaller squared length than this is left out.
// The name is invented.
extern hkReal hkMinTriangleAreaSquared;

// The construction record of a mesh: no subparts, a skin of 0.05 and twelve bits for the number of
// a subpart.
hkMeshShape::Cinfo::Cinfo()
{
    m_radius = 0.05f;
    m_scaling.set(1.0f, 1.0f, 1.0f);
    m_numBitsForSubpartIndex = 12;
}

// Frees the twelve arrays of the construction record.
hkMeshShape::Cinfo::~Cinfo()
{
}

template struct hkCinfoFunctionsOf<hkMeshShape>;
template class hkElementsInside<hkMeshShape::Subpart, 1>;

// Returns the class description of the mesh (0x1131b514).
const hkClass* hkMeshShape::getClass() const
{
    return &hkMeshShapeClass;
}

// A mesh without subparts; the name of the class is the library's.
hkMeshShape::hkMeshShape(int numBitsForSubpartIndex)
{
    m_scaling.set(1.0f, 1.0f, 1.0f, 1.0f);
    m_radius = 0.05f;
    m_numBitsForSubpartIndex = numBitsForSubpartIndex;
}

// Builds a mesh from its construction record: one subpart for each entry of the arrays.
hkMeshShape::hkMeshShape(const Cinfo& cinfo) : hkShapeCollection(cinfo)
{
    m_radius = cinfo.m_radius;
    m_scaling = cinfo.m_scaling;
    int numSubparts = cinfo.m_numTrianglesArray.getSize();
    m_subparts.setSize(numSubparts);
    for (int i = 0; i < numSubparts; i++) {
        Subpart& subpart = m_subparts[i];
        subpart.m_vertexBase = cinfo.m_vertexBaseArray[i];
        subpart.m_vertexStriding = cinfo.m_vertexStridingArray[i];
        subpart.m_numVertices = cinfo.m_numVerticesArray[i];
        subpart.m_indexBase = cinfo.m_index32BaseArray[i];
        subpart.m_stridingType = cinfo.m_stridingTypeArray[i];
        subpart.m_indexStriding = cinfo.m_indexStridingArray[i];
        subpart.m_numTriangles = cinfo.m_numTrianglesArray[i];
        subpart.m_materialIndexBase = cinfo.m_materialIndexBaseArray[i];
        subpart.m_materialIndexStriding = cinfo.m_materialIndexStridingArray[i];
        subpart.m_materialBase = cinfo.m_materialBaseArray[i];
        subpart.m_materialStriding = cinfo.m_materialStridingArray[i];
        subpart.m_numMaterials = cinfo.m_numMaterialsArray[i];
        subpart.completeMaterials();
    }
    m_numBitsForSubpartIndex = cinfo.m_numBitsForSubpartIndex;
}

// Fills the construction record of a mesh: one entry in each array for each subpart.
void hkMeshShape::getCinfo(Cinfo& cinfo) const
{
    hkShape::getCinfo(cinfo);
    cinfo.m_radius = m_radius;
    cinfo.m_scaling = m_scaling;
    cinfo.m_numBitsForSubpartIndex = m_numBitsForSubpartIndex;
    int numSubparts = m_subparts.getSize();
    cinfo.m_vertexBaseArray.setSize(numSubparts);
    cinfo.m_vertexStridingArray.setSize(numSubparts);
    cinfo.m_numVerticesArray.setSize(numSubparts);
    cinfo.m_index32BaseArray.setSize(numSubparts);
    cinfo.m_stridingTypeArray.setSize(numSubparts);
    cinfo.m_indexStridingArray.setSize(numSubparts);
    cinfo.m_numTrianglesArray.setSize(numSubparts);
    cinfo.m_materialIndexBaseArray.setSize(numSubparts);
    cinfo.m_materialIndexStridingArray.setSize(numSubparts);
    cinfo.m_materialBaseArray.setSize(numSubparts);
    cinfo.m_materialStridingArray.setSize(numSubparts);
    cinfo.m_numMaterialsArray.setSize(numSubparts);
    for (int i = 0; i < numSubparts; i++) {
        const Subpart& subpart = m_subparts[i];
        cinfo.m_vertexBaseArray[i] = subpart.m_vertexBase;
        cinfo.m_vertexStridingArray[i] = subpart.m_vertexStriding;
        cinfo.m_numVerticesArray[i] = subpart.m_numVertices;
        cinfo.m_index32BaseArray[i] = subpart.m_indexBase;
        cinfo.m_stridingTypeArray[i] = subpart.m_stridingType;
        cinfo.m_indexStridingArray[i] = subpart.m_indexStriding;
        cinfo.m_numTrianglesArray[i] = subpart.m_numTriangles;
        cinfo.m_materialIndexBaseArray[i] = subpart.m_materialIndexBase;
        cinfo.m_materialIndexStridingArray[i] = subpart.m_materialIndexStriding;
        cinfo.m_materialBaseArray[i] = subpart.m_materialBase;
        cinfo.m_materialStridingArray[i] = subpart.m_materialStriding;
        cinfo.m_numMaterialsArray[i] = subpart.m_numMaterials;
        if (cinfo.m_materialIndexBaseArray[i] == reinterpret_cast<const unsigned
            char*>(&hkZeroVector)) {
            cinfo.m_materialIndexBaseArray[i] = 0;
            cinfo.m_materialBaseArray[i] = 0;
        }
    }
}

// Sets the factors for the three axes.
void hkMeshShape::setScaling(const hkVector4& scaling)
{
    m_scaling = scaling;
}

// Adds a subpart and gives it a material when it has none.
void hkMeshShape::addSubpart(const Subpart& subpart)
{
    Subpart& added = m_subparts.expandOne();
    added = subpart;
    added.completeMaterials();
}

// Returns the number of this type of shape.
int hkMeshShape::getType() const
{
    return TYPE_MESH;
}

// Grows a box so that a vertex of the mesh lies in it.
static void includeVertex(const hkReal* vertex, const hkTransform& transform, hkAabb& aabb,
                          const hkVector4& scaling)
{
    hkVector4 scaled;
    scaled.set(vertex[0] * scaling.x, vertex[1] * scaling.y, vertex[2] * scaling.z);
    hkVector4 point;
    point.setTransformedPoint(transform, scaled);
    aabb.m_min.setMin(aabb.m_min, point);
    aabb.m_max.setMax(aabb.m_max, point);
}

// The box around all vertices that a triangle uses.
void hkMeshShape::getAabb(const hkTransform& transform, hkReal tolerance, hkAabb& aabb) const
{
    aabb.m_min.set(FLT_MAX, FLT_MAX, FLT_MAX);
    aabb.m_max.set(-FLT_MAX, -FLT_MAX, -FLT_MAX);
    for (int i = 0; i < m_subparts.getSize(); i++) {
        const Subpart& subpart = m_subparts[i];
        for (int j = 0; j < subpart.m_numTriangles; j++) {
            const hkReal* vertexA;
            const hkReal* vertexB;
            const hkReal* vertexC;
            if (subpart.m_stridingType == INDICES_INT16) {
                const unsigned short* index = static_cast<const unsigned short*>(
                    hkAddByteOffset(subpart.m_indexBase, j * subpart.m_indexStriding));
                vertexA = subpart.getVertex(index[0]);
                vertexB = subpart.getVertex(index[1]);
                vertexC = subpart.getVertex(index[2]);
            } else {
                const int* index = static_cast<const int*>(
                    hkAddByteOffset(subpart.m_indexBase, j * subpart.m_indexStriding));
                vertexA = subpart.getVertex(index[0]);
                vertexB = subpart.getVertex(index[1]);
                vertexC = subpart.getVertex(index[2]);
            }
            includeVertex(vertexA, transform, aabb, m_scaling);
            includeVertex(vertexB, transform, aabb, m_scaling);
            includeVertex(vertexC, transform, aabb, m_scaling);
        }
    }
    hkVector4 margin;
    margin.setAll(tolerance + m_radius);
    aabb.m_min.sub(margin);
    aabb.m_max.add(margin);
}

// The first triangle of the first subpart.
hkShapeKey hkMeshShape::getFirstKey() const
{
    return 0;
}

// Whether the triangle is too narrow to have a normal.
hkBool isDegenerate(const hkTriangleShape* triangle)
{
    hkVector4 edgeB;
    hkVector4 edgeC;
    edgeB.setSub(triangle->m_vertexA, triangle->m_vertexB);
    edgeC.setSub(triangle->m_vertexA, triangle->m_vertexC);
    hkVector4 normal;
    normal.setCross(edgeB, edgeC);
    if (normal.lengthSquared3() < hkMinTriangleAreaSquared) {
        return true;
    }
    return false;
}

// The next triangle that has a normal; -1 after the last one.
hkShapeKey hkMeshShape::getNextKey(hkShapeKey key) const
{
    for (;;) {
        ++key;
        int subpart = getSubpartIndex(key);
        if (getTriangleIndex(key) >= m_subparts[subpart].m_numTriangles) {
            key = (subpart + 1) << (32 - m_numBitsForSubpartIndex);
        }
        if ((key >> (32 - m_numBitsForSubpartIndex)) >= (unsigned int)m_subparts.getSize()) {
            return 0xffffffff;
        }
        hkShapeBuffer buffer;
        if (!isDegenerate(static_cast<const hkTriangleShape*>(getChildShape(key, buffer)))) {
            return key;
        }
    }
}

// Makes the triangle of a key in the buffer.
const hkShape* hkMeshShape::getChildShape(hkShapeKey key, hkShapeBuffer& buffer) const
{
    int triangleIndex = getTriangleIndex(key);
    const Subpart& subpart = m_subparts[getSubpartIndex(key)];
    const hkReal* vertexA;
    const hkReal* vertexB;
    const hkReal* vertexC;
    if (subpart.m_stridingType == INDICES_INT16) {
        const unsigned short* index = static_cast<const unsigned short*>(
            hkAddByteOffset(subpart.m_indexBase, triangleIndex * subpart.m_indexStriding));
        vertexA = subpart.getVertex(index[0]);
        vertexB = subpart.getVertex(index[1]);
        vertexC = subpart.getVertex(index[2]);
    } else {
        const int* index = static_cast<const int*>(
            hkAddByteOffset(subpart.m_indexBase, triangleIndex * subpart.m_indexStriding));
        vertexA = subpart.getVertex(index[0]);
        vertexB = subpart.getVertex(index[1]);
        vertexC = subpart.getVertex(index[2]);
    }
    const hkVector4& scaling = m_scaling;
    hkVector4 pointA;
    hkVector4 pointB;
    hkVector4 pointC;
    pointA.set(vertexA[0] * scaling.x, vertexA[1] * scaling.y, vertexA[2] * scaling.z);
    pointB.set(vertexB[0] * scaling.x, vertexB[1] * scaling.y, vertexB[2] * scaling.z);
    pointC.set(vertexC[0] * scaling.x, vertexC[1] * scaling.y, vertexC[2] * scaling.z);
    hkTriangleShape* triangle = ::new (&buffer) hkTriangleShape(m_radius);
    triangle->m_vertexA = pointA;
    triangle->m_vertexB = pointB;
    triangle->m_vertexC = pointC;
    return triangle;
}

// The material of a triangle.
int hkMeshShape::getFilterInfo(hkShapeKey key) const
{
    const Subpart& subpart = m_subparts[getSubpartIndex(key)];
    int material = subpart.m_materialIndexBase[getTriangleIndex(key) *
        subpart.m_materialIndexStriding];
    return *static_cast<const int*>(hkAddByteOffset(subpart.m_materialBase, material *
                                                    subpart.m_materialStriding));
}
