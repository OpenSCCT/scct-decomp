// object_linker.h -- hkObjectLinker, which turns pointers into names and names into pointers
//
// The names in this file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_OBJECT_LINKER_H
#define CAMPAIGN_LIB_HAVOK_OBJECT_LINKER_H

#include "object_names.h"
#include "object_packet.h"

// Is asked for names and objects that the linker does not know.
class hkUnknownObjectHandler : public hkCountedObject {
public:
    // Returns 0 when there is an object.
    virtual int findObject(const hkObjectPacket* packet, const hkClassMember* member, int index, const char* name, void** object) = 0;
};
class hkUnknownNameHandler : public hkCountedObject {
public:
    virtual const char* findName(const hkObjectPacket* packet, const hkClassMember* member, int index, const void* object) = 0;
};

// The table is at 0x1114a0f8.
class hkObjectLinker : public hkBaseObject {
public:
    HK_COUNTED_ALLOCATION(HK_USE_LINKER)

    // Any of the three may be missing.
    hkObjectLinker(hkObjectNames* names, hkClassNames* classes, hkTextPool* texts);
    virtual ~hkObjectLinker();
    virtual void addObject(void* object, const char* name);
    virtual void addPlainObject(void* object, const char* name);

    void addClass(const hkClass* type);
    // The names stand in the place of the pointers. Returns 0 when all are known.
    int replacePointers(hkObjectPacket* packet, hkUnknownNameHandler* handler);
    int replaceNames(hkObjectPacket* packet, hkUnknownObjectHandler* handler);
    // Makes the object of a packet, or returns 0.
    hkSerializable* createObject(hkObjectPacket* packet, hkUnknownObjectHandler* handler);

    // Returns the name of an object. One without a name is called after its address.
    const char* getObjectName(const hkSerializable* object);

    hkTextPool* m_texts;
    hkClassNames* m_classes;
    hkObjectNames* m_names;
};

#endif // CAMPAIGN_LIB_HAVOK_OBJECT_LINKER_H
