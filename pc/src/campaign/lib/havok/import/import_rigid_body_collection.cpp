// import_rigid_body_collection.cpp -- reads a group of bodies from a Havok 1 .hke file
//
// The names of the functions are invented.
#include "import_collections.h"
#include "import_rigid_body.h"
#include "import_subspace.h"
#include "import_world.h"

// The body of this name, or null. Some files write a name in small letters.
hkImportRigidBody* hkImportRigidBodyCollection::findRigidBody(const char* name) const
{
    for (hkImportRigidBody* const* it = m_rigidBodies.begin(); it < m_rigidBodies.end(); it++) {
        if (hkString::compare((*it)->getNameText(), name) == 0) {
            return *it;
        }
        char* lowerName = hkString::lowerInPlace(hkString::duplicate(name));
        if (hkString::compare((*it)->getNameText(), lowerName) == 0) {
            hkMemoryInstance->deallocate(lowerName);
            return *it;
        }
        hkMemoryInstance->deallocate(lowerName);
    }
    return 0;
}

// The reader that made a body, or null.
hkImportRigidBody* hkImportRigidBodyCollection::findRigidBody(hkRigidBody* body) const
{
    for (hkImportRigidBody* const* it = m_rigidBodies.begin(); it < m_rigidBodies.end(); it++) {
        if (body == (*it)->getRigidBody()) {
            return *it;
        }
    }
    return 0;
}

// Reads the bodies and puts them into the world.
void hkImportRigidBodyCollection::read(hkImportStream& stream, hkImportLog& log)
{
    stream >> m_text;
    setName(m_text);
    log.enterSection("RIGIDBODY COLLECTION", m_text);
    stream.expect("ODE_SOLVER");
    stream >> m_token;
    hkReal refreshRate;
    stream.expect("REFRESH_RATE");
    stream >> refreshRate;
    stream >> m_token;
    while (m_token == "BEGIN_RIGID_BODY") {
        hkImportRigidBody* body = new hkImportRigidBody(this);
        body->read(stream, log);
        if (body->getRigidBody()) {
            m_rigidBodies.pushBack(body);
        } else {
            delete body;
        }
        stream >> m_token;
    }
    while (m_token == "NO_COLLISION") {
        char message[200];
        stream >> m_text;
        hkImportRigidBody* bodyA = findRigidBody(m_text);
        bool isKnown = true;
        if (!bodyA) {
            hkString::sprintf(message, "Unknown rigidbody: %s in disabled collision pair.", m_text);
            log.addMessage(message);
            isKnown = false;
        }
        stream >> m_text;
        hkImportRigidBody* bodyB = findRigidBody(m_text);
        if (!bodyB) {
            hkString::sprintf(message, "Unknown rigidbody: %s in disabled collision pair.", m_text);
            log.addMessage(message);
            isKnown = false;
        }
        stream >> m_token;
        if (isKnown) {
            m_subspace->getWorld()->disableCollisionsBetween(bodyA->getRigidBody(),
                bodyB->getRigidBody());
        }
    }
    for (int i = 0; i < m_rigidBodies.getSize(); i++) {
        hkRigidBody* body = m_rigidBodies[i]->getRigidBody();
        if (body) {
            m_subspace->getWorld()->getHavokWorld()->addEntity(body);
            if (m_rigidBodies[i]->isInactive()) {
                body->deactivate();
            }
        }
    }
    if (m_token != "END_COLLECTION") {
        hkImportError("Unexpected token in RIGIDBODY COLLECTION");
    }
    log.leaveSection();
}

// Constructor.
hkImportRigidBodyCollection::hkImportRigidBodyCollection(hkImportSubspace* subspace) : hkImportCollection(subspace)
{
    makeName();
    s_count++;
}

// What the reader calls the object.
const char* hkImportRigidBodyCollection::getTypeName() const
{
    return "RigidBodyCollection";
}

// How many there were so far.
int hkImportRigidBodyCollection::getCount() const
{
    return s_count;
}

// Destructor.
hkImportRigidBodyCollection::~hkImportRigidBodyCollection()
{
    for (hkImportRigidBody** it = m_rigidBodies.begin(); it < m_rigidBodies.end(); it++) {
        delete *it;
    }
}

// Makes the reader when the type is its own.
hkImportRigidBodyCollection* hkRigidBodyCollectionImporter::create(
    const hkImportToken& type, hkImportSubspace* subspace)
{
    if (type == "RBCollection") {
        return new hkImportRigidBodyCollection(subspace);
    }
    return 0;
}
