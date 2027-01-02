// import_subspace.cpp -- reads a part of the world from a Havok 1 .hke file
//
// The names of the functions are invented.
#include "import_collision_groups.h"
#include "import_subspace.h"
#include "import_world.h"

// The group of bodies of this name, or null.
hkImportRigidBodyCollection* hkImportSubspace::findCollection(const char* name) const
{
    for (hkImportRigidBodyCollection* const* it = m_collections.begin(); it < m_collections.end(); it++) {
        if (hkString::compare((*it)->getNameText(), name) == 0) {
            return *it;
        }
    }
    return 0;
}

// The action of this name, or null.
hkImportAction* hkImportSubspace::findAction(const char* name) const
{
    for (hkImportAction* const* it = m_actions.begin(); it < m_actions.end(); it++) {
        if (hkString::compare((*it)->getNameText(), name) == 0) {
            return *it;
        }
    }
    return 0;
}

// The body of this name in any group, or null.
hkImportRigidBody* hkImportSubspace::findRigidBody(const char* name) const
{
    hkImportRigidBody* found = 0;
    for (hkImportRigidBodyCollection* const* it = m_collections.begin(); it < m_collections.end(); it++) {
        found = (*it)->findRigidBody(name);
        if (found) {
            break;
        }
    }
    return found;
}

// The reader that made a body, or null.
hkImportRigidBody* hkImportSubspace::findRigidBody(hkRigidBody* body) const
{
    hkImportRigidBody* found = 0;
    for (hkImportRigidBodyCollection* const* it = m_collections.begin(); it < m_collections.end(); it++) {
        found = (*it)->findRigidBody(body);
        if (found) {
            break;
        }
    }
    return found;
}

// The number of constraints of all solvers.
int hkImportSubspace::getNumConstraints() const
{
    int numConstraints = 0;
    for (hkImportAction* const* it = m_actions.begin(); it < m_actions.end(); it++) {
        if (hkString::compare((*it)->getTypeName(), "FastConstraintSolver") == 0) {
            numConstraints += static_cast<hkImportConstraintSolver*>(*it)->getNumConstraints();
        }
    }
    return numConstraints;
}

// The constraint of this name, or null.
hkImportConstraint* hkImportSubspace::findConstraint(const char* name) const
{
    hkImportConstraint* found = 0;
    for (hkImportAction* const* it = m_actions.begin(); it < m_actions.end(); it++) {
        if (hkString::compare((*it)->getTypeName(), "FastConstraintSolver") == 0) {
            hkImportConstraintSolver* solver = static_cast<hkImportConstraintSolver*>(*it);
            found = solver->findConstraint(name);
            if (found) {
                break;
            }
        }
    }
    return found;
}

// A constraint by its number, counted through all solvers.
hkImportConstraint* hkImportSubspace::getConstraint(int index) const
{
    hkImportConstraint* found = 0;
    int remaining = index;
    for (hkImportAction* const* it = m_actions.begin(); it < m_actions.end()
        && remaining >= 0; it++) {
        if (hkString::compare((*it)->getTypeName(), "FastConstraintSolver") == 0) {
            hkImportConstraintSolver* solver = static_cast<hkImportConstraintSolver*>(*it);
            int numConstraints = solver->getNumConstraints();
            if (remaining < numConstraints) {
                found = solver->getConstraint(remaining);
                break;
            }
            remaining -= numConstraints;
        }
    }
    return found;
}

// The number of bodies of all groups.
int hkImportSubspace::getNumRigidBodies() const
{
    int numBodies = 0;
    for (hkImportRigidBodyCollection* const* it = m_collections.begin(); it < m_collections.end(); it++) {
        numBodies += (*it)->getNumRigidBodies();
    }
    return numBodies;
}

// A body by its number, counted through all groups.
hkImportRigidBody* hkImportSubspace::getRigidBody(int index) const
{
    hkImportRigidBody* found = 0;
    int remaining = index;
    for (hkImportRigidBodyCollection* const* it = m_collections.begin(); it < m_collections.end() && remaining >= 0; it++) {
        int numBodies = (*it)->getNumRigidBodies();
        if (remaining < numBodies) {
            found = (*it)->getRigidBody(remaining);
            break;
        }
        remaining -= numBodies;
    }
    return found;
}

// Constructor.
hkImportSubspace::hkImportSubspace(hkImportWorld* world)
{
    makeName();
    m_world = world;
    s_count++;
}

// What the file calls the object.
const char* hkImportSubspace::getTypeName() const
{
    return "Subspace";
}

// How many there were so far.
int hkImportSubspace::getCount() const
{
    return s_count;
}

// Destructor.
hkImportSubspace::~hkImportSubspace()
{
    for (hkImportRigidBodyCollection** it = m_collections.begin(); it < m_collections.end(); it++) {
        delete *it;
    }
    for (hkImportAction** action = m_actions.begin(); action < m_actions.end(); action++) {
        delete *action;
    }
}

// Reads the subspace and puts what it holds into the world.
void hkImportSubspace::read(hkImportStream& stream, hkImportLog& log)
{
    hkImportWorld* world = m_world;
    stream >> m_text;
    stream.expect("GRAVITY");
    stream >> m_gravity;
    world->m_transform.transformVector(m_gravity);
    stream.expect("TOLERANCE");
    stream >> m_tolerance;
    m_world->m_world->setGravity(m_gravity);
    const hkVector4& vector = m_gravity;
    hkVector4 gravity;
    gravity.z = vector.z;
    gravity.y = vector.y;
    gravity.x = vector.x;
    hkReal strength = gravity.length3();
    if (strength < 4.0f) {
        log.addMessage("Gravity strength seems too low - at least for real world");
    }
    if (strength > 20.0f) {
        log.addMessage("Gravity strength seems too high -at least for real world");
    }
    hkBool hasDeactivator;
    hkReal shortFrequency;
    hkReal longFrequency;
    if (stream.getVersion() >= 1340) {
        stream.expect("HAS_DEACTIVATOR");
        stream >> hasDeactivator;
        if (hasDeactivator) {
            stream.expect("DEACTIVATOR_SHORT_FREQUENCY");
            stream >> shortFrequency;
            stream.expect("DEACTIVATOR_LONG_FREQUENCY");
            stream >> longFrequency;
        }
    }
    stream.expect("RESOLVER");
    stream >> m_token;
    stream >> m_token;
    while (m_token != "END_SUBSPACE") {
        hkBool isKnown = false;
        if (m_token == "BEGIN_COLLECTION") {
            stream >> m_token;
            hkImportRigidBodyCollection* collection =
                hkRigidBodyCollectionImporter::getInstance()->create(m_token, this);
            if (!collection) {
                char message[200];
                hkString::sprintf(message, "Entity Collection type: %s, "
                                           "unrecognised and ignored on import.",
                    m_token.getText());
                skipSection(message, stream, "END_COLLECTION", log, true);
            } else {
                collection->read(stream, log);
                m_collections.pushBack(collection);
            }
            isKnown = true;
        }
        if (m_token == "NO_COLLISION") {
            stream >> m_text;
            stream >> m_text;
            log.addMessage("External pairwise collision disabling ignored on import.");
            isKnown = true;
        }
        if (m_token == "BEGIN_DISABLED_COLLISIONS_LIST") {
            skipSection("Havok 1 disabled collision list ignored on import", stream,
                "END_DISABLED_COLLISIONS_LIST", log, false);
            isKnown = true;
        }
        if (m_token == "BEGIN_ENABLED_COLLISION_GROUPS") {
            hkImportCollisionGroups groups(this);
            groups.read(stream, log);
            isKnown = true;
        }
        if (m_token == "BEGIN_ACTION") {
            stream >> m_token;
            hkImportAction* action = hkActionImporterList::getInstance()->create(m_token, this,
                log);
            if (!action) {
                char message[200];
                hkString::sprintf(message, "ACTION not imported: %s", m_token.getText());
                skipSection(message, stream, "END_ACTION", log, true);
            } else {
                action->read(stream, log);
                m_actions.pushBack(action);
                if (action->getAction()) {
                    hkWorld* havokWorld = m_world->m_world;
                    havokWorld->addAction(action->getAction());
                }
            }
            isKnown = true;
        }
        if (m_token == "BEGIN_DEFLECTOR") {
            skipSection("Fast Deformable import not supported and ignored.", stream,
                "END_DEFLECTOR", log, true);
        } else if (!isKnown) {
            hkImportError("Unexpected token importing subspace");
        }
        stream >> m_token;
    }
}
