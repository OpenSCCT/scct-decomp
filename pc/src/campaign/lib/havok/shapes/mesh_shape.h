// mesh_shape.h -- hkMeshShape, the triangles of a mesh that lies in the caller's memory, and its
// faster form
//
// The class names and the members of the construction record come from the library's class
// descriptions (0x1131b514, 0x1131b654). The members of Subpart take the names of the record's
// arrays. The names of functions are invented.
#ifndef CAMPAIGN_LIB_HAVOK_SHAPES_MESH_SHAPE_H
#define CAMPAIGN_LIB_HAVOK_SHAPES_MESH_SHAPE_H

#include "shape_views.h"

class hkMeshShape : public hkShapeCollection {
public:
    HK_SIZED_ALLOCATION(hkMeshShape, HK_USE_SHAPE)

    enum IndexStridingType { INDICES_INVALID, INDICES_INT16, INDICES_INT32, INDICES_MAX_ID };

    struct Cinfo : public hkShapeCollection::Cinfo {
        Cinfo();
        ~Cinfo();

        hkReal m_radius;
        hkVector4 m_scaling;
        int m_numBitsForSubpartIndex;
        hkArray<const hkReal*> m_vertexBaseArray;
        hkArray<int> m_vertexStridingArray;
        hkArray<int> m_numVerticesArray;
        hkArray<const void*> m_index32BaseArray;
        hkArray<unsigned char> m_stridingTypeArray;
        hkArray<int> m_indexStridingArray;
        hkArray<int> m_numTrianglesArray;
        hkArray<const unsigned char*> m_materialIndexBaseArray;
        hkArray<int> m_materialIndexStridingArray;
        hkArray<const void*> m_materialBaseArray;
        hkArray<int> m_materialStridingArray;
        hkArray<int> m_numMaterialsArray;
    };

    // One set of triangles with its own vertices.
    struct Subpart {
        Subpart()
        {
            m_materialIndexStriding = 0;
            m_materialStriding = 0;
            m_numMaterials = 1;
            m_materialBase = 0;
            m_materialIndexBase = 0;
        }

        // A subpart without materials gets one that is 0.
        __forceinline void completeMaterials()
        {
            if (m_materialIndexBase == 0) {
                m_numMaterials = 1;
                m_materialBase = &hkZeroVector;
                m_materialIndexBase = reinterpret_cast<const unsigned char*>(&hkZeroVector);
            }
        }

        __forceinline const hkReal* getVertex(int index) const
        {
            return static_cast<const hkReal*>(hkAddByteOffset(m_vertexBase, index *
                m_vertexStriding));
        }

        const hkReal* m_vertexBase;
        int m_vertexStriding;
        int m_numVertices;
        const void* m_indexBase;
        char m_stridingType;
        int m_indexStriding;
        int m_numTriangles;
        const unsigned char* m_materialIndexBase;
        int m_materialIndexStriding;
        const void* m_materialBase;
        int m_materialStriding;
        int m_numMaterials;
    };

    hkMeshShape(int numBitsForSubpartIndex);
    hkMeshShape(const Cinfo& cinfo);

    void getCinfo(Cinfo& cinfo) const;
    void setScaling(const hkVector4& scaling);
    void addSubpart(const Subpart& subpart);

    virtual const hkClass* getClass() const;
    virtual int getType() const;
    virtual void getAabb(const hkTransform& transform, hkReal tolerance, hkAabb& aabb) const;
    virtual hkShapeKey getFirstKey() const;
    virtual hkShapeKey getNextKey(hkShapeKey key) const;
    virtual const hkShape* getChildShape(hkShapeKey key, hkShapeBuffer& buffer) const;
    // The material of a triangle stands in for the filter information.
    virtual int getFilterInfo(hkShapeKey key) const;

    // A key has the number of the subpart in its upper bits and that of the triangle below.
    int getSubpartIndex(hkShapeKey key) const { return key >> (32 - m_numBitsForSubpartIndex); }
    int getTriangleIndex(hkShapeKey key) const { return key &
        (0xffffffff >> m_numBitsForSubpartIndex); }

    hkVector4 m_scaling;
    hkReal m_radius;
    int m_numBitsForSubpartIndex;
    hkElementsInside<Subpart, 1> m_subparts;
};

// A mesh of one subpart with 16-bit indices and vertices of four numbers.
class hkFastMeshShape : public hkMeshShape {
public:
    struct Cinfo : public hkMeshShape::Cinfo {
        Cinfo(); // 0x6fe360
    };

    hkFastMeshShape(const Cinfo& cinfo); // 0x701410

    virtual const hkClass* getClass() const;
    virtual const hkShape* getChildShape(hkShapeKey key, hkShapeBuffer& buffer) const;
};

// 0x1131b514, 0x1131b654: the descriptions of the classes.
extern const hkClass hkMeshShapeClass;
extern const hkClass hkFastMeshShapeClass;

#endif // CAMPAIGN_LIB_HAVOK_SHAPES_MESH_SHAPE_H
