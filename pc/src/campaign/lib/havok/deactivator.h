// deactivator.h -- the objects that find out when a body has come to rest
//
// The names of the classes are in the library's class table. The names of the members are invented.
#ifndef CAMPAIGN_LIB_HAVOK_DEACTIVATOR_H
#define CAMPAIGN_LIB_HAVOK_DEACTIVATOR_H

#include "hk_math.h"
#include "hk_serializable.h"

class hkEntity;
class hkRigidBody;
class hkShape;

class hkEntityDeactivator : public hkSerializable {
public:
    HK_COUNTED_ALLOCATION(HK_USE_DEACTIVATOR)

    virtual hkBool isResting(hkEntity* entity) = 0;
    virtual hkBool isRestingLong(hkEntity* entity) = 0;
};

class hkRigidBodyDeactivator : public hkEntityDeactivator {
public:
    enum Type { TYPE_FAKE = 1, TYPE_SPATIAL = 2 };

    virtual Type getType() const = 0;
    bool isOfType(int type) const { return getType() == type; }
};

// Never lets a body rest. One object serves all bodies.
class hkFakeRigidBodyDeactivator : public hkRigidBodyDeactivator {
public:
    virtual const hkClass* getClass() const;
    virtual hkBool isResting(hkEntity* entity);
    virtual hkBool isRestingLong(hkEntity* entity);
    virtual Type getType() const;

    static hkFakeRigidBodyDeactivator* getInstance() { return &s_instance; } // 0x559b30

    static hkFakeRigidBodyDeactivator s_instance; // 0x111cf448
};

// Lets a body rest that has stayed in one place for a while.
class hkSpatialRigidBodyDeactivator : public hkRigidBodyDeactivator {
public:
    // A place where the body was.
    struct Sample {
        hkVector4 m_position;
        hkQuaternion m_rotation;
    };

    hkSpatialRigidBodyDeactivator(hkRigidBody* body); // 0x56cef0

    virtual const hkClass* getClass() const;
    virtual hkBool isResting(hkEntity* entity);     // 0x56cb80
    virtual hkBool isRestingLong(hkEntity* entity); // 0x56cc90
    virtual Type getType() const;                   // 0x56ca70

    // Measures the shape. Returns the square of its radius, or -1 without a shape.
    hkReal setShape(const hkShape* shape); // 0x56cda0

    hkReal m_radiusSquared;
    Sample m_sample;
    Sample m_longSample;
    hkReal unk_50;
    hkReal unk_54;
    hkReal unk_58;
    hkReal unk_5c;
};

#endif // CAMPAIGN_LIB_HAVOK_DEACTIVATOR_H
