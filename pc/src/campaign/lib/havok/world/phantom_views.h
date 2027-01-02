// phantom_views.h -- hkPhantom and hkAabbPhantom, things in the world that meet bodies without
// touching them
//
// hkWorldObject, hkPhantom and hkAabbPhantom are names in the library's class table.
// "TtPhantom::castRay" is a timer text in retail. The other names are invented.
#ifndef CAMPAIGN_LIB_HAVOK_WORLD_PHANTOM_VIEWS_H
#define CAMPAIGN_LIB_HAVOK_WORLD_PHANTOM_VIEWS_H

#include "broad_phase.h"
#include "../hk_world.h"

enum { HK_USE_PHANTOM = 0x2c };

// VIEW: part of hkProperty, to be joined with world_object.h
// A value that the game ties to an object under a number of its own.
struct hkProperty {
    int m_key;
    int m_value;
};

// VIEW: part of hkWorldObjectCinfo, to be joined with world_object.h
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

// VIEW: part of hkCollisionBody, to be joined with collision.h: its constructor for a shape of its
// own
struct hkShapeCollisionBody : public hkCollisionBody {
    hkShapeCollisionBody(const hkShape* shape)
    {
        m_shape = shape;
        m_motion = 0;
        m_parent = 0;
        m_shapeKey = -1;
    }
};

// VIEW: part of hkBroadPhaseHandle, to be joined with collidable.h: its constructor
struct hkTypedBroadPhaseHandle : public hkBroadPhaseHandle {
    hkTypedBroadPhaseHandle(int type)
    {
        m_id = 0;
        m_type = type;
        m_uid = 0;
        m_collisionFilterInfo = 0;
    }
};

// VIEW: hkCollidable with constructors in its two bases, to be joined with collidable.h
struct hkOwnedCollidable : public hkShapeCollisionBody, public hkTypedBroadPhaseHandle {
    hkOwnedCollidable(const hkShape* shape, int type) : hkShapeCollisionBody(shape),
        hkTypedBroadPhaseHandle(type)
    {
        m_owner = 0;
    }

    void* m_owner;
};

// VIEW: part of hkWorldObject, to be joined with world_object.h
// What bodies and phantoms have in common.
class hkWorldObject : public hkSerializable {
public:
    hkWorldObject(const hkWorldObjectCinfo& info); // 0x563480
    hkWorldObject(const hkShape* shape, int type);
    virtual ~hkWorldObject(); // 0x5504c0
    virtual const hkClass* getClass() const;

    void getCinfo(hkWorldObjectCinfo& info) const;        // 0x563320
    void updateFromCinfo(const hkWorldObjectCinfo& info); // 0x5633b0

    hkWorld* m_world;
    hkOwnedCollidable m_collidable;
    hkArray<hkProperty> m_properties;
};

class hkPhantom;

// What a phantom tells its listeners about something that comes near.
struct hkPhantomAddedEvent {
    const hkPhantom* m_phantom;
    const hkCollidable* m_collidable;
    hkBool m_wasInside;
    // A listener sets it to keep the thing out of the phantom.
    int m_isRejected;
};

// And about something that goes away.
struct hkPhantomRemovedEvent {
    const hkPhantom* m_phantom;
    const hkCollidable* m_collidable;
    hkBool m_wasInside;
};

// Hears of what meets a phantom. The table of hkVehicleChassisListener (0x11151560) shows two
// functions.
class hkPhantomOverlapListener {
public:
    virtual void collidableAdded(hkPhantomAddedEvent& event) = 0;
    virtual void collidableRemoved(const hkPhantomRemovedEvent& event) = 0;
};

// Hears of what becomes of the phantom itself.
class hkPhantomListener {
public:
    virtual void phantomDeleted(hkPhantom* phantom) = 0;
    virtual void unk_04(hkPhantom* phantom) = 0;
    virtual void unk_08(hkPhantom* phantom) = 0;
};

// VIEW: part of hkPhantom, to be joined with world/phantom.h
class hkPhantom : public hkWorldObject {
public:
    HK_COUNTED_ALLOCATION(HK_USE_PHANTOM)

    hkPhantom(const hkWorldObjectCinfo& info);
    hkPhantom(const hkShape* shape, int type);
    virtual ~hkPhantom(); // 0x71cfb0
    virtual const hkClass* getClass() const;

    virtual int getType() const = 0;
    virtual void calcAabb(hkAabb& aabb) = 0;
    virtual void collidableAdded(hkCollidable* collidable, hkBool isUpdate) = 0;
    virtual void collidableRemoved(hkCollidable* collidable) = 0;
    // Comes between the two when the contacts are found again.
    virtual void unk_24() {} // 0x71ca60

    // Tells the listeners that the phantom goes away, or something else that is not known.
    void firePhantomDeleted();
    void fireUnk04();
    void fireUnk08();
    void removeListener(hkPhantomListener* listener);
    void removeOverlapListener(hkPhantomOverlapListener* listener);
    // Tells the broad phase about the new box and everybody about the pairs that come from it.
    void updateBroadPhase(const hkAabb& aabb); // 0x71d020

    // Both tell the listeners. The first one returns whether the thing has to stay outside.
    int fireCollidableAdded(hkCollidable* collidable, hkBool wasInside);
    void fireCollidableRemoved(hkCollidable* collidable, hkBool wasInside);

    hkArray<hkPhantomOverlapListener*> m_overlapListeners;
    hkArray<hkPhantomListener*> m_listeners;
};

// VIEW: part of hkRayCastInput, to be joined with aabb_phantom.h
struct hkRayCastInput {
    hkVector4 m_from;
    hkVector4 m_to;
    hkBool m_usesFilter;
    unsigned int m_collisionFilterInfo;
};

// VIEW: part of hkRayCastOutput, to be joined with aabb_phantom.h
struct hkRayCastOutput {
    hkVector4 m_normal;
    int m_shapeKey;
    hkReal m_hitFraction;
    int unk_18[2];
    const hkCollidable* m_collidable;
};

// The same ray for a single shape.
struct hkShapeRayCastInput {
    hkVector4 m_from;
    hkVector4 m_to;
    unsigned int m_collisionFilterInfo;
    const hkRayShapeCollectionFilter* m_filter;
};

// VIEW: part of hkAabbPhantom, to be joined with aabb_phantom.h
// A box in the world that knows what is inside and casts rays at it. The table is at 0x11170a50.
class hkAabbPhantom : public hkPhantom {
public:
    struct Cinfo : public hkWorldObjectCinfo {
        Cinfo(); // 0x71d180

        hkAabb m_aabb;
    };

    hkAabbPhantom(const Cinfo& cinfo);
    virtual ~hkAabbPhantom();
    virtual const hkClass* getClass() const;
    virtual int getType() const;
    virtual void calcAabb(hkAabb& aabb);
    virtual void collidableAdded(hkCollidable* collidable, hkBool isUpdate);
    virtual void collidableRemoved(hkCollidable* collidable);

    void getCinfo(Cinfo& cinfo) const;
    void updateFromCinfo(const Cinfo& cinfo);
    void setAabb(const hkAabb& aabb);
    // The nearest hit, or every hit.
    void castRay(const hkRayCastInput& input, hkRayCastOutput& output) const;
    void castRay(const hkRayCastInput& input, void* collector) const;

    hkAabb m_aabb;
    hkArray<hkCollidable*> m_overlappingCollidables;
};

#endif // CAMPAIGN_LIB_HAVOK_WORLD_PHANTOM_VIEWS_H
