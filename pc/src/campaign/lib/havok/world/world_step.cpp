// world_step.cpp -- hkWorld: the steps, and how islands come together
//
// The names in this file are invented; those of the library are marked in the headers.
#include "../hk_world.h"
#include "../collision_dispatcher.h"
#include "../hk_stack_array.h"
#include "../rigid_body.h"
#include "../sort.h"
#include "../timer_stream.h"
#include "broad_phase.h"
#include "simulation_island.h"
#include "world_listeners.h"

// The lock of a world as the number it is kept as: retail reads and writes it without turning it into a bool.
__forceinline char& getLock(hkBool& isLocked)
{
    return reinterpret_cast<char&>(isLocked);
}

// Does nothing in this build.
void hkCheckStep(); // 0x701fa0

// Puts the sorted agents of another island between those of this one. An agent that both have stays once.
static void mergeAgents(hkArray<hkAgentEntry>& agents, const hkArray<hkAgentEntry>& others)
{
    hkStackArray<hkAgentEntry> old(agents.getSize());
    old.setSize(agents.getSize());
    for (int i = 0; i < agents.getSize(); ++i) {
        old[i] = agents[i];
    }
    agents.setSize(agents.getSize() + others.getSize());
    int a = 0;
    int b = 0;
    int to = 0;
    int numSame = 0;
    while (a < old.getSize() && b < others.getSize()) {
        if (old[a].isBefore(others[b])) {
            agents[to] = old[a];
            ++a;
            ++to;
        } else if (old[a].isSame(others[b])) {
            hkCollisionAgent* agent = others[b].m_agent;
            hkContactManager* manager = agent->m_manager;
            agent->cleanup();
            manager->cleanup();
            ++b;
            ++numSame;
        } else {
            agents[to] = others[b];
            ++b;
            ++to;
        }
    }
    agents.setSize(old.getSize() - numSame + others.getSize());
    if (a == old.getSize()) {
        for (; b < others.getSize(); ++b, ++to) {
            agents[to] = others[b];
        }
    } else {
        for (; a < old.getSize(); ++a, ++to) {
            agents[to] = old[a];
        }
    }
}

// Moves everything of an island to another one and deletes it.
hkSimulationIsland* hkWorld::mergeIslands(hkSimulationIsland* island, hkSimulationIsland* other)
{
    if (island != other) {
        if (!island->isActive()) {
            activateIsland(island);
        }
        if (!other->isActive()) {
            activateIsland(other);
        }
        mergeAgents(island->m_agents, other->m_agents);
        {
            int to = island->m_entities.getSize();
            island->m_entities.setSize(to + other->m_entities.getSize());
            for (int i = 0; i < other->m_entities.getSize(); ++i, ++to) {
                island->m_entities[to] = other->m_entities[i];
                other->m_entities[i]->m_simulationIsland = island;
                other->m_entities[i]->m_indexInIsland = to;
            }
        }
        {
            int to = island->m_actions.getSize();
            island->m_actions.setSize(to + other->m_actions.getSize());
            for (int i = 0; i < other->m_actions.getSize(); ++i, ++to) {
                island->m_actions[to] = other->m_actions[i];
                other->m_actions[i]->m_simulationIsland = island;
            }
        }
        {
            int to = island->m_constraints.getSize();
            island->m_constraints.setSize(to + other->m_constraints.getSize());
            for (int i = 0; i < other->m_constraints.getSize(); ++i, ++to) {
                hkConstraint* constraint = other->m_constraints[i];
                island->m_constraints[to] = constraint;
                constraint->m_owner = island;
            }
        }
        island->m_maxSizeOfJacobians = hkMax(island->m_maxSizeOfJacobians, other->m_maxSizeOfJacobians);
        island->m_sizeOfJacobians += other->m_sizeOfJacobians;
        island->m_sizeOfSchemas += other->m_sizeOfSchemas;
        island->m_numSolverResults += other->m_numSolverResults;
        island->m_sizeOfSolverBodies += other->m_sizeOfSolverBodies;
        {
            int to = island->m_waitingPairs.getSize();
            island->m_waitingPairs.setSize(to + other->m_waitingPairs.getSize());
            for (int i = 0; i < other->m_waitingPairs.getSize(); ++i, ++to) {
                island->m_waitingPairs[to] = other->m_waitingPairs[i];
            }
        }
        m_activeIslands[other->m_index] = m_activeIslands[m_activeIslands.getSize() - 1];
        m_activeIslands[other->m_index]->m_index = other->m_index;
        m_activeIslands.popBack();
        island->m_needsSplitCheck = island->m_needsSplitCheck || other->m_needsSplitCheck;
        delete other;
    }
    return island;
}

// Pairs of two bodies come first, sorted by the island of the first body.
class hkIslandPairLess {
public:
    hkBool operator()(const hkBroadPhasePair& a, const hkBroadPhasePair& b) const
    {
        const hkCollidable* a1 = static_cast<const hkCollidable*>(a.m_a);
        const hkCollidable* a2 = static_cast<const hkCollidable*>(a.m_b);
        const hkCollidable* b1 = static_cast<const hkCollidable*>(b.m_a);
        const hkCollidable* b2 = static_cast<const hkCollidable*>(b.m_b);
        bool areBodiesA = a1->m_type == hkCollidable::TYPE_BODY && a2->m_type == hkCollidable::TYPE_BODY;
        bool areBodiesB = b1->m_type == hkCollidable::TYPE_BODY && b2->m_type == hkCollidable::TYPE_BODY;
        if (!areBodiesA) {
            return false;
        }
        if (!areBodiesB) {
            return true;
        }
        return static_cast<hkEntity*>(a1->m_owner)->m_simulationIsland->m_index
            < static_cast<hkEntity*>(b2->m_owner)->m_simulationIsland->m_index;
    }
};

// removeEntities sorts the pairs with this.
template void hkSiftDown(hkBroadPhasePair* elements, int index, int numElements, hkIslandPairLess less);

// The points where a body is closest to those around it.
void hkWorld::getClosestPoints(const hkCollidable* collidable, hkPointCollector& collector,
                               const hkCollisionInput* input) const
{
    HK_TIMER_LIST_BEGIN("hkWorld::getClosestPoints");
    if (input == 0) {
        input = m_collisionInput;
    }
    hkAabb aabb;
    collidable->m_shape->getAabb(collidable->m_motion->m_transform, input->m_tolerance, aabb);
    hkSmallArray<hkBroadPhasePair, 128> pairs;
    m_broadPhase->queryAabb(aabb, pairs);
    hkBroadPhasePair* pair = pairs.begin();
    int type = collidable->m_shape->getType();
    HK_TIMER_SPLIT("narrowphase");
    for (int i = pairs.getSize() - 1; i >= 0; --i) {
        const hkCollidable* other = static_cast<hkCollidable*>(pair->m_b);
        if (collidable != other && m_collisionFilter->isCollisionEnabled(*collidable, *other) && other->m_shape != 0) {
            int otherType = other->m_shape->getType();
            hkClosestPointFunction find = input->m_dispatcher->getClosestPointFunction(type, otherType);
            find(*collidable, *other, *input, collector);
        }
        ++pair;
    }
    HK_TIMER_LIST_END();
}

// Which of the bodies around it a body lies in.
void hkWorld::getPenetrations(const hkCollidable* collidable, hkPenetrationCollector& collector,
                              const hkCollisionInput* input) const
{
    HK_TIMER_LIST_BEGIN("hkWorld::getPenetrations");
    if (input == 0) {
        input = m_collisionInput;
    }
    hkAabb aabb;
    collidable->m_shape->getAabb(collidable->m_motion->m_transform, input->m_tolerance, aabb);
    hkSmallArray<hkBroadPhasePair, 128> pairs;
    m_broadPhase->queryAabb(aabb, pairs);
    hkBroadPhasePair* pair = pairs.begin();
    int type = collidable->m_shape->getType();
    HK_TIMER_SPLIT("narrowphase");
    for (int i = pairs.getSize() - 1; i >= 0; --i) {
        const hkCollidable* other = static_cast<hkCollidable*>(pair->m_b);
        if (collidable != other && m_collisionFilter->isCollisionEnabled(*collidable, *other) && other->m_shape != 0) {
            int otherType = other->m_shape->getType();
            hkPenetrationFunction find = input->m_dispatcher->getPenetrationFunction(type, otherType);
            find(*collidable, *other, *input, collector);
        }
        ++pair;
    }
    HK_TIMER_LIST_END();
}

// Puts a body that moves now back into the world, and its constraints and actions into its island.
void hkWorld::insertMovingEntity(hkEntity* entity, const hkArray<hkConstraint*>& constraints)
{
    int isLocked = getLock(m_isLocked);
    getLock(m_isLocked) = true;
    addEntityToIsland(entity);
    addEntityToBroadPhase(entity);
    getLock(m_isLocked) = isLocked;
    hkSimulationIsland* island = entity->m_simulationIsland;
    for (int i = 0; i < constraints.getSize(); ++i) {
        island->m_constraints.pushBack(constraints[i]);
        hkConstraintInfo info;
        constraints[i]->getInfo(info);
        island->addConstraintInfo(constraints[i], info);
        constraints[i]->m_owner = island;
    }
    {
        for (int i = 0; i < entity->m_constraints.getSize(); ++i) {
            if (entity->m_constraints[i]->getType() != 0xb) {
                hkConstraint* constraint = entity->m_constraints[i];
                hkEntity* bodyA = constraint->getBodyA();
                if (bodyA == entity && !constraint->getBodyB()->m_isFixed) {
                    addMergeRequest(entity, constraint->getBodyB());
                } else if (!bodyA->m_isFixed) {
                    addMergeRequest(entity, bodyA);
                }
            }
        }
    }
    hkStackArray<hkEntity*> bodies(16);
    hkArray<hkAction*>& fixedActions = m_fixedIsland->m_actions;
    {
        for (int i = 0; i < entity->m_actions.getSize(); ++i) {
            for (int j = 0; j < fixedActions.getSize(); ++j) {
                if (entity->m_actions[i] == fixedActions[j]) {
                    island->addAction(entity->m_actions[i]);
                    m_fixedIsland->removeAction(fixedActions[j]);
                    entity->m_actions[i]->m_simulationIsland = island;
                    break;
                }
            }
            entity->m_actions[i]->getBodies(bodies);
            for (int k = 0; k < bodies.getSize(); ++k) {
                hkEntity* body = bodies[k];
                if (!body->m_isFixed && body != entity) {
                    addMergeRequest(body, entity);
                }
            }
        }
    }
}

// Takes a body from the world that will not move any more. What holds only bodies that never move goes to the fixed
// island.
void hkWorld::removeMovingEntity(hkEntity* entity)
{
    hkSimulationIsland* island = entity->m_simulationIsland;
    for (int i = 0; i < island->m_constraints.getSize(); ++i) {
        if (island->m_constraints[i]->getType() != 0xb) {
            const hkConstraint* candidate = island->m_constraints[i];
            if ((candidate->getBodyA() == entity && candidate->getBodyB()->m_isFixed)
                || (candidate->getBodyB() == entity && candidate->getBodyA()->m_isFixed)) {
                hkConstraint* constraint = island->m_constraints[i];
                island->m_constraints.removeAtInOrder(i);
                hkConstraintInfo info;
                constraint->getInfo(info);
                island->removeConstraintInfo(constraint, info);
                m_fixedIsland->m_constraints.pushBack(constraint);
                m_fixedIsland->addConstraintInfo(constraint, info);
                constraint->m_owner = m_fixedIsland;
                --i;
            }
        }
    }
    hkStackArray<hkEntity*> bodies(16);
    for (int j = 0; j < entity->m_actions.getSize(); ++j) {
        entity->m_actions[j]->getBodies(bodies);
        bool isFixed = true;
        for (int k = 0; k < bodies.getSize(); ++k) {
            hkEntity* body = bodies[k];
            if (!body->m_isFixed && body != entity) {
                isFixed = false;
                break;
            }
        }
        if (isFixed) {
            m_fixedIsland->addAction(entity->m_actions[j]);
            island->removeAction(entity->m_actions[j]);
            entity->m_actions[j]->m_simulationIsland = m_fixedIsland;
        }
    }
    removeInsertedEntity(entity);
}

// Takes a body from the world that will move from now on. The caller keeps its constraints.
void hkWorld::removeFixedEntity(hkEntity* entity, hkArray<hkConstraint*>& constraints)
{
    hkArray<hkConstraint*>& fixedConstraints = m_fixedIsland->m_constraints;
    constraints.clear();
    for (int i = 0; i < fixedConstraints.getSize(); ++i) {
        if (fixedConstraints[i]->getBodyA() == entity || fixedConstraints[i]->getBodyB() == entity) {
            constraints.pushBack(fixedConstraints[i]);
            hkConstraintInfo info;
            fixedConstraints[i]->getInfo(info);
            m_fixedIsland->removeConstraintInfo(fixedConstraints[i], info);
            m_fixedIsland->m_constraints.removeAtInOrder(i);
            --i;
        }
    }
    removeInsertedEntity(entity);
}

// Drops the empty places in the lists of the bodies that asked for it.
__forceinline void hkWorld::compactRequested()
{
    for (int i = 0; i < m_entitiesToCompact.getSize(); ++i) {
        m_entitiesToCompact[i]->compactLists();
        m_entitiesToCompact[i]->removeReference();
    }
    m_entitiesToCompact.clear();
}

// The second half of a step: solves the constraints and moves the bodies.
void hkWorld::integrate(const hkStepInfo& stepInfo)
{
    HK_TIMER_LIST_BEGIN("Simulate");
    m_stepInput.m_stepInfo.m_deltaTime = stepInfo.m_deltaTime;
    m_stepInput.m_stepInfo.m_invDeltaTime = stepInfo.m_invDeltaTime;
    hkSolverInfo& solverInfo = m_stepInput.m_solverInfo;
    solverInfo.setStep(stepInfo.m_deltaTime, stepInfo.m_invDeltaTime);
    m_stepInput.m_solverTimes.setFrom(solverInfo);
    hkCheckStep();
    if (m_mergeRequests.getSize() > 0) {
        mergeRequestedIslands();
    }
    if (m_entitiesToDeactivate.getSize() != 0) {
        deactivateRequested();
    }
    m_entitiesToDeactivate.clear();
    m_isLocked = true;
    for (int i = m_activeIslands.getSize() - 1; i >= 0; --i) {
        hkSimulationIsland* island = m_activeIslands[i];
        if (unk_23d && island->isResting(stepInfo)) {
            deactivateIsland(island);
        } else {
            island->integrate(m_stepInput);
            island->m_mergesIslands = false;
        }
        if (unk_9c.getSize() != 0) {
            HK_TIMER_BEGIN("PostIntegrateCb");
            hkFireIslandIntegrated(this, island, stepInfo);
            HK_TIMER_END();
        }
    }
    if (m_wantsIslands) {
        splitIslands();
    }
    m_isLocked = false;
    if (m_entitiesToRemove.getSize() != 0) {
        removeRequestedEntities();
    }
    if (m_constraintsToRemove.getSize() != 0) {
        removeRequestedConstraints();
    }
    compactRequested();
    HK_TIMER_LIST_END();
    HK_TIMER_BEGIN("PostSimulateCb");
    hkFireStepEnded(this, stepInfo);
    HK_TIMER_END();
}

// A whole step: the collision detection and then the movement. The name is invented.
void hkWorld::step(const hkStepInfo& stepInfo)
{
    collide(stepInfo);
    integrate(stepInfo);
}
