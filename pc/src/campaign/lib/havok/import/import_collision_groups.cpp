// import_collision_groups.cpp -- reads which groups of bodies collide from a Havok 1 .hke file
//
// The names of the functions are invented.
#include "import_collision_groups.h"
#include "import_subspace.h"
#include "import_world.h"

// Constructor.
hkImportCollisionGroups::hkImportCollisionGroups(hkImportSubspace* subspace)
{
    m_subspace = subspace;
    makeName();
    s_count++;
}

// What the reader calls the object.
const char* hkImportCollisionGroups::getTypeName() const
{
    return "EnabledCollisionGroups";
}

// How many there were so far.
int hkImportCollisionGroups::getCount() const
{
    return s_count;
}

// Destructor.
hkImportCollisionGroups::~hkImportCollisionGroups()
{
}

// Reads pairs of groups and enters them in the filter of the world.
void hkImportCollisionGroups::read(hkImportStream& stream, hkImportLog& log)
{
    stream >> m_text;
    setName(m_text);
    stream >> m_token;
    unsigned int groupA;
    unsigned int groupB;
    while (m_token == "COLLISIONS_ENABLED") {
        stream.expect("GROUP");
        stream >> groupA;
        stream.expect("GROUP");
        stream >> groupB;
        if (groupA == 32 || groupB == 32) {
            log.addMessage("You are enabling collisions for group 32 on import. "
                           "This has been ignored as 32 is reserved for havok 2 import of disable all "
                           "collisions.");
            log.addMessage("This could cause some unexpected behavior.");
        }
        m_subspace->m_world->disableCollisionsBetweenGroups(groupA, groupB);
        stream >> m_token;
    }
    if (m_token != "END_ENABLED_COLLISION_GROUPS") {
        hkImportError("Unexpected token. END_ENABLED_COLLISION_GROUPS was expected");
    }
}
