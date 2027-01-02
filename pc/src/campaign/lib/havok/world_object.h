// world_object.h -- hkWorldObject, what bodies and phantoms have in common
//
// hkWorldObject is a name in the library's class table. The names of the members are invented.
#ifndef CAMPAIGN_LIB_HAVOK_WORLD_OBJECT_H
#define CAMPAIGN_LIB_HAVOK_WORLD_OBJECT_H

#include "collidable.h"
#include "hk_serializable.h"

class hkWorld;

// A value that the game ties to an object under a number of its own.
struct hkProperty {
    hkProperty(int key, int value)
    {
        m_key = key;
        m_value = value;
    }

    int m_key;
    int m_value;
};

// What an object is made of.
class hkWorldObjectCinfo {
public:
    hkWorldObjectCinfo(); // 0x563530

    unsigned int m_collisionFilterInfo;
    hkShape* m_shape;
    // hkCollidable::TYPE_BODY or TYPE_PHANTOM.
    char m_type;
    hkArray<hkProperty> m_properties;
};

class hkWorldObject : public hkSerializable {
public:
    HK_COUNTED_ALLOCATION(HK_USE_WORLD_OBJECT)

    hkWorldObject(const hkWorldObjectCinfo& info); // 0x563480
    virtual ~hkWorldObject();                      // 0x5504c0
    virtual const hkClass* getClass() const { return &s_class; } // 0x5634f0

    void getCinfo(hkWorldObjectCinfo& info) const;          // 0x563320
    void updateFromCinfo(const hkWorldObjectCinfo& info);   // 0x5633b0
    void addProperty(int key, int value);                   // 0x563420

    // Works only for an object without a shape outside of the world.
    hkBool setShape(hkShape* shape) // 0x559d20
    {
        hkBool isFree = m_world == 0;
        if (shape && m_collidable.m_shape == 0 && isFree) {
            m_collidable.m_shape = shape;
            shape->addReference();
            return true;
        }
        return false;
    }

    hkCollidable* getCollidable() { return &m_collidable; }
    hkWorld* getWorld() const { return m_world; }

    static hkClass s_class;  // 0x1131bc20

    hkWorld* m_world;
    hkCollidable m_collidable;
    hkArray<hkProperty> m_properties;
};

#endif // CAMPAIGN_LIB_HAVOK_WORLD_OBJECT_H
