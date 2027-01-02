// object_packet.cpp -- hkPacket and its kinds, objects on their way between the memory and a file
//
// The names in this file are invented.
#include "object_packet.h"

void hkDataPacket::setTypeName(const hkString& typeName)
{
    m_typeName = typeName;
}

hkDataPacket::~hkDataPacket()
{
    hkMemoryInstance->deallocate(m_data);
}

void hkDataPacket::setData(void* data, int numBytes)
{
    if (m_data) {
        hkMemoryInstance->deallocate(m_data);
    }
    m_numBytes = numBytes;
    m_data = data;
}

void hkObjectPacket::setClass(const hkClass* type)
{
    if (type) {
        const_cast<hkClass*>(type)->addReference();
    }
    if (m_class) {
        const_cast<hkClass*>(m_class)->removeReference();
    }
    m_class = type;
}

hkObjectPacket::hkObjectPacket(const hkString& name, const hkClass* type) : hkPacket(OBJECT, name), m_class(type)
{
    if (m_class) {
        const_cast<hkClass*>(m_class)->addReference();
    }
}

hkObjectPacket::~hkObjectPacket()
{
    if (m_class) {
        const_cast<hkClass*>(m_class)->removeReference();
        m_class->destroyCinfo(m_cinfo.begin());
    }
}
