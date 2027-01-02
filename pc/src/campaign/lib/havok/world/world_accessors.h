// world_accessors.h -- short members of hkWorld, hkEntity and hkRigidBody that give or set a single thing
//
// The names in this file are invented. Retail has each of them as a function of its own that nobody calls, because
// every caller has it inline.
#ifndef CAMPAIGN_LIB_HAVOK_WORLD_WORLD_ACCESSORS_H
#define CAMPAIGN_LIB_HAVOK_WORLD_WORLD_ACCESSORS_H

#include "../rigid_body.h"
#include "simulation_island.h"

// VIEW: part of hkWorld, to be joined with hk_world.h
class hkWorldAccess : public hkWorld {
public:
    hkCollisionInput* getCollisionInput();
    hkBroadPhase* getBroadPhase();
    const hkArray<hkPhantom*>& getPhantoms() const;
    void setLastStepListener(hkStepListener* listener);
    hkCollidableFilter* getLevelFilter();
    void mergeIslandsIfRequested();
};

// VIEW: part of hkSimulationIsland, to be joined with simulation_island.h
class hkSimulationIslandAccess : public hkSimulationIsland {
public:
    const hkArray<hkEntity*>& getEntities() const;
};

// VIEW: part of hkMaterial, to be joined with rigid_body.h
class hkMaterialAccess : public hkMaterial {
public:
    hkReal getFriction() const;
    hkReal getRestitution() const;
};

// VIEW: part of hkEntity, to be joined with rigid_body.h
class hkEntityAccess : public hkEntity {
public:
    const hkArray<hkConstraint*>& getConstraints() const;
    const hkArray<hkAction*>& getActions() const;
    hkMaterial& getMaterial();
    const hkMaterial& getMaterial() const;
    void setQuality(const hkEntityCinfo& info);
};

// VIEW: part of hkMotion, to be joined with motion.h
class hkMotionAccess : public hkMotion {
public:
    hkReal getLinearDamping() const;
    hkReal getInverseMass() const;
};

// VIEW: part of hkRigidBody, to be joined with rigid_body.h
class hkRigidBodyAccess : public hkRigidBody {
public:
    void setMass(hkReal mass);
    void getInertiaLocal(hkMatrix3& inertia) const;
    void setInertiaLocal(const hkMatrix3& inertia);
    const hkVector4& getCenterOfMassLocal() const;
    hkReal getLinearDamping() const;
    hkReal getAngularDamping() const;
    void setLinearDamping(hkReal damping);
    void setAngularDamping(hkReal damping);
};

#endif // CAMPAIGN_LIB_HAVOK_WORLD_WORLD_ACCESSORS_H
