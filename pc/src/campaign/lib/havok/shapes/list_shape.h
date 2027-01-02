// list_shape.h -- hkListShape, some shapes as one
#ifndef SCCT_HAVOK_LIST_SHAPE_H
#define SCCT_HAVOK_LIST_SHAPE_H

#include "solid_shapes.h"

// Some shapes as one; each has a number that the collision filter reads. The names of the functions are invented.
// VIEW: part of hkListShape, to be joined with shapes.h
class hkListShape : public hkShapeCollection {
public:
    // What a list shape is made from.
    struct Cinfo : hkShapeCollection::Cinfo {
        const hkShape** m_shapes;
        int m_numShapes;
        int m_unk_0c;
        unsigned int* m_collisionFilterInfos;
        int m_numCollisionFilterInfos;
    };
    // One of the shapes.
    struct Child {
        const hkShape* m_shape;
        unsigned int m_collisionFilterInfo;
    };

    hkListShape(const hkShape* const* shapes, int numShapes); // 0x50dd90
    explicit hkListShape(const Cinfo& cinfo);                 // 0x50ddd0
    virtual ~hkListShape();                                   // 0x50de40

    virtual void getAabb(const hkTransform& transform, hkReal tolerance, hkAabb& aabb) const; // 0x50d8f0
    virtual hkShapeKey getNextKey(hkShapeKey key) const;                                      // 0x50da30

    void updateFromCinfo(const Cinfo& cinfo);                                                        // 0x50d8b0
    void setCollisionFilterInfo(hkShapeKey key, unsigned int filterInfo);                            // 0x50da70
    void setShapes(const hkShape* const* shapes, int numShapes, const unsigned int* filterInfos);    // 0x50dce0

    hkInlineArray<Child, 4> m_children; // 0x0c
};

#endif
