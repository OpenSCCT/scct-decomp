// spatial_deactivator.h -- the objects that let a body rest once it has stayed in one place for a while
//
// The names of the classes are in the library's class table. The names of the members are invented.
// VIEW: hkSpatialRigidBodyDeactivator with its construction record, to be joined with deactivator.h, whose place this
// header takes.
#ifndef CAMPAIGN_LIB_HAVOK_DEACTIVATOR_H
#define CAMPAIGN_LIB_HAVOK_DEACTIVATOR_H

#include "hk_math.h"
#include "hk_serializable.h"
#include <float.h>

class hkEntity;
class hkRigidBody;
class hkShape;

class hkEntityDeactivator : public hkSerializable {
public:
    HK_COUNTED_ALLOCATION(HK_USE_DEACTIVATOR)

    struct Cinfo {
        Cinfo(); // 0x56e4e0
    };

    virtual hkBool isResting(hkEntity* entity) = 0;
    virtual hkBool isRestingLong(hkEntity* entity) = 0;
};

class hkRigidBodyDeactivator : public hkEntityDeactivator {
public:
    enum Type { TYPE_FAKE = 1, TYPE_SPATIAL = 2 };

    virtual Type getType() const = 0;
    bool isOfType(int type) const { return getType() == type; }
};

// VIEW: part of hkVector4, to be joined with hk_math.h
struct hkVector4View : public hkVector4 {
    // The square of the length, with the fourth number.
    hkReal lengthSquared4() const
    {
        hkReal productX = x * x;
        hkReal productY = y * y;
        hkReal productZ = z * z;
        hkReal productW = w * w;
        return productX + productY + productZ + productW;
    }
};

// Never lets a body rest. One object serves all bodies.
class hkFakeRigidBodyDeactivator : public hkRigidBodyDeactivator {
public:
    virtual const hkClass* getClass() const;
    virtual hkBool isResting(hkEntity* entity);
    virtual hkBool isRestingLong(hkEntity* entity);
    virtual Type getType() const;
};

// How far a body may move and still count as resting. Invented names.
struct hkRestLimits {
    void setDefaults()
    {
        m_distance = 0.01f;
        m_turn = 0.005f;
        m_longDistance = 0.1f;
        m_longTurn = 0.2f;
    }

    hkReal m_distance;
    hkReal m_turn;
    hkReal m_longDistance;
    hkReal m_longTurn;
};

// Lets a body rest that has stayed in one place for a while.
class hkSpatialRigidBodyDeactivator : public hkRigidBodyDeactivator {
public:
    struct Cinfo : public hkEntityDeactivator::Cinfo {
        Cinfo()
        {
            m_radiusSquared = -1.0f;
            m_limits.setDefaults();
        }

        hkReal m_radiusSquared;
        hkRestLimits m_limits;
    };

    // A place where the body was.
    struct Sample {
        hkVector4 m_position;
        hkQuaternion m_rotation;
    };

    hkSpatialRigidBodyDeactivator(hkReal radiusSquared);
    hkSpatialRigidBodyDeactivator(hkRigidBody* body); // 0x56cef0
    hkSpatialRigidBodyDeactivator(const Cinfo& cinfo);

    virtual const hkClass* getClass() const;
    virtual hkBool isResting(hkEntity* entity);
    virtual hkBool isRestingLong(hkEntity* entity);
    virtual Type getType() const;

    void getCinfo(Cinfo& cinfo) const;
    void updateFromCinfo(const Cinfo& cinfo);
    void setDefaults();
    void forgetPlaces();
    // Measures the shape. Returns the square of its radius, or -1 without a shape.
    hkReal setShape(const hkShape* shape);

    hkReal m_radiusSquared;
    Sample m_sample;
    Sample m_longSample;
    hkReal m_distance;
    hkReal m_turn;
    hkReal m_longDistance;
    hkReal m_longTurn;
};

#endif // CAMPAIGN_LIB_HAVOK_DEACTIVATOR_H
