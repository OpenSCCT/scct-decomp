// hk_world.h -- the world that the bodies, constraints and actions of the library live in
//
// hkWorld is a name in the library's class table. The names of the functions are invented.
#ifndef CAMPAIGN_LIB_HAVOK_HK_WORLD_H
#define CAMPAIGN_LIB_HAVOK_HK_WORLD_H

#include "aabb.h"
#include "collision.h"
#include "hk_array.h"
#include "hk_math.h"
#include "hk_serializable.h"
#include "step_info.h"

class hkAction;
class hkActionListener;
class hkBroadPhase;
class hkBroadPhaseDispatcher;
class hkBroadPhaseListener;
class hkCollidable;
class hkCollisionFilter;
class hkConstraint;
class hkConstraintListener;
class hkContactListener;
class hkEntity;
class hkEntityListener;
class hkIslandActivationListener;
class hkPhantom;
class hkRigidBody;
class hkSimulationIsland;
class hkStepListener;
class hkWorldDeletionListener;
class hkWorldPhantomListener;

// How exact the solver works.
struct hkSolverInfo {
    // Cuts a step into the steps of the solver.
    void setStep(const hkReal& deltaTime, const hkReal& invDeltaTime)
    {
        m_deltaTime = deltaTime * m_invNumSteps;
        m_invDeltaTime = m_numSteps * invDeltaTime;
    }

    hkReal unk_00;
    hkReal m_tau;
    hkReal m_damping;
    hkReal m_halfTau;
    // The time of one of the steps into which a step is cut.
    hkReal m_deltaTime;
    hkReal m_invDeltaTime;
    hkReal unk_18;
    int m_numSteps;
    hkReal m_invNumSteps;
    int unk_24[3];
};
// The times once more, for the solver itself.
struct hkSolverTimes {
    // The part that stays the same from step to step.
    void setAccuracy(const hkSolverInfo& info)
    {
        m_invNumSteps = info.m_invNumSteps;
        unk_18 = info.unk_18;
    }
    void setFrom(const hkSolverInfo& info)
    {
        m_deltaTime = info.m_deltaTime;
        m_invDeltaTime = info.m_invDeltaTime;
        m_fullDeltaTime = info.m_numSteps * info.m_deltaTime;
        m_fullInvDeltaTime = info.m_invNumSteps * info.m_invDeltaTime;
    }

    int unk_00[2];
    hkReal m_deltaTime;
    hkReal m_invDeltaTime;
    hkReal m_fullDeltaTime;
    hkReal m_fullInvDeltaTime;
    hkReal unk_18;
    hkReal m_invNumSteps;
    int unk_20[24];
};

// What the parts of a step work with.
class hkStepInput : public hkCollisionInput {
public:
    hkStepInfo m_stepInfo;
    hkSolverInfo m_solverInfo;
    hkSolverTimes m_solverTimes;
};

// How a world is made. The names of the members are invented.
class hkWorldCinfo {
public:
    hkWorldCinfo(); // 0x55afa0

    hkVector4 m_gravity;
    // Whether each body starts with an island of its own.
    hkBool m_wantsIslands;
    int m_maxBroadPhasePairs;
    hkAabb m_broadPhaseAabb;
    hkReal unk_40;
    hkReal m_tau;
    hkReal m_damping;
    int m_numSteps;
    hkBool m_usesDistanceLevels;
    hkBool unk_51;
    hkReal m_firstLevelDistance;
    // The distance between two levels as a part of the first one.
    hkReal m_levelDistanceFactor;
    hkReal unk_5c;
    hkReal m_tolerance;
    // These become the settings of the collision detection.
    hkBool m_skipFarPairs;
    hkReal m_pointTolerance;
    hkReal m_maxSlide;
    hkReal m_weldTolerance;
    hkReal m_maxWeldCosine;
    hkBool unk_78;
    hkReal m_castTolerance;
    int m_maxCastSteps;
    hkBool unk_84;
    hkReal m_restPeriod;
    hkReal m_longRestPeriod;
};

// Two bodies whose islands are to become one.
struct hkEntityPair {
    hkEntity* m_a;
    hkEntity* m_b;
};

// Hears of two numbers that a step reports. What they are is not known.
class hkIntegrationListener {
public:
    virtual ~hkIntegrationListener() {}
    virtual void unk_04(int a, int b) {}
};

// Says for which pairs the distance levels hold.
class hkCollidableFilter : public hkCountedObject {
public:
    virtual hkBool isEnabled(const hkCollidable& a, const hkCollidable& b) = 0;
};

class hkFirstContactListener;

enum { HK_USE_WORLD = 0x2a };

class hkWorld : public hkSerializable {
public:
    HK_COUNTED_ALLOCATION(HK_USE_WORLD)

    // The version of the headers that the library was built with.
    enum { VERSION = 0x4f4c };

    // Says so when the program was built with the headers of another version.
    hkWorld(const hkWorldCinfo& info, unsigned int version = VERSION); // 0x558ca0
    virtual ~hkWorld(); // 0x559490
    virtual const hkClass* getClass() const { return &s_class; } // 0x55af90
    // Adds a body, a phantom, a constraint, an action or a collision filter.
    virtual void addObject(hkSerializable* object); // 0x5593d0

    hkCollisionFilter* getCollisionFilter() const { return m_collisionFilter; }
    void setCollisionFilter(hkCollisionFilter* filter, hkBool updateContacts); // 0x559340
    void setGravity(const hkVector4& gravity);                                // 0x550e10
    hkConstraint* addConstraint(hkConstraint* constraint);                    // 0x554cf0
    hkBool removeConstraint(hkConstraint* constraint);                        // 0x553c10
    hkAction* addAction(hkAction* action);                                    // 0x5562b0
    void removeAction(hkAction* action);                                      // 0x550d80
    hkEntity* addEntity(hkEntity* entity);                                    // 0x557a40
    void addEntities(const hkArray<hkEntity*>& entities);                     // 0x555d00
    hkBool removeEntity(hkEntity* entity);                                    // 0x558030
    hkPhantom* addPhantom(hkPhantom* phantom);                                // 0x556380
    void addPhantoms(const hkArray<hkPhantom*>& phantoms);                    // 0x556480
    void removePhantom(hkPhantom* phantom);                                   // 0x556720
    void removePhantoms(const hkArray<hkPhantom*>& phantoms);                 // 0x556810
    // The body that never moves, for constraints and actions with only one body.
    hkRigidBody* getFixedRigidBody() const; // 0x550d70
    hkStepListener* getLastStepListener() const; // 0x550e50
    void addWorldDeletionListener(hkWorldDeletionListener* listener);    // 0x553fa0
    void removeWorldDeletionListener(hkWorldDeletionListener* listener); // 0x552910

    // Gives a body to an island, or takes it from there.
    void addEntityToIsland(hkEntity* entity);      // 0x553b10
    void removeEntityFromIsland(hkEntity* entity); // 0x5561e0
    // Gives a body to the broad phase, or takes it from there.
    void addEntityToBroadPhase(hkEntity* entity);      // 0x555b50
    void removeEntityFromBroadPhase(hkEntity* entity); // 0x556060
    // Takes the body from the broad phase and puts it back, so that all its contacts are found again.
    void updateEntityContacts(hkEntity* entity, hkBool isUnused = true); // 0x557a10
    void updatePhantomContacts(hkPhantom* phantom, hkBool isMoved); // 0x5558a0
    void updateAllContacts();                          // 0x557f40
    // Another shape or motion, for which the body has to be put in again (0x557ab0, 0x557af0).
    hkEntity* insertEntity(hkEntity* entity);
    void insertEntityAgain(hkEntity* entity);

    void activateIsland(hkSimulationIsland* island);   // 0x554140
    void deactivateIsland(hkSimulationIsland* island); // 0x5540d0
    void requestIslandMerge(hkEntity* a, hkEntity* b); // 0x554a60
    hkSimulationIsland* mergeIslands(hkSimulationIsland* a, hkSimulationIsland* b); // 0x5573f0
    void mergeRequestedIslands();                      // 0x557ee0
    void requestDeactivation(hkEntity* entity);        // 0x554090
    void deactivateRequested();                        // 0x554280
    void requestCompaction(hkEntity* entity);          // 0x5541c0
    void removeRequestedConstraints();                 // 0x554210
    void removeRequestedEntities();                    // 0x558740
    // Drops the empty places in the lists of the bodies that asked for it (0x554280 has it too).
    void compactRequested();
    void removeEntities(const hkArray<hkEntity*>& entities); // 0x5584a0
    // Makes islands of the parts of an island that no longer touch each other.
    void splitIslands(); // 0x556a80

    // Takes a body that never moves from the world, and puts it back after it became one that moves. Its constraints
    // wait in a list in between.
    void removeFixedEntity(hkEntity* entity, hkArray<hkConstraint*>& constraints);       // 0x5583b0
    void insertMovingEntity(hkEntity* entity, const hkArray<hkConstraint*>& constraints); // 0x557b30
    // Takes a body that moves from the world, to become one that never moves.
    void removeMovingEntity(hkEntity* entity); // 0x558170

    // What a body meets at its place.
    void getClosestPoints(const hkCollidable* collidable, hkPointCollector& collector,
                          const hkCollisionInput* input = 0) const; // 0x557660
    void getPenetrations(const hkCollidable* collidable, hkPenetrationCollector& collector,
                         const hkCollisionInput* input = 0) const; // 0x557810

    // Takes a body from the broad phase and its island, or remembers to do it, and tells nobody.
    hkBool removeInsertedEntity(hkEntity* entity); // 0x5580e0

    void step(const hkStepInfo& stepInfo); // 0x5599f0
    // The two halves of a step.
    void collide(const hkStepInfo& stepInfo);   // 0x5587b0
    void integrate(const hkStepInfo& stepInfo); // 0x5589f0

    void registerContactManagers(); // 0x553a40

    // Pairs of bodies that were far apart get less work.
    void enableDistanceLevels(hkBool isEnabled); // 0x553fe0

    int getNextUid() { return m_nextUid++; }
    // The same as requestIslandMerge, for the places that have it inline.
    __forceinline void addMergeRequest(hkEntity* a, hkEntity* b)
    {
        m_mergeRequests.setSize(m_mergeRequests.getSize() + 1);
        m_mergeRequests[m_mergeRequests.getSize() - 1].m_a = a;
        m_mergeRequests[m_mergeRequests.getSize() - 1].m_b = b;
    }
    // While the world is locked, removals wait until it is unlocked. Returns the state before.
    int setLocked(char isLocked) // 0x567670
    {
        int old = m_isLocked;
        m_isLocked = isLocked;
        return old;
    }
    __forceinline hkSimulationIsland* createIsland();

    static hkClass s_class; // 0x1131b950

    hkArray<hkSimulationIsland*> m_activeIslands;
    hkArray<hkSimulationIsland*> m_inactiveIslands;
    hkArray<hkEntityPair> m_mergeRequests;
    hkSimulationIsland* m_fixedIsland;
    // How often the islands look for bodies at rest.
    hkReal m_restPeriod;
    hkReal m_longRestPeriod;
    hkRigidBody* m_fixedRigidBody;
    hkArray<hkActionListener*> m_actionListeners;
    hkArray<hkEntityListener*> m_entityListeners;
    hkArray<hkWorldPhantomListener*> m_phantomListeners;
    hkArray<hkConstraintListener*> m_constraintListeners;
    hkArray<hkWorldDeletionListener*> m_deletionListeners;
    hkArray<hkIslandActivationListener*> m_islandActivationListeners;
    hkArray<hkStepListener*> m_stepEndListeners;
    hkArray<hkStepListener*> m_collisionEndListeners;
    hkArray<hkIntegrationListener*> unk_9c;
    hkArray<hkIntegrationListener*> unk_a8;
    hkArray<hkContactListener*> m_contactListeners;
    // Comes after all other listeners.
    hkStepListener* m_lastStepListener;
    hkBroadPhase* m_broadPhase;
    hkCollisionDispatcher* m_collisionDispatcher;
    hkCollisionInput* m_collisionInput;
    hkCollisionFilter* m_collisionFilter;
    char unk_d4[0xc];
    hkVector4 m_gravity;
    hkArray<hkEntity*> m_entitiesToRemove;
    hkArray<hkConstraint*> m_constraintsToRemove;
    hkArray<hkEntity*> m_entitiesToDeactivate;
    hkArray<hkEntity*> m_entitiesToCompact;
    hkArray<hkPhantom*> m_phantoms;
    hkBool m_isLocked;
    hkBool unk_12d;
    int m_nextUid;
    int m_nextFixedUid;
    hkBroadPhaseDispatcher* m_broadPhaseDispatcher;
    hkBroadPhaseListener* m_phantomBroadPhaseListener;
    hkStepInput m_stepInput;
    hkAabb m_broadPhaseAabb;
    hkReal unk_230;
    // How many pairs the broad phase finds at most in one go.
    int m_maxBroadPhasePairs;
    // The same for a single island.
    int m_maxIslandPairs;
    // Whether each body starts with an island of its own.
    hkBool m_wantsIslands;
    hkBool unk_23d;
    hkBool m_usesDistanceLevels;
    hkBool unk_23f;
    hkBool unk_240;
    // The distance of the first level and between two levels.
    hkReal m_firstLevelDistance;
    hkReal m_levelDistance;
    hkReal unk_24c;
    hkCollidableFilter* m_levelFilter;
    hkFirstContactListener* m_firstContactListener;
};

#endif // CAMPAIGN_LIB_HAVOK_HK_WORLD_H
