// dynamic_class.cpp -- hkDynamicClass, a class that is put together while the program runs
//
// The names in this file are invented.
#include "hk_serializable.h"
#include "text_string.h"

void hkDynamicClass::setName(const char* name)
{
    m_name = hkString::duplicate(name);
}

int hkDynamicClass::getNumEnums() const
{
    return (m_parent ? m_parent->getNumEnums() : 0) + m_enums.getSize();
}

const hkClassEnum* hkDynamicClass::getEnum(int index) const
{
    int numInherited = m_parent ? m_parent->getNumEnums() : 0;
    if (index < numInherited) {
        return m_parent->getEnum(index);
    }
    return m_enums[index - numInherited];
}

int hkDynamicClass::getNumMembers() const
{
    return (m_parent ? m_parent->getNumMembers() : 0) + m_members.getSize();
}

const hkClassMember* hkDynamicClass::getMember(int index) const
{
    int numInherited = m_parent ? m_parent->getNumMembers() : 0;
    if (index < numInherited) {
        return m_parent->getMember(index);
    }
    return m_members[index - numInherited];
}

hkDynamicClass::hkDynamicClass()
{
}

hkDynamicClass::~hkDynamicClass()
{
    hkMemoryInstance->deallocate((void*)m_name);
    for (int i = 0; i < m_enums.getSize(); ++i) {
        delete m_enums[i];
    }
    for (int j = 0; j < m_members.getSize(); ++j) {
        delete m_members[j];
    }
}
