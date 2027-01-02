// object_saver.cpp -- hkObjectSaver, which writes objects with everything that they name
//
// The names in this file are invented.
#include "object_saver.h"

// Turns the pointers of a packet into names and writes it. An invented name.
int hkObjectSaver::writePacket(hkPacketWriter* writer, hkObjectPacket* packet, hkUnknownNameHandler* handler)
{
    int result = replacePointers(packet, handler);
    if (result == 0) {
        result = writer->write(packet);
    }
    return result;
}

// Reads the next packet with the classes that the linker knows. An invented name.
hkPacket* hkObjectSaver::readPacket(hkPacketReader* reader)
{
    return reader->read(m_classes);
}

// Remembers who writes and where to. An invented name.
hkObjectWriter::hkObjectWriter(hkObjectSaver* saver, hkPacketWriter* writer) : m_saver(saver), m_writer(writer)
{
}

// Writes an object with a class description, and the objects that belong to it when that is asked for. An
// invented name.
const char* hkObjectSaver::writeObject(hkPacketWriter* writer, hkSerializable* object, hkUnknownNameHandler* handler,
    const hkSerializable* owner, hkBool withOwned)
{
    {
        const char* known = 0;
        if (m_names->findName(object, &known) == 0) {
            return known;
        }
    }
    const hkClass* type = object->getClass();
    if (type) {
        const char* name = getObjectName(object);
        hkObjectPacket packet(name, type);
        hkArray<char> cinfo;
        cinfo.setSize(type->getSizeCinfo());
        type->getCinfo(object, cinfo.begin());
        packet.swapCinfo(cinfo);
        if (owner) {
            packet.setOwnerName(getObjectName(owner));
        }
        writePacket(writer, &packet, handler);
        addObject(object, name);
        if (withOwned) {
            hkArray<hkSerializable*> owned;
            type->getOwned(object, &owned);
            for (int i = 0; i < owned.getSize(); ++i) {
                writeObject(writer, owned[i], handler, object, withOwned);
            }
        }
        return name;
    }
    return 0;
}

// Writes an object whose name is asked for. An invented name.
const char* hkObjectWriter::findName(const hkObjectPacket* packet, const hkClassMember* member, int index,
    const void* object)
{
    if (member->m_flags & NOT_WRITTEN) {
        return 0;
    }
    return m_saver->writeObject(m_writer, (hkSerializable*)object, this, 0, false);
}

// The array that retail keeps the constructor of.
template hkArray<hkSerializable*>::hkArray();
