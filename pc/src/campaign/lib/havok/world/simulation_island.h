// simulation_island.h -- hkSimulationIsland, bodies that touch each other or are joined and so are solved together
//
// The names in this file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_WORLD_SIMULATION_ISLAND_H
#define CAMPAIGN_LIB_HAVOK_WORLD_SIMULATION_ISLAND_H

#include "../constraints/constraint.h"
#include "../hk_world.h"
#include "broad_phase.h"

class hkCollisionAgent;

enum { HK_USE_SIMULATION_ISLAND = 0x2d };

// Keeps count of the room that the solver needs for the constraints.
class hkConstraintOwner : public hkBaseObject {
public:
    hkConstraintOwner()
        : m_maxSizeOfJacobians(0), m_sizeOfJacobians(0), m_sizeOfSchemas(0), m_sizeOfSolverBodies(0),
          m_numSolverResults(0)
    {
    }
    virtual void removeConstraint(hkConstraint* constraint) {}
    virtual void addConstraintInfo(hkConstraint* constraint, const hkConstraintInfo& info);
    virtual void removeConstraintInfo(hkConstraint* constraint, const hkConstraintInfo& info);
    virtual void addSolverBody(int size);
    virtual void removeSolverBody(int size);

    int m_maxSizeOfJacobians;
    int m_sizeOfJacobians;
    int m_sizeOfSchemas;
    int m_sizeOfSolverBodies;
    int m_numSolverResults;
};

// Two bodies near each other and the agent that looks for their contacts.
struct hkAgentEntry : public hkBroadPhasePair {
    hkCollisionAgent* m_agent;
    // How far the bodies were apart in the last steps, from 0 on; below 0 it does not matter.
    int m_distanceLevel;
};

// Two bodies of an island that hold together.
struct hkIslandLink {
    int m_indexA;
    int m_indexB;
};

// Solves the constraints of an island and moves its bodies on.
void hkSolveConstraints(const hkStepInfo& stepInfo, const hkSolverInfo& solverInfo, const void* buffer,
                        const hkVector4& gravity, hkConstraintOwner& island, hkEntity* const* entities, int numEntities,
                        hkConstraint* const* constraints, int numConstraints); // 0x56d760

class hkSimulationIsland : public hkConstraintOwner, public hkBroadPhaseListener {
public:
    HK_COUNTED_ALLOCATION(HK_USE_SIMULATION_ISLAND)

    hkSimulationIsland(hkWorld* world); // 0x5652b0
    virtual ~hkSimulationIsland();      // 0x565370
    virtual void removeConstraint(hkConstraint* constraint); // 0x563e50
    virtual void pairAdded(hkBroadPhasePair& pair);          // 0x564e80
    virtual void pairRemoved(hkBroadPhasePair& pair);        // 0x563ee0

    void addEntity(hkEntity* entity);             // 0x564c00
    void removeEntity(hkEntity* entity);          // 0x563df0
    void addConstraint(hkConstraint* constraint); // 0x564c60
    void addAction(hkAction* action);             // 0x564cd0
    void removeAction(hkAction* action);          // 0x564860
    // Makes agents for the new pairs and drops those of the old ones.
    void updateAgents(hkBroadPhasePair* newPairs, int numNewPairs, hkBroadPhasePair* oldPairs,
                      int numOldPairs); // 0x565490

    // Moves the bodies on.
    void integrate(const hkStepInput& input); // 0x5648f0
    void applyActions(const hkStepInfo& stepInfo); // 0x5648c0
    // Whether the island may fall asleep.
    hkBool isResting(const hkStepInfo& stepInfo); // 0x564a00
    __forceinline void updatePairs(hkBroadPhase* broadPhase);
    // Finds the pairs, or the pairs and their contacts.
    void findPairs(hkBroadPhase* broadPhase, const hkCollisionInput& input); // 0x565650
    void collide(hkBroadPhase* broadPhase, const hkCollisionInput& input); // 0x565e50
    void findContacts(const hkCollisionInput& input);        // 0x565cf0
    void findContactsByLevel(const hkCollisionInput& input); // 0x565a20
    // Takes the agents of a body again through the collision filter.
    void updateFilter(hkEntity* entity, const hkCollisionInput& input); // 0x564190
    // Lists which bodies are joined, by their places in the island.
    void getLinks(hkArray<hkIslandLink>& links) const; // 0x566260
    void checkConsistency() const;                     // 0x5664a0
    void addWaitingPair(const hkBroadPhasePair& pair); // 0x564bc0

    void addOldPair(const hkBroadPhasePair& pair) { m_oldPairs.pushBack(pair); } // 0x555820
    hkBool isActive() const { return m_isActive; }

    hkWorld* m_world;
    int m_index;
    // Something was removed, so the island may fall apart.
    hkBool m_needsSplitCheck;
    hkBool m_isActive;
    short unk_2a;
    // How many times all bodies were found at rest.
    char m_numRests;
    short unk_2e;
    hkBool m_mergesIslands;
    // The time since the last looks for bodies at rest.
    hkReal m_restTime;
    hkReal m_longRestTime;
    hkSmallArray<hkEntity*, 1> m_entities;
    hkArray<hkAction*> m_actions;
    hkSmallArray<hkConstraint*, 1> m_constraints;
    hkArray<hkAgentEntry> m_agents;
    // Pairs that wait for the next step.
    hkArray<hkBroadPhasePair> m_waitingPairs;
    hkArray<hkBroadPhasePair> m_newPairs;
    hkArray<hkBroadPhasePair> m_oldPairs;
    hkCollisionInput* m_agentInput;
    // The sorted agents while pairs come and go: the next old one, the end, and the next new one.
    hkAgentEntry* m_oldAgent;
    hkAgentEntry* m_oldAgentEnd;
    hkAgentEntry* m_newAgent;
};

#endif // CAMPAIGN_LIB_HAVOK_WORLD_SIMULATION_ISLAND_H
