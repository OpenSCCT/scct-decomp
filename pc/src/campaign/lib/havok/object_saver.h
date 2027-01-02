// object_saver.h -- hkObjectSaver, which writes objects with everything that they name
//
// The names in this file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_OBJECT_SAVER_H
#define CAMPAIGN_LIB_HAVOK_OBJECT_SAVER_H

#include "binary_packets.h"

// VIEW: part of hkUnknownNameHandler, to be joined with object_linker.h; its constructor sets no count
class hkUnknownNameHandler : public hkBaseObject {
public:
    virtual const char* findName(const hkObjectPacket* packet, const hkClassMember* member, int index,
        const void* object) = 0;
};

// VIEW: part of hkObjectLinker, to be joined with object_linker.h
class hkObjectLinker : public hkBaseObject {
public:
    virtual ~hkObjectLinker();
    virtual void addObject(void* object, const char* name);
    virtual void addPlainObject(void* object, const char* name);

    int replacePointers(hkObjectPacket* packet, hkUnknownNameHandler* handler);
    const char* getObjectName(const hkSerializable* object);

    hkTextPool* m_texts;
    hkClassNames* m_classes;
    hkObjectNames* m_names;
};

// The table is at 0x1116fc90.
class hkObjectSaver : public hkObjectLinker {
public:
    // Writes the packet of an object. Returns 0 for success.
    int writePacket(hkPacketWriter* writer, hkObjectPacket* packet, hkUnknownNameHandler* handler); // 0x6ee9d0
    hkPacket* readPacket(hkPacketReader* reader);                                                   // 0x6eea00
    // Writes an object that has no name yet. Returns its name.
    const char* writeObject(hkPacketWriter* writer, hkSerializable* object, hkUnknownNameHandler* handler,
        const hkSerializable* owner, hkBool withOwned); // 0x6eeb20
};

// Writes the objects whose names are asked for (table at 0x1116fca4).
class hkObjectWriter : public hkUnknownNameHandler {
public:
    enum { NOT_WRITTEN = 2 };

    hkObjectWriter(hkObjectSaver* saver, hkPacketWriter* writer); // 0x6eead0
    virtual const char* findName(const hkObjectPacket* packet, const hkClassMember* member, int index,
        const void* object); // 0x6eedc0

    hkObjectSaver* m_saver;
    hkPacketWriter* m_writer;
};

#endif // CAMPAIGN_LIB_HAVOK_OBJECT_SAVER_H
