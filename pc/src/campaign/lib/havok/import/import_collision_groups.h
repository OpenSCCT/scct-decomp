// import_collision_groups.h -- the groups of bodies that collide, in a Havok 1 .hke file
//
// The names in this file are invented; the reader calls the object "EnabledCollisionGroups".
#ifndef CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_COLLISION_GROUPS_H
#define CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_COLLISION_GROUPS_H

#include "import_object.h"

class hkImportSubspace;

class hkImportCollisionGroups : public hkImportObject {
public:
    hkImportCollisionGroups(hkImportSubspace* subspace);
    virtual ~hkImportCollisionGroups();
    virtual const char* getTypeName() const;
    virtual int getCount() const;

    void read(hkImportStream& stream, hkImportLog& log);

    static int s_count; // 0x111cf4e4

    hkImportSubspace* m_subspace;
};

#endif // CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_COLLISION_GROUPS_H
