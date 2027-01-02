// solved_contact_manager.cpp -- hands the contacts of two bodies to the solver, which pushes the bodies apart
//
// The names are invented.
#include "solved_contact_manager.h"
#include "../hk_world.h"
#include "../rigid_body.h"
#include "world_listeners.h"

// How much the surfaces of two bodies rub against each other. The name is invented.
hkReal hkCombineFriction(hkReal a, hkReal b)
{
    return (hkReal)sqrt(a * b);
}

// How far two bodies bounce off each other. The name is invented.
hkReal hkCombineRestitution(hkReal a, hkReal b)
{
    return (hkReal)sqrt(a * b);
}

// VIEW: part of hkWorld, to be joined with hk_world.h, where the lock is a hkBool
class hkWorldLockView : public hkWorld {
public:
    // While the world is locked, removals wait until it is unlocked. Returns the state before.
    int setLocked(char isLocked)
    {
        int old = reinterpret_cast<char&>(m_isLocked);
        reinterpret_cast<char&>(m_isLocked) = isLocked;
        return old;
    }
};

// The smaller of two numbers.
inline unsigned short hkMinShort(unsigned short a, unsigned short b)
{
    return a < b ? a : b;
}

// The number of steps between two reports, for a pair the smaller number of the two bodies.
static inline int getStepsToEvent(const hkEntity* entityA, const hkEntity* entityB)
{
    return hkMinShort(entityA->unk_5c, entityB->unk_5c) + 1;
}

// The body that a part of a shape belongs to.
static inline hkEntity* getEntity(const hkCollisionBody& body)
{
    return static_cast<const hkCollidable&>(body).getEntity();
}

// The body that holds the whole shape a part lies in.
static inline hkEntity* getRootEntity(const hkCollisionBody& body)
{
    const hkCollisionBody* root = &body;
    while (root->m_parent) {
        root = root->m_parent;
    }
    return static_cast<const hkCollidable*>(root)->getEntity();
}

// Takes in a new contact point and works out how the bodies bounce off. The name is invented.
unsigned short hkSolvedContactManager::addContactPoint(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                                       const hkCollisionInput& input, hkProcessPoint& point)
{
    if (m_constraint.getNumPoints() > hkContactConstraint::MAX_POINTS) {
        return 0xffff;
    }
    hkEntity* entityA = getRootEntity(bodyA);
    hkEntity* entityB = getRootEntity(bodyB);
    if (m_constraint.getNumPoints() == 0) {
        m_world->addConstraint(&m_constraint);
    }
    hkContactPoint* contact;
    hkContactPointProperties* properties;
    unsigned short id = (unsigned short)m_constraint.addPoint(contact, properties);
    hkVector4 velocityB;
    hkVector4 velocityA;
    entityA->getPointVelocity(point.m_contact.m_position, velocityA);
    entityB->getPointVelocity(point.m_contact.m_position, velocityB);
    hkVector4 velocity;
    velocity.setSub(velocityB, velocityA);
    hkReal speed = velocity.dot3(point.m_contact.m_normal);
    hkMaterial& materialA = getRootEntity(bodyA)->m_material;
    hkMaterial& materialB = getRootEntity(bodyB)->m_material;
    properties->m_friction = hkCombineFriction(materialA.m_friction, materialB.m_friction);
    properties->m_restitution = hkCombineRestitution(materialA.m_restitution, materialB.m_restitution);
    hkContactPoint& newContact = *contact;
    hkReal distance = point.m_contact.m_position(3);
    newContact = point.m_contact;
    newContact.m_position(3) = distance;
    {
        hkContactAddedEvent event(id, this, bodyA, bodyB, contact, properties, speed);
        event.m_answer = hkContactAddedEvent::ANSWER_ACCEPT;
        hkFireContactAdded(m_world, event);
        if (entityA->m_contactListeners.getSize() != 0) {
            hkFireOwnContactAdded(entityA, event);
        }
        if (entityB->m_contactListeners.getSize() != 0) {
            hkFireOwnContactAdded(entityB, event);
        }
        if (event.m_answer == hkContactAddedEvent::ANSWER_REJECT) {
            removeContactPoint(id);
            return 0xffff;
        }
    }
    hkReal bounceVelocity =
        1.3f * speed * properties->m_restitution * static_cast<const hkStepInput&>(input).m_solverInfo.m_deltaTime;
    properties->m_bounceVelocity = bounceVelocity;
    properties->unk_14 = point.m_contact.m_position(3) + bounceVelocity;
    hkReal invMass = entityB->m_motion->m_centerOfMassLocal(3) + entityA->m_motion->m_centerOfMassLocal(3);
    hkReal mass = 1.0f / (invMass + 1e-10f);
    properties->m_impulse = mass * (properties->m_restitution + 1.0f) * speed * 0.2f;
    return id;
}

// Forgets a contact point. The constraint leaves the world with the last one.
void hkSolvedContactManager::removeContactPoint(unsigned short id)
{
    hkEntity* entityA = m_constraint.getBodyA();
    hkEntity* entityB = m_constraint.getBodyB();
    hkContactRemovedEvent event(id, this, entityA, entityB);
    hkFireContactRemoved(m_world, event);
    if (entityA->m_contactListeners.getSize() != 0) {
        hkFireOwnContactRemoved(entityA, event);
    }
    if (entityB->m_contactListeners.getSize() != 0) {
        hkFireOwnContactRemoved(entityB, event);
    }
    m_constraint.removePoint(id);
    if (m_constraint.getNumPoints() == 0) {
        int wasLocked = static_cast<hkWorldLockView*>(m_world)->setLocked(false);
        m_world->removeConstraint(&m_constraint);
        static_cast<hkWorldLockView*>(m_world)->setLocked((char)wasLocked);
    }
}

// What is known of a contact point.
hkContactPointProperties* hkSolvedContactManager::getProperties(unsigned short id)
{
    return &m_constraint.getProperties(id);
}

// A contact point.
hkContactPoint* hkSolvedContactManager::getContactPoint(unsigned short id)
{
    return &m_constraint.getPoint(id);
}

// Takes over the contact points of this step and tells the listeners now and then.
void hkSolvedContactManager::processContact(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                            const hkCollisionInput& input, hkProcessResult& result)
{
    const hkArray<hkProcessPoint>& points = *result.m_points;
    const hkProcessPoint* point = points.begin();
    for (int i = points.getSize() - 1; i >= 0; point++, i--) {
        m_constraint.getPoint(point->m_contactId) = point->m_contact;
    }
    if (--m_stepsToEvent == 0) {
        hkEntity* entityA = getEntity(bodyA);
        hkEntity* entityB = getEntity(bodyB);
        m_stepsToEvent = getStepsToEvent(entityA, entityB);
        hkContactProcessedEvent event(this, bodyA, bodyB, result);
        hkFireContactProcessed(m_world, event);
        if (entityA->m_contactListeners.getSize() != 0) {
            hkFireOwnContactProcessed(entityA, event);
        }
        if (entityB->m_contactListeners.getSize() != 0) {
            hkFireOwnContactProcessed(entityB, event);
        }
    }
}

// Lists the numbers of all contact points.
void hkSolvedContactManager::getAllIds(hkArray<unsigned short>& ids)
{
    m_constraint.m_ids.getAll(ids);
}

// Destructor: takes the constraint from the world.
hkSolvedContactManager::~hkSolvedContactManager()
{
    if (m_constraint.getNumPoints() != 0) {
        m_world->removeConstraint(&m_constraint);
    }
}

// Deletes the manager.
void hkSolvedContactManager::cleanup()
{
    delete this;
}

// Constructor.
hkSolvedContactManager::hkSolvedContactManager(hkWorld* world, hkEntity* entityA, hkEntity* entityB)
{
    m_world = world;
    m_constraint.setBodyA(entityA);
    m_constraint.setBodyB(entityB);
    m_stepsToEvent = 1;
}

// Makes the manager of two bodies.
hkContactManager* hkSolvedContactManagerFactory::create(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                                        const hkCollisionInput& input)
{
    hkEntity* entityA = getEntity(bodyA);
    hkEntity* entityB = getEntity(bodyB);
    return new hkSolvedContactManager(m_world, entityA, entityB);
}
