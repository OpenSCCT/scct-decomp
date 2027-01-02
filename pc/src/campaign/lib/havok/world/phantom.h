// phantom.h -- hkPhantom, a thing in the world that meets bodies without touching them
//
// hkPhantom is a name in a timer text of the library ("TtPhantom::castRay"). The other names are invented.
#ifndef CAMPAIGN_LIB_HAVOK_WORLD_PHANTOM_H
#define CAMPAIGN_LIB_HAVOK_WORLD_PHANTOM_H

#include "../aabb.h"
#include "../collidable.h"
#include "../hk_serializable.h"

class hkWorld;

class hkPhantom : public hkSerializable {
public:
    static hkClass s_class; // 0x1131bcc0

    virtual int getType() const = 0;
    virtual void calcAabb(hkAabb& aabb) = 0;
    virtual void collidableAdded(hkCollidable* collidable, hkBool isUpdate) = 0;
    virtual void collidableRemoved(hkCollidable* collidable) = 0;
    // Comes between the two when the contacts are found again.
    virtual void unk_24() {} // 0x71ca60

    hkCollidable* getCollidable() { return &m_collidable; }

    hkWorld* m_world;
    hkCollidable m_collidable;
};

#endif // CAMPAIGN_LIB_HAVOK_WORLD_PHANTOM_H
