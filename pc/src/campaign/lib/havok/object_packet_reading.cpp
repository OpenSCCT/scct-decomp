// object_packet_reading.cpp -- how the reader of binary files reads a packet with an object
//
// The names in this file are invented.
#include "binary_packets.h"

// An object of an unknown class keeps neither its owner nor its construction record.
static hkPacket* readObjectPacket(hkInArchive& archive, const hkTextTable& texts, const hkClassNames* classes)
{
    int numBytes = archive.readInt();
    int nameIndex = archive.readInt();
    int ownerIndex = archive.readInt();
    int classIndex = archive.readInt();
    const char* name = texts[nameIndex];
    const char* ownerName = ownerIndex != -1 ? texts[ownerIndex] : "";
    const char* className = texts[classIndex];
    hkArray<char> cinfo;
    const hkClass* type = classes->findClass(className);
    hkObjectPacket* packet;
    if (type == 0) {
        cinfo.setSize(numBytes);
        archive.readRaw(cinfo.begin(), numBytes);
        packet = new hkObjectPacket(hkString(name), 0);
        if (archive.readUnsigned() == HK_OBJECT_END) {
            return packet;
        }
        return 0;
    } else {
        int sizeCinfo = type->getSizeCinfo();
        cinfo.setSize(sizeCinfo);
        if (archive.readRaw(cinfo.begin(), sizeCinfo) != sizeCinfo) {
            return 0;
        }
        {
            hkArray<int> arrayMembers;
            type->findArrayMembers(arrayMembers);
            for (int i = 0; i < arrayMembers.getSize(); ++i) {
                const hkClassMember* member = type->getMember(arrayMembers[i]);
                hkArray<char>& list = *(hkArray<char>*)(cinfo.begin() + member->m_offset);
                int elementSize = member->getElementSize();
                if (list.m_size != 0) {
                    int numListBytes = list.m_size * elementSize;
                    char* data = hkAllocateChunk<char>(numListBytes, HK_USE_ARRAY);
                    list.m_data = data;
                    list.m_capacityAndFlags = list.m_size;
                    if (archive.readRaw(data, numListBytes) != numListBytes) {
                        return 0;
                    }
                } else {
                    list.m_data = 0;
                    list.m_capacityAndFlags = 0;
                }
            }
        }
        if (archive.readUnsigned() != HK_OBJECT_END) {
            return 0;
        }
        {
            hkArray<void**> places;
            type->findObjects(cinfo.begin(), places);
            for (int i = 0; i < places.getSize(); ++i) {
                int* place = (int*)places[i];
                *(const char**)place = texts[*place];
            }
        }
        int numMembers = type->getNumMembers();
        for (int i = 0; i < numMembers; ++i) {
            const hkClassMember* member = type->getMember(i);
            if (member->m_type == hkClassMember::TYPE_POINTER) {
                char* place = cinfo.begin() + member->m_offset;
                int index = *(int*)place;
                if (index != -1) {
                    new (place) hkString(texts[index]);
                } else {
                    new (place) hkString;
                }
            }
        }
        packet = new hkObjectPacket(hkString(name), type);
        packet->setOwnerName(hkString(ownerName));
        packet->swapCinfo(cinfo);
    }
    return packet;
}

// Scaffolding: the only caller is hkBinaryPacketReader::read in binary_packet_reader.cpp. Without a caller here the
// compiler drops the function.
hkPacket* hkReadObjectPacket(hkInArchive& archive, const hkTextTable& texts, const hkClassNames* classes)
{
    return readObjectPacket(archive, texts, classes);
}
