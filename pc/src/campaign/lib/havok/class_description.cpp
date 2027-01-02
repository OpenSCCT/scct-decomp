// class_description.cpp -- hkClass, the description of a class and its construction record
//
// hkClass is a name in the library's own class table. The method names are invented.
#include "hk_array.h"
#include "hk_serializable.h"
#include "text_string.h"

int hkClass::getName(char* buffer, int bufferSize) const
{
    hkString::copy(buffer, m_name, bufferSize);
    return hkString::getLength(m_name);
}

const char* hkClass::getClassName() const
{
    return m_name;
}

void hkClass::setName(const char* name)
{
}

hkBool hkClass::isBaseOf(const hkClass* derived) const
{
    for (const hkClass* type = derived; type != 0; type = type->m_parent) {
        if (type == this) {
            return true;
        }
    }
    return false;
}

const hkClassEnum* hkClass::getEnum(int index) const
{
    int numInherited = m_parent ? m_parent->getNumEnums() : 0;
    if (index < numInherited) {
        return m_parent->getEnum(index);
    }
    return m_declaredEnums[index - numInherited];
}

const hkClassEnum* hkClass::findEnum(const char* name) const
{
    for (int i = 0; i < getNumEnums(); ++i) {
        const hkClassEnum* candidate = getEnum(i);
        if (hkString::compare(candidate->getName(), name) == 0) {
            return candidate;
        }
    }
    return 0;
}

int hkClass::getNumEnums() const
{
    int numInherited = m_parent ? m_parent->getNumEnums() : 0;
    return m_numDeclaredEnums + numInherited;
}

const hkClassMember* hkClass::getMember(int index) const
{
    int numInherited = m_parent ? m_parent->getNumMembers() : 0;
    if (index < numInherited) {
        return m_parent->getMember(index);
    }
    return &m_declaredMembers[index - numInherited];
}

const hkClassMember* hkClass::findMember(const char* name) const
{
    for (int i = 0; i < getNumMembers(); ++i) {
        const hkClassMember* candidate = getMember(i);
        if (hkString::compare(candidate->getName(), name) == 0) {
            return candidate;
        }
    }
    return 0;
}

int hkClass::getNumMembers() const
{
    int numInherited = m_parent ? m_parent->getNumMembers() : 0;
    return m_numDeclaredMembers + numInherited;
}

void hkClass::getOwned(const void* object, void* owned) const
{
    if (m_cinfoFunctions && m_cinfoFunctions->getOwnedFunc) {
        m_cinfoFunctions->getOwnedFunc(object, owned);
    }
}

void hkClass::updateFromCinfo(void* object, const void* cinfo) const
{
    if (m_cinfoFunctions && m_cinfoFunctions->updateFromCinfoFunc) {
        m_cinfoFunctions->updateFromCinfoFunc(object, cinfo);
    }
}

void* hkClass::create(const void* cinfo) const
{
    if (m_cinfoFunctions && m_cinfoFunctions->createFunc) {
        return m_cinfoFunctions->createFunc(cinfo);
    }
    return 0;
}

void hkClass::initCinfo(void* cinfo) const
{
    if (m_cinfoFunctions && m_cinfoFunctions->initCinfoFunc) {
        m_cinfoFunctions->initCinfoFunc(cinfo);
    }
}

void hkClass::destroyCinfo(void* cinfo) const
{
    if (m_cinfoFunctions && m_cinfoFunctions->destroyCinfoFunc) {
        m_cinfoFunctions->destroyCinfoFunc(cinfo);
    }
}

hkClass::hkClass(const hkClassCinfo& cinfo)
    : m_name(cinfo.m_name),
      m_parent(cinfo.m_parent),
      m_cinfoFunctions(cinfo.m_cinfoFunctions),
      m_sizeCinfo(cinfo.m_sizeCinfo),
      m_declaredEnums(cinfo.m_declaredEnums),
      m_numDeclaredEnums(cinfo.m_numDeclaredEnums),
      m_declaredMembers(cinfo.m_declaredMembers),
      m_numDeclaredMembers(cinfo.m_numDeclaredMembers)
{
}

hkBool hkClass::isInstance(const hkSerializable* object) const
{
    for (const hkClass* type = object->getClass(); type != 0; type = type->m_parent) {
        if (type == this) {
            return true;
        }
    }
    return false;
}

void hkClass::getCinfo(const void* object, void* cinfo) const
{
    hkString::setMemory(cinfo, 0, m_sizeCinfo);
    if (m_cinfoFunctions && m_cinfoFunctions->getCinfoFunc) {
        m_cinfoFunctions->getCinfoFunc(object, cinfo);
    }
}

hkBool hkClass::findObjectMembers(hkArray<int>& members) const
{
    members.clear();
    int numMembers = getNumMembers();
    for (int i = 0; i < numMembers; ++i) {
        const hkClassMember* member = getMember(i);
        if (member->m_type == hkClassMember::TYPE_OBJECT ||
            (member->m_type == hkClassMember::TYPE_ARRAY && member->getSubtype() == hkClassMember::TYPE_OBJECT)) {
            members.pushBack(i);
        }
    }
    return members.getSize() > 0;
}

hkBool hkClass::findArrayMembers(hkArray<int>& members) const
{
    members.clear();
    int numMembers = getNumMembers();
    for (int i = 0; i < numMembers; ++i) {
        const hkClassMember* member = getMember(i);
        if (member->m_type == hkClassMember::TYPE_ARRAY) {
            members.pushBack(i);
        }
    }
    return members.getSize() > 0;
}

void hkClass::findObjects(void* cinfo, hkArray<void**>& objects) const
{
    hkArray<int> members;
    findObjectMembers(members);
    for (int i = 0; i < members.getSize(); ++i) {
        const hkClassMember* member = getMember(members[i]);
        if (member->m_type == hkClassMember::TYPE_OBJECT) {
            int numObjects = member->getArraySize() ? member->getArraySize() : 1;
            objects.reserveDoubling(objects.getSize() + numObjects);
            for (int j = 0; j < numObjects; ++j) {
                objects.pushBackUnchecked((void**)((char*)cinfo + member->m_offset) + j);
            }
        } else if (member->m_type == hkClassMember::TYPE_ARRAY) {
            hkArray<void*>& list = *(hkArray<void*>*)((char*)cinfo + member->m_offset);
            for (int j = 0; j < list.getSize(); ++j) {
                objects.pushBack(&list[j]);
            }
        }
    }
}
