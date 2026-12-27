// object_name_table.h -- hkObjectNameTable, the names of all named objects
//
// The names in this file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_OBJECT_NAME_TABLE_H
#define CAMPAIGN_LIB_HAVOK_OBJECT_NAME_TABLE_H

#include "hk_serializable.h"
#include "pointer_map.h"
#include "singleton_registry.h"

// The table is at 0x11149700.
class hkObjectNameTable : public hkSingleton<hkObjectNameTable> {
public:
    HK_COUNTED_ALLOCATION(HK_USE_BASE)

    hkObjectNameTable();
    virtual ~hkObjectNameTable();

    // Copies the name of an object into the buffer and returns its length.
    int getName(const void* object, char* buffer, int bufferSize) const;
    // A missing name takes the object out of the table.
    void setName(const void* object, const char* name);
    static hkCountedObject* create();

    hkPointerMapOf<const void*, char*> m_names;
};

#endif // CAMPAIGN_LIB_HAVOK_OBJECT_NAME_TABLE_H
