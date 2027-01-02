// object_linker.cpp -- hkObjectLinker, which turns pointers into names and names into pointers
//
// The names in this file are invented.
#include "object_linker.h"

void hkObjectLinker::addClass(const hkClass* type)
{
    m_classes->addClass(type, type->getClassName());
}

void hkObjectLinker::addObject(void* object, const char* name)
{
    m_names->addObject(object, name);
}

void hkObjectLinker::addPlainObject(void* object, const char* name)
{
    m_names->addPlainObject(object, name);
}

hkObjectLinker::hkObjectLinker(hkObjectNames* names, hkClassNames* classes, hkTextPool* texts)
    : m_texts(texts), m_classes(classes), m_names(names)
{
    if (m_names == 0) {
        m_names = new hkDefaultObjectNames;
    } else {
        m_names->addReference();
    }
    if (m_classes == 0) {
        m_classes = new hkDefaultClassNames;
    } else {
        m_classes->addReference();
    }
    if (m_texts == 0) {
        m_texts = new hkTextPool;
    } else {
        m_texts->addReference();
    }
}

hkObjectLinker::~hkObjectLinker()
{
    m_names->removeReference();
    m_classes->removeReference();
    m_texts->removeReference();
}

// Finds the places of all pointers to objects, with their members and their numbers in an array.
static void findPointers(const hkClass* type, void* cinfo, hkArray<void**>& places, hkArray<const hkClassMember*>& members,
    hkArray<int>& indices)
{
    hkArray<int> objectMembers;
    type->findObjectMembers(objectMembers);
    for (int i = 0; i < objectMembers.getSize(); ++i) {
        const hkClassMember* member = type->getMember(objectMembers[i]);
        if (member->m_type == hkClassMember::TYPE_OBJECT) {
            places.pushBack((void**)((char*)cinfo + member->m_offset));
            members.pushBack(member);
            indices.pushBack(0);
        } else if (member->m_type == hkClassMember::TYPE_ARRAY) {
            hkArray<void*>& list = *(hkArray<void*>*)((char*)cinfo + member->m_offset);
            for (int j = 0; j < list.getSize(); ++j) {
                places.pushBack(&list[j]);
                members.pushBack(member);
                indices.pushBack(j);
            }
        }
    }
}

int hkObjectLinker::replacePointers(hkObjectPacket* packet, hkUnknownNameHandler* handler)
{
    hkArray<void**> places;
    hkArray<const hkClassMember*> members;
    hkArray<int> indices;
    findPointers(packet->m_class, packet->m_cinfo.begin(), places, members, indices);
    hkArray<const char*> names(places.getSize());
    for (int i = 0; i < places.getSize(); ++i) {
        const void* object = *places[i];
        const char* name = 0;
        hkBool isKnown = m_names->findName(object, &name) == 0;
        if (!isKnown) {
            if (object == 0) {
                name = "HK_NULL";
            } else {
                if (handler) {
                    name = handler->findName(packet, members[i], indices[i], object);
                    isKnown = name != 0;
                }
                if (!isKnown) {
                    return 1;
                }
            }
        }
        names[i] = name;
    }
    for (int j = 0; j < places.getSize(); ++j) {
        *places[j] = (void*)names[j];
    }
    return 0;
}

int hkObjectLinker::replaceNames(hkObjectPacket* packet, hkUnknownObjectHandler* handler)
{
    hkArray<void**> places;
    hkArray<const hkClassMember*> members;
    hkArray<int> indices;
    findPointers(packet->m_class, packet->m_cinfo.begin(), places, members, indices);
    hkArray<void*> objects(places.getSize());
    for (int i = 0; i < places.getSize(); ++i) {
        const char* name = (const char*)*places[i];
        void* object;
        int result = m_names->findObject(name, &object);
        if (result == 1) {
            if (hkString::compare(name, "HK_NULL") == 0) {
                object = 0;
                result = 0;
            } else if (handler) {
                result = handler->findObject(packet, members[i], indices[i], name, &object);
            }
        }
        if (result != 0) {
            return 1;
        }
        objects[i] = object;
    }
    for (int j = 0; j < places.getSize(); ++j) {
        *places[j] = objects[j];
    }
    return 0;
}

hkSerializable* hkObjectLinker::createObject(hkObjectPacket* packet, hkUnknownObjectHandler* handler)
{
    const hkClass* type = packet->m_class;
    if (type == 0) {
        return 0;
    }
    if (replaceNames(packet, handler) != 0) {
        return 0;
    }
    hkSerializable* object = (hkSerializable*)type->create(packet->m_cinfo.begin());
    if (!packet->m_name.startsWith("unnamed_")) {
        object->setName(packet->m_name.getText());
    }
    addObject(object, packet->m_name.getText());
    object->removeReference();
    if (packet->m_ownerName.getLength() != 0) {
        hkSerializable* owner;
        if (m_names->findObject(packet->m_ownerName.getText(), (void**)&owner) == 0) {
            owner->addObject(object);
        }
    }
    return object;
}

const char* hkObjectLinker::getObjectName(const hkSerializable* object)
{
    hkArray<char> name;
    int length = object->getName(0, 0);
    if (length != 0) {
        name.setSize(length + 1, 0);
        object->getName(name.begin(), length);
    } else {
        name.setSize(25);
        hkString::snprintf(name.begin(), 25, "unnamed_%x", object);
    }
    return m_texts->add(name.begin());
}
