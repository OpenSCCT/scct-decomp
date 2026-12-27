// object_name_table.cpp -- hkObjectNameTable, the names of all named objects
//
// The names in this file are invented.
#include "object_name_table.h"
#include "text_string.h"

int hkObjectNameTable::getName(const void* object, char* buffer, int bufferSize) const
{
    unsigned int place = m_names.findKey(object);
    if (m_names.isValid(place)) {
        const char* name = m_names.getValue(place);
        hkString::copy(buffer, name, bufferSize);
        return hkString::getLength(name);
    }
    return 0;
}

void hkObjectNameTable::setName(const void* object, const char* name)
{
    unsigned int place = m_names.findKey(object);
    if (m_names.isValid(place)) {
        char* oldName = m_names.getValue(place);
        hkMemoryInstance->deallocate(oldName);
        if (name) {
            m_names.setValue(place, hkString::duplicate(name));
        } else {
            m_names.remove(place);
        }
    } else if (name) {
        m_names.insert(object, hkString::duplicate(name));
    }
}

int hkSerializable::getName(char* buffer, int bufferSize) const
{
    if (m_memorySize & HAS_NAME) {
        return hkObjectNameTable::getInstance()->getName(this, buffer, bufferSize);
    }
    return 0;
}

void hkSerializable::setName(const char* name)
{
    hkObjectNameTable::getInstance()->setName(this, name);
    if (name) {
        m_memorySize |= HAS_NAME;
    } else {
        m_memorySize &= ~HAS_NAME;
    }
}

hkObjectNameTable::hkObjectNameTable()
{
}

hkObjectNameTable::~hkObjectNameTable()
{
    for (unsigned int i = m_names.getFirst(); m_names.isValid(i); i = m_names.getNext(i)) {
        char* name = m_names.getValue(i);
        hkMemoryInstance->deallocate(name);
    }
}

hkCountedObject* hkObjectNameTable::create()
{
    return new hkObjectNameTable;
}
