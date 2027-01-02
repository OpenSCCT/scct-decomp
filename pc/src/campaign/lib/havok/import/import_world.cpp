// import_world.cpp -- reads the world of a Havok 1 .hke file
//
// The names of the functions are invented.
#include "geometry_importer.h"
#include "import_world.h"

// The geometry of this name, or null.
hkImportGeometry* hkImportWorld::findGeometry(const char* name) const
{
    for (hkImportGeometry* const* it = m_geometries.begin(); it < m_geometries.end(); it++) {
        if (hkString::compare((*it)->getNameText(), name) == 0) {
            return *it;
        }
    }
    return 0;
}

// The marker of this name in any list, or null.
hkImportMarker* hkImportWorld::findMarker(const char* name) const
{
    hkImportMarker* found = 0;
    for (hkImportMarkerList* const* it = m_markerLists.begin(); it < m_markerLists.end(); it++) {
        found = (*it)->findMarker(name);
        if (found) {
            break;
        }
    }
    return found;
}

// The list of markers of this name, or null.
hkImportMarkerList* hkImportWorld::findMarkerList(const char* name) const
{
    for (hkImportMarkerList* const* it = m_markerLists.begin(); it < m_markerLists.end(); it++) {
        if (hkString::compare((*it)->getNameText(), name) == 0) {
            return *it;
        }
    }
    return 0;
}

// A subspace by its number, or null.
hkImportSubspace* hkImportWorld::getSubspace(int index) const
{
    if (index >= m_subspaces.getSize()) {
        return 0;
    }
    return m_subspaces[index];
}

// The number of bodies in all subspaces.
int hkImportWorld::getNumRigidBodies() const
{
    int count = 0;
    for (hkImportSubspace* const* it = m_subspaces.begin(); it < m_subspaces.end(); it++) {
        count += (*it)->getNumRigidBodies();
    }
    return count;
}

// The body of this name, or null.
hkImportRigidBody* hkImportWorld::findRigidBody(const char* name) const
{
    hkImportRigidBody* found = 0;
    for (hkImportSubspace* const* it = m_subspaces.begin(); it < m_subspaces.end(); it++) {
        found = (*it)->findRigidBody(name);
        if (found) {
            break;
        }
    }
    return found;
}

// The reader that made a body, or null.
hkImportRigidBody* hkImportWorld::findRigidBody(hkRigidBody* body) const
{
    hkImportRigidBody* found = 0;
    for (hkImportSubspace* const* it = m_subspaces.begin(); it < m_subspaces.end(); it++) {
        found = (*it)->findRigidBody(body);
        if (found) {
            break;
        }
    }
    return found;
}

// A body by its number, counted through all subspaces.
hkImportRigidBody* hkImportWorld::getRigidBody(int index) const
{
    hkImportRigidBody* found = 0;
    int remaining = index;
    for (hkImportSubspace* const* it = m_subspaces.begin(); it < m_subspaces.end()
        && remaining >= 0; it++) {
        int count = (*it)->getNumRigidBodies();
        if (remaining < count) {
            found = (*it)->getRigidBody(remaining);
            break;
        }
        remaining -= count;
    }
    return found;
}

// The group of bodies of this name, or null.
hkImportRigidBodyCollection* hkImportWorld::findCollection(const char* name) const
{
    hkImportRigidBodyCollection* found = 0;
    for (hkImportSubspace* const* it = m_subspaces.begin(); it < m_subspaces.end(); it++) {
        found = (*it)->findCollection(name);
        if (found) {
            break;
        }
    }
    return found;
}

// The action of this name, or null.
hkImportAction* hkImportWorld::findAction(const char* name) const
{
    hkImportAction* found = 0;
    for (hkImportSubspace* const* it = m_subspaces.begin(); it < m_subspaces.end(); it++) {
        found = (*it)->findAction(name);
        if (found) {
            break;
        }
    }
    return found;
}

// The number of constraints in all subspaces.
int hkImportWorld::getNumConstraints() const
{
    int count = 0;
    for (hkImportSubspace* const* it = m_subspaces.begin(); it < m_subspaces.end(); it++) {
        count += (*it)->getNumConstraints();
    }
    return count;
}

// The constraint of this name, or null.
hkImportConstraint* hkImportWorld::findConstraint(const char* name) const
{
    hkImportConstraint* found = 0;
    for (hkImportSubspace* const* it = m_subspaces.begin(); it < m_subspaces.end(); it++) {
        found = (*it)->findConstraint(name);
        if (found) {
            break;
        }
    }
    return found;
}

// A constraint by its number, counted through all subspaces.
hkImportConstraint* hkImportWorld::getConstraint(int index) const
{
    hkImportConstraint* found = 0;
    int remaining = index;
    for (hkImportSubspace* const* it = m_subspaces.begin(); it < m_subspaces.end()
        && remaining >= 0; it++) {
        int count = (*it)->getNumConstraints();
        if (remaining < count) {
            found = (*it)->getConstraint(remaining);
            break;
        }
        remaining -= count;
    }
    return found;
}

// The gravity of the first subspace.
hkVector4 hkImportWorld::getGravity() const
{
    hkVector4 gravity(0.0f, 0.0f, -9.8f);
    if (m_subspaces.getSize() > 0 && m_subspaces[0]) {
        gravity = m_subspaces[0]->getGravity();
    }
    return gravity;
}

// The collision tolerance of the first subspace.
hkReal hkImportWorld::getTolerance() const
{
    hkReal tolerance = 0.1f;
    if (m_subspaces.getSize() > 0 && m_subspaces[0]) {
        tolerance = m_subspaces[0]->getTolerance();
    }
    return tolerance;
}

// The number of groups of bodies in all subspaces.
int hkImportWorld::getNumCollections() const
{
    int count = 0;
    for (hkImportSubspace* const* it = m_subspaces.begin(); it < m_subspaces.end(); it++) {
        count += (*it)->getNumCollections();
    }
    return count;
}

// A group of bodies by its number, counted through all subspaces.
hkImportRigidBodyCollection* hkImportWorld::getCollection(int index) const
{
    hkImportRigidBodyCollection* found = 0;
    int remaining = index;
    for (hkImportSubspace* const* it = m_subspaces.begin(); it < m_subspaces.end()
        && remaining >= 0; it++) {
        int count = (*it)->getNumCollections();
        if (remaining < count) {
            found = (*it)->getCollection(remaining);
            break;
        }
        remaining -= count;
    }
    return found;
}

// The number of actions in all subspaces.
int hkImportWorld::getNumActions() const
{
    int count = 0;
    for (hkImportSubspace* const* it = m_subspaces.begin(); it < m_subspaces.end(); it++) {
        count += (*it)->getNumActions();
    }
    return count;
}

// An action by its number, counted through all subspaces.
hkImportAction* hkImportWorld::getAction(int index) const
{
    hkImportAction* found = 0;
    int remaining = index;
    for (hkImportSubspace* const* it = m_subspaces.begin(); it < m_subspaces.end()
        && remaining >= 0; it++) {
        int count = (*it)->getNumActions();
        if (remaining < count) {
            found = (*it)->getAction(remaining);
            break;
        }
        remaining -= count;
    }
    return found;
}

// Constructor.
hkImportWorld::hkImportWorld(hkWorld* world, hkImportTransform::Mode mode) : m_transform(mode)
{
    makeName();
    m_world = world;
    m_pairFilter = 0;
    m_groupFilter = 0;
    m_world->addReference();
    m_scale = 1.0f;
    s_count++;
    unk_158 = false;
}

// What the file calls the object.
const char* hkImportWorld::getTypeName() const
{
    return "World";
}

// How many there were so far.
int hkImportWorld::getCount() const
{
    return s_count;
}

// Destructor.
hkImportWorld::~hkImportWorld()
{
    for (hkImportSubspace** subspace = m_subspaces.begin(); subspace < m_subspaces.end(); subspace++) {
        delete *subspace;
    }
    for (hkImportGeometry** geometry = m_geometries.begin(); geometry < m_geometries.end(); geometry++) {
        delete *geometry;
    }
    for (hkImportMarkerList** list = m_markerLists.begin(); list < m_markerLists.end(); list++) {
        delete *list;
    }
    m_world->removeReference();
}

// Lets the world ask one more filter.
void hkImportWorld::addCollisionFilter(hkCollisionFilter* filter)
{
    hkCollisionFilter* oldFilter = m_world->getCollisionFilter();
    if (hkString::compare(oldFilter->getClass()->getClassName(), "hkNullCollisionFilter") == 0) {
        m_world->setCollisionFilter(filter, true);
    } else if (hkString::compare(oldFilter->getClass()->getClassName(),
        "hkCollisionFilterList") == 0) {
        static_cast<hkCollisionFilterList*>(oldFilter)->addFilter(filter);
    } else {
        hkCollisionFilterList* list = new hkCollisionFilterList;
        list->addFilter(oldFilter);
        list->addFilter(filter);
        m_world->setCollisionFilter(list, true);
        list->removeReference();
    }
}

// Two bodies do not collide from now on.
void hkImportWorld::disableCollisionsBetween(hkEntity* a, hkEntity* b)
{
    if (!m_pairFilter) {
        m_pairFilter = new hkPairwiseCollisionFilter;
        addCollisionFilter(m_pairFilter);
        m_pairFilter->removeReference();
    }
    m_pairFilter->disableCollisionsBetween(a, b);
}

// Two sets of groups do not collide from now on.
void hkImportWorld::disableCollisionsBetweenGroups(unsigned int groupsA, unsigned int groupsB)
{
    if (!m_groupFilter) {
        m_groupFilter = new hkGroupCollisionFilter;
        addCollisionFilter(m_groupFilter);
        m_groupFilter->removeReference();
    }
    m_groupFilter->disableCollisionGroups(groupsA, groupsB);
}

// Reads the world.
void hkImportWorld::read(hkImportStream& stream, hkImportLog& log)
{
    log.enterSection("WORLD", m_name);
    for (hkImportSubspace** oldSubspace = m_subspaces.begin(); oldSubspace < m_subspaces.end(); oldSubspace++) {
        delete *oldSubspace;
    }
    m_subspaces.clear();
    for (hkImportGeometry** oldGeometry = m_geometries.begin(); oldGeometry < m_geometries.end(); oldGeometry++) {
        delete *oldGeometry;
    }
    m_geometries.clear();
    for (hkImportMarkerList** oldList = m_markerLists.begin(); oldList < m_markerLists.end(); oldList++) {
        delete *oldList;
    }
    m_markerLists.clear();

    stream.expect("BEGIN_WORLD");
    stream >> m_text;
    setName(m_text);
    int version;
    stream.expect("VERSION");
    stream >> version;
    stream.setVersion(version);
    if (version < 2000) {
        m_groupFilter = new hkGroupCollisionFilter;
        addCollisionFilter(m_groupFilter);
        m_groupFilter->removeReference();
    }
    stream.expect("WORLD_SCALE");
    stream >> m_scale;
    stream >> m_token;
    if (m_token == "BEGIN_DISPLAY_WORLD") {
        log.addMessage("Havok 2 hke import does not support display worlds. Display world ignored.");
        hkImportToken end("END_DISPLAY_WORLD", hkImportToken::PLAIN);
        stream.skipPastPlain(end);
        stream >> m_token;
        while (!(m_token == "BEGIN_MARKER_LIST" || m_token == "END_WORLD"
            || m_token == "FAST_SUBSPACE"
                || m_token == "BEGIN_SUBSPACE" || m_token == "BEGIN_GEOMETRY")) {
            stream.skipPastPlain(end);
            stream >> m_token;
        }
    }
    while (m_token != "END_WORLD") {
        bool isKnown = false;
        if (m_token == "FAST_SUBSPACE") {
            hkBool isFast = false;
            stream >> isFast;
            isKnown = true;
        }
        if (m_token == "BEGIN_SUBSPACE") {
            if (m_subspaces.getSize() > 0) {
                skipSection("Havok 2 does not support multiple subspaces, "
                            "extra subspaces ignored.", stream,
                    "END_SUBSPACE", log, false);
            } else {
                hkImportSubspace* subspace = new hkImportSubspace(this);
                addSubspace(subspace);
                subspace->read(stream, log);
            }
            isKnown = true;
        }
        if (m_token == "BEGIN_GEOMETRY") {
            stream >> m_token;
            hkImportGeometry* geometry = hkGeometryImporterList::getInstance()->create(m_token,
                this);
            if (!geometry) {
                char message[200];
                hkString::sprintf(message, "Geometry type: %s unknown or unsupported in Havok 2.",
                    m_token.getText());
                skipSection(message, stream, "END_GEOMETRY", log, true);
            } else {
                addGeometry(geometry);
                geometry->read(stream, log);
            }
            isKnown = true;
        }
        if (m_token == "BEGIN_MARKER_LIST") {
            hkImportMarkerList* list = new hkImportMarkerList(this);
            addMarkerList(list);
            list->read(stream, log);
        } else if (!isKnown) {
            hkImportError("Unexpected token importing world");
            break;
        }
        stream >> m_token;
    }
    m_world->setName(getName().getText());
    log.leaveSection();
}
