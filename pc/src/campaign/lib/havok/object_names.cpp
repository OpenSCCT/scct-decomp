// object_names.cpp -- the names of objects in a file
//
// The names in this file are invented.
#include "object_names.h"

void hkDefaultObjectNames::Names::add(void* object, const char* name)
{
    addInline(object, name);
}

int hkDefaultObjectNames::findObject(const char* name, void** object) const
{
    unsigned int address = 0;
    int result = m_names->m_objects.get(name, &address);
    *object = (void*)(address & ~PLAIN_OBJECT);
    return result;
}

int hkDefaultObjectNames::findName(const void* object, const char** name) const
{
    int result = m_names->m_names.get((unsigned int)object, (unsigned int*)name);
    if (result != 0) {
        result = m_names->m_names.get((unsigned int)object | PLAIN_OBJECT, (unsigned int*)name);
    }
    return result;
}

int hkDefaultObjectNames::getSize() const
{
    return m_names->m_objects.getSize();
}

void hkDefaultObjectNames::addObject(void* object, const char* name)
{
    m_names->addInline(object, name);
    if (object) {
        static_cast<hkCountedObject*>(object)->addReference();
    }
}

void hkDefaultObjectNames::addPlainObject(void* object, const char* name)
{
    m_names->addInline((void*)((unsigned int)object | PLAIN_OBJECT), name);
}

hkDefaultObjectNames::~hkDefaultObjectNames()
{
    hkStringMap& objects = m_names->m_objects;
    for (int i = objects.getFirst(); objects.isValid(i); i = objects.getNext(i)) {
        char* name = (char*)objects.getKey(i);
        hkMemoryInstance->deallocate(name);
        unsigned int address = objects.getValue(i);
        if ((address & PLAIN_OBJECT) == 0) {
            ((hkCountedObject*)address)->removeReference();
        }
    }
    delete m_names;
}

hkDefaultObjectNames::hkDefaultObjectNames()
{
    m_names = new Names;
}

// The objects stand behind as many empty entries: the original sets the size and then appends.
void hkDefaultObjectNames::getObjects(hkArray<void*>& objects) const
{
    hkPointerMap& names = m_names->m_names;
    objects.clear();
    objects.setSize(names.getSize());
    for (unsigned int i = names.getFirst(); names.isValid(i); i = names.getNext(i)) {
        objects.pushBackUnchecked((void*)(names.getKey(i) & ~PLAIN_OBJECT));
    }
}
