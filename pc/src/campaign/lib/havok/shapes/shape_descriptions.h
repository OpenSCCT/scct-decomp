// shape_descriptions.h -- the construction records of the shapes that the library can make from a file
//
// The names of the classes and of the members of the records are those of the library's class descriptions (0x1131b688
// to 0x1131b750).
//
// VIEW: parts of hkShape, hkConvexShape, hkBoxShape, hkConvexVerticesShape, hkCapsuleShape, hkSphereShape,
// hkTransformShape and hkListShape, to be joined with shapes.h
#ifndef CAMPAIGN_LIB_HAVOK_SHAPES_SHAPE_DESCRIPTIONS_H
#define CAMPAIGN_LIB_HAVOK_SHAPES_SHAPE_DESCRIPTIONS_H

#include "../cinfo_functions.h"
#include "../hk_math.h"

class hkShape : public hkSerializable {
public:
    struct Cinfo {
        Cinfo(); // 0x510d90

        int m_userData;
    };

    void updateFromCinfo(const Cinfo& cinfo); // 0x50f560

    int m_userData;
};

class hkSphereRepShape : public hkShape {
public:
    struct Cinfo : public hkShape::Cinfo {
        Cinfo(); // 0x5119f0
    };
};

class hkConvexShape : public hkSphereRepShape {
public:
    struct Cinfo : public hkSphereRepShape::Cinfo {
        Cinfo(); // 0x511a10

        hkReal m_radius;
    };

    hkReal m_radius;
};

class hkBoxShape : public hkConvexShape {
public:
    struct Cinfo : public hkConvexShape::Cinfo {
        Cinfo();

        hkVector4 m_halfExtents;
    };

    virtual const hkClass* getClass() const;
    void getCinfo(Cinfo& cinfo) const; // 0x5097b0

    static hkClass s_class; // 0x1131b688

    hkVector4 m_halfExtents;
};

class hkConvexVerticesShape : public hkConvexShape {
public:
    struct Cinfo : public hkConvexShape::Cinfo {
        Cinfo() {}

        hkArray<hkVector4> m_vertices;
        hkArray<hkVector4> m_planeEquations;
    };

    virtual const hkClass* getClass() const;
    void getCinfo(Cinfo& cinfo) const; // 0x50b0a0

    static hkClass s_class; // 0x1131b6b0
};

class hkCapsuleShape : public hkConvexShape {
public:
    struct Cinfo : public hkConvexShape::Cinfo {
        Cinfo();

        hkVector4 m_vertexA;
        hkVector4 m_vertexB;
    };

    virtual const hkClass* getClass() const;
    void getCinfo(Cinfo& cinfo) const;        // 0x50c120
    void updateFromCinfo(const Cinfo& cinfo); // 0x50c180

    static hkClass s_class; // 0x1131b6d8
};

class hkSphereShape : public hkConvexShape {
public:
    struct Cinfo : public hkConvexShape::Cinfo {
    };

    virtual const hkClass* getClass() const;
    void getCinfo(Cinfo& cinfo) const; // 0x50cba0

    static hkClass s_class; // 0x1131b700
};

class hkTransformShape : public hkShape {
public:
    HK_SIZED_ALLOCATION(hkTransformShape, HK_USE_SHAPE)

    struct Cinfo : public hkShape::Cinfo {
        Cinfo();

        hkShape* m_childShape;
        hkTransform m_transform;
    };

    hkTransformShape(const Cinfo& cinfo); // 0x50d610

    virtual const hkClass* getClass() const;
    void getCinfo(Cinfo& cinfo) const; // 0x50d160

    static hkClass s_class; // 0x1131b728

    const hkShape* m_childShape;
    hkTransform m_transform;
};

class hkShapeCollection : public hkShape {
public:
    struct Cinfo : public hkShape::Cinfo {
        Cinfo(); // 0x5119d0
    };
};

class hkListShape : public hkShapeCollection {
public:
    struct Cinfo : public hkShapeCollection::Cinfo {
        Cinfo() {}

        hkArray<hkShape*> m_childShapes;
        hkArray<unsigned int> m_childShapeFilterInfo;
    };

    virtual const hkClass* getClass() const;
    void getCinfo(Cinfo& cinfo) const;        // 0x50dc40
    void updateFromCinfo(const Cinfo& cinfo); // 0x50d8b0

    static hkClass s_class; // 0x1131b750
};

#endif // CAMPAIGN_LIB_HAVOK_SHAPES_SHAPE_DESCRIPTIONS_H
