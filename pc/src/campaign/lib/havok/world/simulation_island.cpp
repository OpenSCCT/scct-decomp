// simulation_island.cpp -- hkSimulationIsland, bodies that are solved together, and the pairs of them that are near
//
// "BroadPhase", "NarrowPhase" and "Integrate" are timer texts of the library. The names of the functions are invented.
#include "simulation_island.h"
#include "../collision_dispatcher.h"
#include "../hk_stack_array.h"
#include "../rigid_body.h"

// More constraints need more room in the solver.
void hkConstraintOwner::addConstraintInfo(hkConstraint* constraint, const hkConstraintInfo& info)
{
    m_maxSizeOfJacobians = hkMax(m_maxSizeOfJacobians, info.m_maxSizeOfJacobians);
    m_maxSizeOfJacobians = hkMax(m_maxSizeOfJacobians, info.m_sizeOfJacobians);
    m_sizeOfJacobians += info.m_sizeOfJacobians;
    m_sizeOfSchemas += info.m_sizeOfSchemas;
    m_numSolverResults += info.m_numSolverResults;
}

void hkConstraintOwner::removeConstraintInfo(hkConstraint* constraint, const hkConstraintInfo& info)
{
    m_sizeOfJacobians -= info.m_sizeOfJacobians;
    m_sizeOfSchemas -= info.m_sizeOfSchemas;
    m_numSolverResults -= info.m_numSolverResults;
}

void hkConstraintOwner::addSolverBody(int size)
{
    m_sizeOfSolverBodies += size;
}

void hkConstraintOwner::removeSolverBody(int size)
{
    m_sizeOfSolverBodies -= size;
}

// Forgets the agent of a pair and its contacts.
static __forceinline void removeAgent(hkCollisionAgent* agent)
{
    if (agent != 0) {
        hkContactManager* manager = agent->m_manager;
        agent->cleanup();
        manager->cleanup();
    }
}

static __forceinline hkEntity* getEntity(hkBroadPhaseHandle* handle)
{
    return static_cast<hkEntity*>(static_cast<hkCollidable*>(handle)->m_owner);
}

// The pair is no longer near: its agent is not copied to the new list.
void hkSimulationIsland::pairRemoved(hkBroadPhasePair& pair)
{
    m_needsSplitCheck = true;
    hkAgentEntry* entry = m_oldAgent;
    while (entry < m_oldAgentEnd && entry->isBefore(pair)) {
        ++entry;
    }
    if (entry != m_oldAgentEnd && entry->isSame(pair)) {
        while (m_oldAgent < entry) {
            *m_newAgent++ = *m_oldAgent++;
        }
        if (m_oldAgent->m_agent != 0) {
            hkContactManager* manager = m_oldAgent->m_agent->m_manager;
            m_oldAgent->m_agent->cleanup();
            manager->cleanup();
        }
        ++m_oldAgent;
        return;
    }

    hkArray<hkBroadPhasePair>& pairsA = getEntity(pair.m_a)->m_simulationIsland->m_waitingPairs;
    for (int j = 0; j < pairsA.getSize(); ++j) {
        if (pairsA[j].isSame(pair)) {
            pairsA.removeAt(j);
            return;
        }
    }
    hkArray<hkBroadPhasePair>& pairsB = getEntity(pair.m_b)->m_simulationIsland->m_waitingPairs;
    for (int k = 0; k < pairsB.getSize(); ++k) {
        if (pairsB[k].isSame(pair)) {
            pairsB.removeAt(k);
            return;
        }
    }
    hkSimulationIsland* island = getEntity(pair.m_a)->m_simulationIsland;
    if (island == this) {
        island = getEntity(pair.m_b)->m_simulationIsland;
    }
    hkArray<hkAgentEntry>& agents = island->m_agents;
    for (int i = 0; i < agents.getSize(); ++i) {
        if (agents[i].isSame(pair)) {
            removeAgent(agents[i].m_agent);
            agents.removeAtInOrder(i);
            return;
        }
    }
}

// Takes the agents of a body again through the collision filter.
void hkSimulationIsland::updateFilter(hkEntity* entity, const hkCollisionInput& input)
{
    for (int i = 0; i < m_agents.getSize(); ++i) {
        hkAgentEntry& entry = m_agents[i];
        if (entry.m_agent != 0
            && (entry.m_a->getCollidable().m_owner == entity
                || entry.m_b->getCollidable().m_owner == entity)) {
            m_agents[i].m_agent->updateFilter(m_agents[i].m_a->getCollidable(),
                                              m_agents[i].m_b->getCollidable(), input);
        }
    }
}

// The actions push the bodies.
void hkSimulationIsland::applyActions(const hkStepInfo& stepInfo)
{
    hkAction** action = m_actions.begin();
    hkAction** end = m_actions.end();
    for (; action != end; ++action) {
        (*action)->applyAction(stepInfo);
    }
}

// Moves the bodies on: at once when nothing joins them, else with the solver.
void hkSimulationIsland::integrate(const hkStepInput& input)
{
    applyActions(input.m_stepInfo);
    if (m_constraints.getSize() == 0) {
        HK_TIMER_BEGIN("Integrate");
        for (int i = m_entities.getSize() - 1; i >= 0; --i) {
            hkMotion* motion = m_entities[i]->m_motion;
            motion->applyGravity(input.m_stepInfo, m_world->m_gravity);
            motion->step(input.m_stepInfo);
        }
        HK_TIMER_END();
    } else {
        hkSolveConstraints(input.m_stepInfo, input.m_solverInfo, &input.m_solverTimes, m_world->m_gravity, *this,
                           m_entities.begin(), m_entities.getSize(), m_constraints.begin(), m_constraints.getSize());
    }
}

// Whether the island may fall asleep: all bodies were at rest six times, or once for long.
hkBool hkSimulationIsland::isResting(const hkStepInfo& stepInfo)
{
    m_restTime += stepInfo.m_deltaTime;
    hkReal longRestTime = m_longRestTime + stepInfo.m_deltaTime;
    m_longRestTime = longRestTime;
    bool isTime = m_restTime > m_world->m_restPeriod;
    bool isLongTime = longRestTime > m_world->m_longRestPeriod;
    if (isTime) {
        m_restTime -= m_world->m_restPeriod;
        bool allRest = true;
        for (int i = 0; i < m_entities.getSize(); ++i) {
            if (m_entities[i]->m_deactivator == 0 || !m_entities[i]->m_deactivator->isResting(m_entities[i])) {
                allRest = false;
            }
        }
        if (allRest) {
            if (m_numRests < 5) {
                ++m_numRests;
                return false;
            }
            m_numRests = 0;
            return true;
        }
    } else if (isLongTime) {
        m_longRestTime = longRestTime - m_world->m_longRestPeriod;
        bool allRest = true;
        for (int i = 0; i < m_entities.getSize(); ++i) {
            if (m_entities[i]->m_deactivator == 0 || !m_entities[i]->m_deactivator->isRestingLong(m_entities[i])) {
                allRest = false;
            }
        }
        if (allRest) {
            return true;
        }
    }
    return false;
}

// Keeps a pair for the next step.
void hkSimulationIsland::addWaitingPair(const hkBroadPhasePair& pair)
{
    m_waitingPairs.pushBack(pair);
}

void hkSimulationIsland::addAction(hkAction* action)
{
    m_actions.pushBack(action);
    action->m_simulationIsland = this;
}

// Makes the agent for a new pair, in its place in the new list.
void hkSimulationIsland::pairAdded(hkBroadPhasePair& pair)
{
    while (m_oldAgent < m_oldAgentEnd && m_oldAgent->isBefore(pair)) {
        *m_newAgent++ = *m_oldAgent++;
    }
    if (m_agents.getSize() != 0 && m_oldAgent != m_oldAgentEnd && m_oldAgent->isSame(pair)) {
        return;
    }

    hkAgentEntry* entry = m_newAgent;
    hkCollidable* bodyA = static_cast<hkCollidable*>(pair.m_a);
    hkCollidable* bodyB = static_cast<hkCollidable*>(pair.m_b);
    entry->m_a = bodyA;
    entry->m_b = bodyB;
    hkEntity* entityA = static_cast<hkEntity*>(bodyA->m_owner);
    hkEntity* entityB = static_cast<hkEntity*>(bodyB->m_owner);
    if (entityA->m_simulationIsland != entityB->m_simulationIsland) {
        hkSimulationIsland* island;
        if (entityA->m_simulationIsland == this) {
            island = entityB->m_simulationIsland;
        } else {
            island = entityA->m_simulationIsland;
        }
        if (island->m_index != -1 && !island->m_isActive) {
            m_world->activateIsland(island);
        }
        if (!island->m_mergesIslands) {
            island->addWaitingPair(pair);
            return;
        }
        if (!entityA->m_isFixed && !entityB->m_isFixed) {
            m_world->requestIslandMerge(entityA, entityB);
        }
    }

    hkContactManager* manager =
        m_agentInput->m_dispatcher->m_contactManagerFactories[entityA->m_material.m_quality][entityB->m_material.m_quality]->create(
            *bodyA, *bodyB, *m_agentInput);
    entry->m_agent = m_agentInput->m_dispatcher->createAgent(*bodyA, *bodyB, *m_agentInput, manager);
    if (entry->m_agent != 0 && entry->m_agent->m_manager != 0) {
        hkEntity* a = static_cast<hkEntity*>(bodyA->m_owner);
        hkEntity* b = static_cast<hkEntity*>(bodyB->m_owner);
        if ((a->m_motion->getType() == hkMotion::TYPE_KEYFRAMED || a->m_isFixed)
            && (b->m_motion->getType() == hkMotion::TYPE_KEYFRAMED || b->m_isFixed)) {
            entry->m_distanceLevel = -1;
        } else {
            entry->m_distanceLevel = m_world->m_levelFilter->isEnabled(*bodyA, *bodyB) ? 0 : -1;
        }
    } else {
        entry->m_agent = 0;
        manager->cleanup();
    }
    ++m_newAgent;
}

hkSimulationIsland::hkSimulationIsland(hkWorld* world)
    : m_world(world), m_needsSplitCheck(false), m_isActive(true), m_numRests(0), m_mergesIslands(true), m_restTime(0.0f),
      m_longRestTime(0.0f)
{
}

hkSimulationIsland::~hkSimulationIsland()
{
}

// Makes agents for the new pairs and drops those of the old ones.
void hkSimulationIsland::updateAgents(hkBroadPhasePair* newPairs, int numNewPairs, hkBroadPhasePair* oldPairs,
                                      int numOldPairs)
{
    if (numNewPairs == 0 && numOldPairs == 0) {
        return;
    }
    hkBroadPhaseDispatcher::sortPairs(newPairs, numNewPairs);
    hkBroadPhaseDispatcher::sortPairs(oldPairs, numOldPairs);

    hkStackArray<hkAgentEntry> agents(m_agents.getSize() + numNewPairs);
    m_oldAgent = m_agents.begin();
    m_oldAgentEnd = m_agents.end();
    m_newAgent = agents.begin();
    m_agentInput = m_world->m_collisionInput;
    m_world->m_broadPhaseDispatcher->setListener(this, hkCollidable::TYPE_BODY, hkCollidable::TYPE_BODY);
    m_world->m_broadPhaseDispatcher->dispatchPairs(newPairs, numNewPairs, oldPairs, numOldPairs,
                                                   m_world->m_collisionFilter);
    m_world->m_broadPhaseDispatcher->clearListener(hkCollidable::TYPE_BODY, hkCollidable::TYPE_BODY);
    while (m_oldAgent < m_oldAgentEnd) {
        *m_newAgent++ = *m_oldAgent++;
    }
    agents.m_size = m_newAgent - agents.begin();
    m_agents = agents;
}

// Finds all contacts.
void hkSimulationIsland::findContacts(const hkCollisionInput& input)
{
    HK_TIMER_BEGIN("NarrowPhase");
    {
        hkStackArray<hkProcessPoint> points(64);
        __declspec(align(16)) hkProcessResult result;
        result.m_points = &points;
        hkAgentEntry* entry = m_agents.begin();
        for (int i = m_agents.getSize() - 1; i >= 0; --i) {
            if (entry->m_agent != 0) {
                result.m_points->clear();
                hkCollidable& bodyA = entry->m_a->getCollidable();
                hkCollidable& bodyB = entry->m_b->getCollidable();
                entry->m_agent->processCollision(bodyA, bodyB, input, result);
                if (result.m_points->getSize() != 0) {
                    entry->m_agent->m_manager->processContact(bodyA, bodyB, input, result);
                }
            }
            ++entry;
        }
    }
    HK_TIMER_END();
}

// Works through everything that belongs to the island. What it finds was for a check that is not in this program.
void hkSimulationIsland::checkConsistency() const
{
    {
        for (int i = 0; i < m_actions.getSize(); ++i) {
            hkArray<hkEntity*> bodies;
            m_actions[i]->getBodies(bodies);
        }
    }
    hkConstraintOwner sum;
    {
        for (int i = 0; i < m_constraints.getSize(); ++i) {
            hkConstraintInfo info;
            m_constraints[i]->getInfo(info);
            sum.addConstraintInfo(m_constraints[i], info);
        }
    }
    int sizeOfSolverBodies = 0;
    {
        for (int i = 0; i < m_entities.getSize(); ++i) {
            sizeOfSolverBodies += m_entities[i]->m_motion->getSizeOfSolverBody();
        }
    }
    hkSmallArray<hkIslandLink, 256> links;
    getLinks(links);
}
