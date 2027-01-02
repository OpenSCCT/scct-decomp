// world.cpp -- hkWorld: what is put into the world and taken from it
//
// The names in this file are invented; those of the library are marked in the headers.
#include "../hk_world.h"
#include "../hk_stack_array.h"
#include "../rigid_body.h"
#include "broad_phase.h"
#include "phantom.h"
#include "simulation_island.h"
#include "world_listeners.h"

// The lock of a world as the number it is kept as: retail reads and writes it without turning it into a bool.
__forceinline char& getLock(hkBool& isLocked)
{
    return reinterpret_cast<char&>(isLocked);
}

enum { HK_USE_WORLD_PART = 4 };

// Collects the islands to which the pairs of a body that never moves belong. The pairs wait in the islands.
class hkIslandCollector : public hkBroadPhaseListener {
public:
    hkIslandCollector(hkCollidable* fixed); // 0x555690
    virtual void pairAdded(hkBroadPhasePair& pair);
    virtual void pairRemoved(hkBroadPhasePair& pair);

    hkCollidable* m_fixed;
    hkSmallArray<hkSimulationIsland*, 4> m_islands;
};

// Gives a body to an island: the fixed one, one of its own or the first active one.
void hkWorld::addEntityToIsland(hkEntity* entity)
{
    entity->m_world = this;
    if (entity->isFixed()) {
        m_fixedIsland->addEntity(entity);
    } else if (m_wantsIslands) {
        hkSimulationIsland* island = new hkSimulationIsland(this);
        island->m_index = m_activeIslands.getSize();
        island->addEntity(entity);
        m_activeIslands.pushBack(island);
    } else {
        if (m_activeIslands.getSize() == 0) {
            createIsland();
        }
        m_activeIslands[0]->addEntity(entity);
    }
}

// Makes an active island without bodies.
__forceinline hkSimulationIsland* hkWorld::createIsland()
{
    hkSimulationIsland* island = new hkSimulationIsland(this);
    island->m_index = m_activeIslands.getSize();
    m_activeIslands.pushBack(island);
    return island;
}

// Switches on that pairs far apart get less work.
void hkWorld::enableDistanceLevels(hkBool isEnabled)
{
    if (!m_usesDistanceLevels) {
        m_usesDistanceLevels = true;
        unk_23f = isEnabled;
        m_firstContactListener = new hkFirstContactListener;
        if (unk_23f) {
            m_contactListeners.pushBack(m_firstContactListener);
            unk_240 = true;
        } else {
            unk_240 = false;
        }
    }
}

// Remembers to let the island of a body fall asleep.
void hkWorld::requestDeactivation(hkEntity* entity)
{
    m_entitiesToDeactivate.pushBack(entity);
    entity->addReference();
}

// Moves an island to the sleeping ones.
void hkWorld::deactivateIsland(hkSimulationIsland* island)
{
    m_inactiveIslands.pushBack(island);
    m_activeIslands[island->m_index] = m_activeIslands[m_activeIslands.getSize() - 1];
    m_activeIslands[island->m_index]->m_index = island->m_index;
    m_activeIslands.popBack();
    island->m_index = m_inactiveIslands.getSize() - 1;
    hkBool& isActive = island->m_isActive;
    isActive = false;
    hkFireIslandDeactivated(this, island);
}

// Moves an island to the active ones.
void hkWorld::activateIsland(hkSimulationIsland* island)
{
    m_activeIslands.pushBack(island);
    m_inactiveIslands[island->m_index] = m_inactiveIslands[m_inactiveIslands.getSize() - 1];
    m_inactiveIslands[island->m_index]->m_index = island->m_index;
    m_inactiveIslands.popBack();
    island->m_index = m_activeIslands.getSize() - 1;
    hkBool& isActive = island->m_isActive;
    isActive = true;
    island->m_restTime = 0.0f;
    island->m_longRestTime = 0.0f;
    hkFireIslandActivated(this, island);
    island->m_mergesIslands = false;
}

// Remembers to drop the empty places in the lists of a body.
void hkWorld::requestCompaction(hkEntity* entity)
{
    entity->addReference();
    m_entitiesToCompact.pushBack(entity);
}

// Removes the constraints whose turn had to wait.
void hkWorld::removeRequestedConstraints()
{
    for (int i = 0; i < m_constraintsToRemove.getSize(); ++i) {
        hkConstraint* constraint = m_constraintsToRemove[i];
        if (constraint->getBodyA()->m_simulationIsland != 0) {
            removeConstraint(constraint);
        }
        m_constraintsToRemove[i]->removeReference();
    }
    m_constraintsToRemove.clear();
}

// Remembers that two islands are to become one.
void hkWorld::requestIslandMerge(hkEntity* a, hkEntity* b)
{
    m_mergeRequests.setSize(m_mergeRequests.getSize() + 1);
    m_mergeRequests[m_mergeRequests.getSize() - 1].m_a = a;
    m_mergeRequests[m_mergeRequests.getSize() - 1].m_b = b;
}

// Drops the empty places of a list and keeps the order.
template<class T> static __forceinline void removeNulls(hkArray<T*>& list)
{
    int size = list.getSize();
    int from = 0;
    while (from < size && list[from] != 0) {
        ++from;
    }
    int to = from;
    for (++from; from < size; ++from) {
        if (list[from] != 0) {
            list[to++] = list[from];
        }
    }
    list.setSize(to);
}

// Drops the empty places of the constraints.
void hkEntity::compactConstraints()
{
    removeNulls(m_constraints);
}

// Drops the empty places of the actions.
void hkEntity::compactActions()
{
    removeNulls(m_actions);
}

// Drops the empty places of the listeners, constraints and actions.
void hkEntity::compactLists()
{
    removeNulls(m_entityListeners);
    compactConstraints();
    compactActions();
}

// Starts without islands.
hkIslandCollector::hkIslandCollector(hkCollidable* fixed)
{
    m_fixed = fixed;
}

// Leaves a pair that parted with the island of the body that moves.
void hkIslandCollector::pairRemoved(hkBroadPhasePair& pair)
{
    hkBroadPhaseHandle* fixed = m_fixed;
    hkBroadPhaseHandle* other = pair.m_a;
    if (other == fixed) {
        other = pair.m_b;
    }
    hkEntity* entity = static_cast<hkEntity*>(static_cast<hkCollidable*>(other)->m_owner);
    if (!entity->m_isFixed) {
        hkSimulationIsland* island = entity->m_simulationIsland;
        island->addOldPair(pair);
        if (m_islands.indexOf(island) == -1) {
            m_islands.pushBack(island);
        }
    }
}

// Finds again what a phantom meets, after its shape or the collision filter changed.
void hkWorld::updatePhantomContacts(hkPhantom* phantom, hkBool isMoved)
{
    hkStackArray<hkBroadPhasePair> pairs(m_maxBroadPhasePairs);
    hkAabb aabb;
    phantom->calcAabb(aabb);
    m_broadPhase->queryAabb(aabb, pairs);
    hkArray<hkCollidable*> accepted;
    hkArray<hkCollidable*> rejected;
    for (int i = 0; i < pairs.getSize(); ++i) {
        hkCollidable* own = phantom->getCollidable();
        if (pairs[i].m_b != own) {
            if (m_collisionFilter->isCollisionEnabled(*own, *static_cast<hkCollidable*>(pairs[i].m_b))) {
                accepted.pushBack(static_cast<hkCollidable*>(pairs[i].m_b));
            } else {
                rejected.pushBack(static_cast<hkCollidable*>(pairs[i].m_b));
            }
        }
    }
    if (rejected.getSize() != 0) {
        for (int j = 0; j < rejected.getSize(); ++j) {
            phantom->collidableRemoved(rejected[j]);
            if (rejected[j]->m_type == hkCollidable::TYPE_PHANTOM) {
                static_cast<hkPhantom*>(rejected[j]->m_owner)->collidableRemoved(phantom->getCollidable());
            }
        }
    }
    if (isMoved) {
        phantom->unk_24();
    }
    if (accepted.getSize() != 0) {
        for (int k = 0; k < accepted.getSize(); ++k) {
            phantom->collidableAdded(accepted[k], true);
            if (accepted[k]->m_type == hkCollidable::TYPE_PHANTOM) {
                static_cast<hkPhantom*>(accepted[k]->m_owner)->collidableAdded(phantom->getCollidable(), true);
            }
        }
    }
}

// Gives a body to the broad phase and the pairs that come from it to the islands.
void hkWorld::addEntityToBroadPhase(hkEntity* entity)
{
    if (entity->getCollidable()->m_shape != 0) {
        hkStackArray<hkBroadPhasePair> pairs(m_maxBroadPhasePairs);
        hkAabb aabb;
        hkCollidable* collidable = entity->getCollidable();
        collidable->m_shape->getAabb(collidable->m_motion->m_transform, m_collisionInput->m_tolerance * 0.5f, aabb);
        m_broadPhase->addObject(collidable, aabb, pairs);
        if (pairs.getSize() > 0) {
            if (entity->isFixed()) {
                hkIslandCollector collector(entity->getCollidable());
                m_broadPhaseDispatcher->setListener(&collector, hkCollidable::TYPE_BODY, hkCollidable::TYPE_BODY);
                m_broadPhaseDispatcher->dispatchPairs(pairs.begin(), pairs.getSize(), 0, 0, m_collisionFilter);
                m_broadPhaseDispatcher->clearListener(hkCollidable::TYPE_BODY, hkCollidable::TYPE_BODY);
                for (int i = 0; i < collector.m_islands.getSize(); ++i) {
                    hkSimulationIsland* island = collector.m_islands[i];
                    island->updateAgents(island->m_newPairs.begin(), island->m_newPairs.getSize(), 0, 0);
                    island->m_newPairs.setSize(0);
                }
            } else {
                entity->m_simulationIsland->updateAgents(pairs.begin(), pairs.getSize(), 0, 0);
            }
        }
    }
}

// Takes a body from the broad phase and its pairs from the islands.
void hkWorld::removeEntityFromBroadPhase(hkEntity* entity)
{
    hkStackArray<hkBroadPhasePair> pairs(m_maxBroadPhasePairs);
    hkCollidable* collidable = entity->getCollidable();
    if (collidable->m_shape != 0) {
        m_broadPhase->removeObject(collidable, pairs);
        if (pairs.getSize() > 0) {
            if (entity->isFixed()) {
                hkIslandCollector collector(entity->getCollidable());
                m_broadPhaseDispatcher->setListener(&collector, hkCollidable::TYPE_BODY, hkCollidable::TYPE_BODY);
                m_broadPhaseDispatcher->dispatchPairs(0, 0, pairs.begin(), pairs.getSize(), m_collisionFilter);
                m_broadPhaseDispatcher->clearListener(hkCollidable::TYPE_BODY, hkCollidable::TYPE_BODY);
                for (int i = 0; i < collector.m_islands.getSize(); ++i) {
                    hkSimulationIsland* island = collector.m_islands[i];
                    hkArray<hkBroadPhasePair>& islandPairs = island->m_oldPairs;
                    island->updateAgents(0, 0, islandPairs.begin(), islandPairs.getSize());
                    islandPairs.setSize(0);
                }
            } else {
                entity->m_simulationIsland->updateAgents(0, 0, pairs.begin(), pairs.getSize());
            }
        }
    }
}

// Takes a body from its island. An empty island goes away.
void hkWorld::removeEntityFromIsland(hkEntity* entity)
{
    hkSimulationIsland* island = entity->m_simulationIsland;
    entity->m_world = 0;
    island->removeEntity(entity);
    if (island->m_index != -1 && island->m_entities.getSize() == 0) {
        if (!island->isActive()) {
            m_inactiveIslands[island->m_index] = m_inactiveIslands[m_inactiveIslands.getSize() - 1];
            m_inactiveIslands[island->m_index]->m_index = island->m_index;
            m_inactiveIslands.popBack();
        } else {
            m_activeIslands[island->m_index] = m_activeIslands[m_activeIslands.getSize() - 1];
            m_activeIslands[island->m_index]->m_index = island->m_index;
            m_activeIslands.popBack();
        }
        delete island;
    }
    for (int i = 0; i < m_entitiesToCompact.getSize(); ++i) {
        m_entitiesToCompact[i]->compactLists();
        m_entitiesToCompact[i]->removeReference();
    }
    m_entitiesToCompact.clear();
}

// Puts an action into the island of its bodies. Bodies of different islands come together.
hkAction* hkWorld::addAction(hkAction* action)
{
    action->addReference();
    hkEntity* first = 0;
    hkSmallArray<hkEntity*, 4> bodies;
    action->getBodies(bodies);
    action->m_world = this;
    for (int i = 0; i < bodies.getSize(); ++i) {
        hkEntity* body = bodies[i];
        hkSimulationIsland* island = body->m_simulationIsland;
        if (island->m_index != -1) {
            if (first == 0) {
                first = body;
                island->addAction(action);
                if (!island->isActive()) {
                    activateIsland(island);
                }
            } else if (first->m_simulationIsland != island) {
                requestIslandMerge(first, body);
            }
        }
    }
    hkFireActionAdded(this, action);
    return action;
}

// Puts a phantom into the world and tells it what it meets.
hkPhantom* hkWorld::addPhantom(hkPhantom* phantom)
{
    phantom->m_world = this;
    hkStackArray<hkBroadPhasePair> pairs(m_maxBroadPhasePairs);
    {
        hkAabb aabb;
        phantom->calcAabb(aabb);
        m_broadPhase->addObject(phantom->getCollidable(), aabb, pairs);
    }
    phantom->getCollidable()->m_uid = getNextUid();
    if (pairs.getSize() != 0) {
        hkBroadPhaseDispatcher::sortPairs(pairs.begin(), pairs.getSize());
        m_broadPhaseDispatcher->dispatchPairs(pairs.begin(), pairs.getSize(), 0, 0, m_collisionFilter);
    }
    phantom->addReference();
    m_phantoms.pushBack(phantom);
    hkFirePhantomAdded(this, phantom);
    return phantom;
}

// Puts many phantoms into the world at once.
void hkWorld::addPhantoms(const hkArray<hkPhantom*>& phantoms)
{
    hkArray<hkBroadPhaseHandle*> handles;
    hkArray<hkAabb> aabbs;
    aabbs.setSize(phantoms.getSize());
    handles.setSize(phantoms.getSize());
    for (int i = 0; i < phantoms.getSize(); ++i) {
        hkPhantom* phantom = phantoms[i];
        handles[i] = phantom->getCollidable();
        phantom->calcAabb(aabbs[i]);
        hkCollidable& collidable = *phantom->getCollidable();
        collidable.m_uid = getNextUid();
        phantom->addReference();
        phantom->m_world = this;
        m_phantoms.pushBack(phantom);
        hkFirePhantomAdded(this, phantom);
    }
    hkStackArray<hkBroadPhasePair> pairs(m_maxBroadPhasePairs);
    m_broadPhase->addObjects(handles, aabbs, pairs);
    if (pairs.getSize() != 0) {
        hkBroadPhaseDispatcher::sortPairs(pairs.begin(), pairs.getSize());
        m_broadPhaseDispatcher->dispatchPairs(pairs.begin(), pairs.getSize(), 0, 0, m_collisionFilter);
    }
}

// Takes a phantom from the world.
void hkWorld::removePhantom(hkPhantom* phantom)
{
    hkStackArray<hkBroadPhasePair> pairs(m_maxBroadPhasePairs);
    m_broadPhase->removeObject(phantom->getCollidable(), pairs);
    if (pairs.getSize() != 0) {
        hkBroadPhaseDispatcher::sortPairs(pairs.begin(), pairs.getSize());
        m_broadPhaseDispatcher->dispatchPairs(0, 0, pairs.begin(), pairs.getSize(), m_collisionFilter);
    }
    hkFirePhantomRemoved(this, phantom);
    phantom->m_world = 0;
    phantom->removeReference();
    m_phantoms.removeAt(m_phantoms.indexOf(phantom));
}

// Takes many phantoms from the world at once.
void hkWorld::removePhantoms(const hkArray<hkPhantom*>& phantoms)
{
    hkArray<hkBroadPhaseHandle*> handles;
    handles.reserveDoubling(phantoms.getSize());
    int numPhantoms = phantoms.getSize();
    for (int i = 0; i < numPhantoms; ++i) {
        hkPhantom* phantom = phantoms[i];
        handles.pushBack(phantom->getCollidable());
        hkFirePhantomRemoved(this, phantom);
    }
    hkStackArray<hkBroadPhasePair> pairs(m_maxBroadPhasePairs);
    m_broadPhase->removeObjects(handles, pairs);
    for (int j = 0; j < numPhantoms; ++j) {
        hkPhantom* phantom = phantoms[j];
        phantom->m_world = 0;
        phantom->removeReference();
        m_phantoms.removeAt(m_phantoms.indexOf(phantom));
    }
    if (pairs.getSize() != 0) {
        hkBroadPhaseDispatcher::sortPairs(pairs.begin(), pairs.getSize());
        m_broadPhaseDispatcher->dispatchPairs(0, 0, pairs.begin(), pairs.getSize(), m_collisionFilter);
    }
}

// Takes an action from the world.
void hkWorld::removeAction(hkAction* action)
{
    hkFireActionRemoved(this, action);
    action->m_simulationIsland->removeAction(action);
    action->m_world = 0;
    action->removeReference();
}

// Finds all contacts of a body again.
void hkWorld::updateEntityContacts(hkEntity* entity, hkBool isUnused)
{
    removeEntityFromBroadPhase(entity);
    addEntityToBroadPhase(entity);
    entity->m_simulationIsland->m_needsSplitCheck = true;
}

// Puts a body into an island and the broad phase.
hkEntity* hkWorld::insertEntity(hkEntity* entity)
{
    int isLocked = getLock(m_isLocked);
    getLock(m_isLocked) = true;
    addEntityToIsland(entity);
    addEntityToBroadPhase(entity);
    getLock(m_isLocked) = isLocked;
    return entity;
}

// Puts a body back after its shape or motion changed.
void hkWorld::insertEntityAgain(hkEntity* entity)
{
    int isLocked = getLock(m_isLocked);
    getLock(m_isLocked) = true;
    addEntityToIsland(entity);
    addEntityToBroadPhase(entity);
    getLock(m_isLocked) = isLocked;
}

// Makes one island of each two that belong together.
void hkWorld::mergeRequestedIslands()
{
    for (int i = 0; i < m_mergeRequests.getSize(); ++i) {
        hkSimulationIsland* a = m_mergeRequests[i].m_a->m_simulationIsland;
        hkSimulationIsland* b = m_mergeRequests[i].m_b->m_simulationIsland;
        if (a != b) {
            mergeIslands(a, b);
        }
    }
    m_mergeRequests.clear();
}

// Finds all contacts in the world again.
void hkWorld::updateAllContacts()
{
    for (int i = 0; i < m_activeIslands.getSize(); ++i) {
        hkSimulationIsland* island = m_activeIslands[i];
        hkArray<hkEntity*>& entities = island->m_entities;
        for (int j = 0; j < entities.getSize(); ++j) {
            updateEntityContacts(entities[j]);
        }
    }
    {
        for (int i = 0; i < m_inactiveIslands.getSize(); ++i) {
            hkSimulationIsland* island = m_inactiveIslands[i];
            hkArray<hkEntity*>& entities = island->m_entities;
            for (int j = 0; j < entities.getSize(); ++j) {
                updateEntityContacts(entities[j]);
            }
        }
    }
    {
        for (int i = 0; i < m_phantoms.getSize(); ++i) {
            updatePhantomContacts(m_phantoms[i], true);
        }
    }
}

// Takes a body from the world, or remembers to do it. True when it is gone.
hkBool hkWorld::removeEntity(hkEntity* entity)
{
    if (getLock(m_isLocked) == true) {
        m_entitiesToRemove.pushBack(entity);
        entity->addReference();
        return false;
    }
    if (m_mergeRequests.getSize() > 0) {
        mergeRequestedIslands();
    }
    removeEntityFromBroadPhase(entity);
    hkFireEntityRemoved(this, entity);
    hkFireOwnEntityRemoved(entity);
    removeEntityFromIsland(entity);
    entity->removeReference();
    return true;
}

// Removes the bodies whose turn had to wait.
void hkWorld::removeRequestedEntities()
{
    for (int i = 0; i < m_entitiesToRemove.getSize(); ++i) {
        hkEntity* entity = m_entitiesToRemove[i];
        if (entity->m_simulationIsland != 0) {
            removeEntity(entity);
        }
        m_entitiesToRemove[i]->removeReference();
    }
    m_entitiesToRemove.clear();
}

// Takes another collision filter. Without one all bodies collide.
void hkWorld::setCollisionFilter(hkCollisionFilter* filter, hkBool updateContacts)
{
    if (filter == 0) {
        filter = new hkNullCollisionFilter;
    } else {
        filter->addReference();
    }
    m_collisionFilter->removeReference();
    m_collisionFilter = filter;
    m_collisionInput->m_shapeFilter = filter;
    m_stepInput.m_shapeFilter = m_collisionFilter;
    if (updateContacts) {
        updateAllContacts();
    }
}
