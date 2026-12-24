// hk_world.h -- the world that the bodies, constraints and actions of the library live in
//
// hkWorld is a name in the library's class table. The names of the functions are invented.
#ifndef CAMPAIGN_LIB_HAVOK_HK_WORLD_H
#define CAMPAIGN_LIB_HAVOK_HK_WORLD_H

#include "hk_math.h"
#include "hk_serializable.h"

class hkAabbPhantom;
class hkAction;
class hkCollisionFilter;
class hkConstraint;
class hkEntity;
class hkRigidBody;

class hkWorld : public hkSerializable {
public:
    hkCollisionFilter* getCollisionFilter() const { return m_collisionFilter; }
    void setCollisionFilter(hkCollisionFilter* filter, hkBool updateContacts); // 0x559340
    void setGravity(const hkVector4& gravity);                                // 0x550e10
    void addConstraint(hkConstraint* constraint);                             // 0x554cf0
    void addAction(hkAction* action);                                         // 0x5562b0
    hkEntity* addEntity(hkEntity* entity);                                    // 0x557a40
    void removeAction(hkAction* action);                                      // 0x550d80
    void addPhantom(hkAabbPhantom* phantom);                                  // 0x556380
    void removePhantom(hkAabbPhantom* phantom);                               // 0x556720
    // The body that never moves, for constraints and actions with only one body.
    hkRigidBody* getFixedRigidBody() const; // 0x550d70

    char unk_08[0xc8];
    hkCollisionFilter* m_collisionFilter;
    char unk_d4[0xc];
    hkVector4 m_gravity;
};

#endif // CAMPAIGN_LIB_HAVOK_HK_WORLD_H
