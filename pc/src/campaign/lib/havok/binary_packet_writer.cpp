// binary_packet_writer.cpp -- hkBinaryPacketWriter, which writes objects to a binary file
//
// The names in this file are invented.
#include "binary_packets.h"

int hkTextTable::find(const char* text) const
{
    for (int i = 0; i < getSize(); ++i) {
        if (hkString::compare(text, (*this)[i]) == 0) {
            return i;
        }
    }
    return -1;
}

int hkTextTable::add(const char* text)
{
    pushBack(text);
    return getSize() - 1;
}

// Returns the number of a text. A new one is written first.
static int writeText(const char* text, hkTextPool* pool, hkOutArchive& archive, hkTextTable& table)
{
    if (text == 0 || text[0] == 0) {
        return -1;
    }
    int index = table.find(text);
    if (index == -1) {
        index = table.add(pool->add(text));
        archive.writeInt(HK_TEXT_START);
        int length = hkString::getLength(text);
        archive.writeInt(length + sizeof(index));
        archive.writeRaw(&index, sizeof(index));
        archive.writeRaw(text, length);
        archive.writeInt(HK_TEXT_END);
    }
    return index;
}

int hkBinaryPacketWriter::writeObject(const hkClass* type, const void* cinfo, const char* name, const char* ownerName)
{
    hkOutArchive archive(m_writer, false);
    archive.setSwapsBytes(false);
    int numBytes = type->getSizeCinfo();
    hkArray<int> arrayMembers;
    type->findArrayMembers(arrayMembers);
    for (int i = 0; i < arrayMembers.getSize(); ++i) {
        const hkClassMember* member = type->getMember(arrayMembers[i]);
        const hkArray<char>& list = *(const hkArray<char>*)((const char*)cinfo + member->m_offset);
        int elementSize = member->getElementSize();
        numBytes += list.getSize() * elementSize;
    }
    int nameIndex = writeText(name, getTexts(), archive, *m_table);
    int ownerIndex = writeText(ownerName, getTexts(), archive, *m_table);
    int classIndex = writeText(type->getClassName(), getTexts(), archive, *m_table);
    hkArray<char> copy;
    {
        hkArray<void**> places;
        type->findObjects((void*)cinfo, places);
        int numMembers = type->getNumMembers();
        for (int i = 0; i < numMembers; ++i) {
            const hkClassMember* member = type->getMember(i);
            if (member->m_type == hkClassMember::TYPE_POINTER) {
                void** place = (void**)((char*)cinfo + member->m_offset);
                places.pushBack(place);
            }
        }
        if (places.getSize() != 0) {
            for (int j = 0; j < places.getSize(); ++j) {
                const char* text = (const char*)*places[j];
                writeText(text, getTexts(), archive, *m_table);
            }
            // The numbers of the texts stand in the place of the pointers.
            copy.setSize(type->getSizeCinfo());
            hkString::copyMemory(copy.begin(), cinfo, type->getSizeCinfo());
            cinfo = copy.begin();
            int numCopied = type->getNumMembers();
            for (int k = 0; k < numCopied; ++k) {
                const hkClassMember* member = type->getMember(k);
                if (member->m_type == hkClassMember::TYPE_OBJECT || member->m_type == hkClassMember::TYPE_POINTER) {
                    const char** place = (const char**)((char*)cinfo + member->m_offset);
                    *(int*)place = m_table->findInline(*place);
                }
            }
        }
    }
    archive.writeInt(HK_OBJECT_START);
    archive.writeInt(numBytes);
    archive.writeInt(nameIndex);
    archive.writeInt(ownerIndex);
    archive.writeInt(classIndex);
    archive.writeRaw(cinfo, type->getSizeCinfo());
    for (int m = 0; m < arrayMembers.getSize(); ++m) {
        const hkClassMember* member = type->getMember(arrayMembers[m]);
        const hkArray<char>& list = *(const hkArray<char>*)((const char*)cinfo + member->m_offset);
        if (member->getSubtype() != hkClassMember::TYPE_OBJECT) {
            int elementSize = member->getElementSize();
            archive.writeRaw(list.begin(), list.getSize() * elementSize);
        } else {
            const char* const* objects = (const char* const*)list.begin();
            for (int i = 0; i < list.getSize(); ++i) {
                int index = m_table->findInline(objects[i]);
                archive.writeRaw(&index, sizeof(index));
            }
        }
    }
    archive.writeInt(HK_OBJECT_END);
    return !archive.isGood();
}

int hkBinaryPacketWriter::writeData(const void* data, int numBytes, const char* name, const char* typeName)
{
    hkOutArchive archive(m_writer, false);
    archive.setSwapsBytes(false);
    int nameIndex = writeText(name, getTexts(), archive, *m_table);
    int typeIndex = writeText(typeName, getTexts(), archive, *m_table);
    archive.writeInt(HK_DATA_START);
    archive.writeInt(numBytes + 2 * sizeof(int));
    archive.writeInt(nameIndex);
    archive.writeInt(typeIndex);
    archive.writeRaw(data, numBytes);
    archive.writeInt(HK_DATA_END);
    return !archive.isGood();
}
