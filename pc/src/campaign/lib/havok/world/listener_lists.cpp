// listener_lists.cpp -- how listeners, constraints and actions leave the lists of hkWorld and hkEntity
//
// A place that becomes free stays in the list as 0, because the list may be in use; it is closed later. The names are
// invented.
#include "../hk_world.h"
#include "../rigid_body.h"

// VIEW: part of hkWorld, to be joined with hk_world.h
class hkWorldListenerLists : public hkWorld {
public:
    void removeActionListener(hkActionListener* listener);
    void removeConstraintListener(hkConstraintListener* listener);
    void removeEntityListener(hkEntityListener* listener);
    void removePhantomListener(hkWorldPhantomListener* listener);
    void removeIslandActivationListener(hkIslandActivationListener* listener);
    void removeCollisionEndListener(hkStepListener* listener);
    void removeStepEndListener(hkStepListener* listener);
    void removeIslandCollidedListener(hkIntegrationListener* listener);
    void removeIslandIntegratedListener(hkIntegrationListener* listener);
};

// VIEW: part of hkEntity, to be joined with rigid_body.h
class hkEntityLists : public hkEntity {
public:
    void removeConstraint(hkConstraint* constraint);
    void removeActivationListener(hkEntityActivationListener* listener);
    void removeContactListener(hkContactListener* listener);
};

// Frees the place of a listener of actions.
void hkWorldListenerLists::removeActionListener(hkActionListener* listener)
{
    m_actionListeners[m_actionListeners.indexOf(listener)] = 0;
}

// Frees the place of a listener of constraints.
void hkWorldListenerLists::removeConstraintListener(hkConstraintListener* listener)
{
    m_constraintListeners[m_constraintListeners.indexOf(listener)] = 0;
}

// Frees the place of a listener of bodies.
void hkWorldListenerLists::removeEntityListener(hkEntityListener* listener)
{
    m_entityListeners[m_entityListeners.indexOf(listener)] = 0;
}

// Frees the place of a listener of phantoms.
void hkWorldListenerLists::removePhantomListener(hkWorldPhantomListener* listener)
{
    m_phantomListeners[m_phantomListeners.indexOf(listener)] = 0;
}

// Frees the place of a listener of islands that fall asleep or wake up.
void hkWorldListenerLists::removeIslandActivationListener(hkIslandActivationListener* listener)
{
    m_islandActivationListeners[m_islandActivationListeners.indexOf(listener)] = 0;
}

// Frees the place of a listener of the end of the collision detection.
void hkWorldListenerLists::removeCollisionEndListener(hkStepListener* listener)
{
    m_collisionEndListeners[m_collisionEndListeners.indexOf(listener)] = 0;
}

// Frees the place of a listener of the end of a step.
void hkWorldListenerLists::removeStepEndListener(hkStepListener* listener)
{
    m_stepEndListeners[m_stepEndListeners.indexOf(listener)] = 0;
}

// Frees the place of a listener in the list at 0xa8. What it hears of is a guess.
void hkWorldListenerLists::removeIslandCollidedListener(hkIntegrationListener* listener)
{
    unk_a8[unk_a8.indexOf(listener)] = 0;
}

// Frees the place of a listener in the list at 0x9c. What it hears of is a guess.
void hkWorldListenerLists::removeIslandIntegratedListener(hkIntegrationListener* listener)
{
    unk_9c[unk_9c.indexOf(listener)] = 0;
}

// Frees the place of an action and lets the world close it.
void hkEntity::removeAction(hkAction* action)
{
    m_actions[m_actions.indexOf(action)] = 0;
    if (m_world) {
        m_world->requestCompaction(this);
    }
}

// Frees the place of a constraint and lets the world close it.
void hkEntityLists::removeConstraint(hkConstraint* constraint)
{
    m_constraints[m_constraints.indexOf(constraint)] = 0;
    if (m_world) {
        m_world->requestCompaction(this);
    }
}

// Frees the place of a listener of the body and lets the world close it.
void hkEntity::removeEntityListener(hkEntityListener* listener)
{
    m_entityListeners[m_entityListeners.indexOf(listener)] = 0;
    if (m_world) {
        m_world->requestCompaction(this);
    }
}

// Frees the place of a listener of the body falling asleep or waking up.
void hkEntityLists::removeActivationListener(hkEntityActivationListener* listener)
{
    m_activationListeners[m_activationListeners.indexOf(listener)] = 0;
}

// Frees the place of a listener of the contacts of the body.
void hkEntityLists::removeContactListener(hkContactListener* listener)
{
    m_contactListeners[m_contactListeners.indexOf(listener)] = 0;
}
