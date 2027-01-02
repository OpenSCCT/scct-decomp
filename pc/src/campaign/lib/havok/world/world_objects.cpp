// world_objects.cpp -- lists the objects that are in a hkWorld
//
// The names in this file are invented.
#include "../rigid_body.h"
#include "../constraints/constraint.h"
#include "phantom.h"
#include "world_views.h"

// All bodies of the world, those that never move first. The body that stands for the world itself has no shape and is
// left out.
static void collectEntities(const hkWorld& world, hkArray<hkEntity*>& entities)
{
    if (world.m_fixedIsland) {
        entities.insertAt(0, world.m_fixedIsland->m_entities);
    }
    if (entities[0]->getCollidable()->m_shape == 0) {
        entities.removeAt(0);
    }
    {
        const hkArray<hkSimulationIsland*>& islands = world.m_activeIslands;
        for (hkSimulationIsland* const* island = islands.begin(); island != islands.end(); ++island) {
            entities.insertAt(entities.getSize(), (*island)->m_entities);
        }
    }
    {
        const hkArray<hkSimulationIsland*>& islands = world.m_inactiveIslands;
        for (hkSimulationIsland* const* island = islands.begin(); island != islands.end(); ++island) {
            entities.insertAt(entities.getSize(), (*island)->m_entities);
        }
    }
}

// All constraints of the world but the contacts.
static void collectConstraints(const hkWorld& world, hkArray<hkConstraint*>& constraints)
{
    {
        const hkArray<hkSimulationIsland*>& islands = world.m_activeIslands;
        for (hkSimulationIsland* const* island = islands.begin(); island != islands.end(); ++island) {
            const hkArray<hkConstraint*>& own = (*island)->m_constraints;
            int numOwn = own.getSize();
            for (int i = 0; i < numOwn; ++i) {
                if (own[i]->getType() != 11) {
                    constraints.pushBack(own[i]);
                }
            }
        }
    }
    {
        const hkArray<hkSimulationIsland*>& islands = world.m_inactiveIslands;
        for (hkSimulationIsland* const* island = islands.begin(); island != islands.end(); ++island) {
            const hkArray<hkConstraint*>& own = (*island)->m_constraints;
            int numOwn = own.getSize();
            for (int i = 0; i < numOwn; ++i) {
                if (own[i]->getType() != 11) {
                    constraints.pushBack(own[i]);
                }
            }
        }
    }
}

// All actions of the world.
static void collectActions(const hkWorld& world, hkArray<hkAction*>& actions)
{
    {
        const hkArray<hkSimulationIsland*>& islands = world.m_activeIslands;
        for (hkSimulationIsland* const* island = islands.begin(); island != islands.end(); ++island) {
            actions.insertAt(actions.getSize(), (*island)->m_actions);
        }
    }
    {
        const hkArray<hkSimulationIsland*>& islands = world.m_inactiveIslands;
        for (hkSimulationIsland* const* island = islands.begin(); island != islands.end(); ++island) {
            actions.insertAt(actions.getSize(), (*island)->m_actions);
        }
    }
}

// An array of some class, read as an array of its base.
template<class T> class hkObjectView : public hkArray<hkSerializable*> {
public:
    hkObjectView(const hkArray<T*>& other)
        : hkArray<hkSerializable*>((hkSerializable**)other.begin(), other.getSize(), other.getSize() | NOT_OWNED)
    {
    }
};

// Lists everything that is in the world: bodies, phantoms, constraints, actions and the filter for collisions. It is
// the function of hkWorld's description that lists the objects which a world owns.
void hkCollectWorldObjects(const hkWorld& world, hkArray<hkSerializable*>& objects)
{
    {
        hkArray<hkEntity*> entities;
        collectEntities(world, entities);
        objects.insertAt(objects.getSize(), hkObjectView<hkEntity>(entities));
    }
    if (world.m_phantoms.getSize() > 0) {
        objects.insertAt(objects.getSize(), hkObjectView<hkPhantom>(world.m_phantoms));
    }
    {
        hkArray<hkConstraint*> constraints;
        collectConstraints(world, constraints);
        objects.insertAt(objects.getSize(), hkObjectView<hkConstraint>(constraints));
    }
    {
        hkArray<hkAction*> actions;
        collectActions(world, actions);
        objects.insertAt(objects.getSize(), hkObjectView<hkAction>(actions));
    }
    if (world.m_collisionFilter) {
        objects.pushBack((hkSerializable*)world.m_collisionFilter);
    }
}
