// class_names.cpp -- hkDefaultClassNames, the classes that an archive may hold
//
// The names in this file are invented.
#include "object_names.h"

void hkDefaultClassNames::addClass(const hkClass* type, const char* name)
{
    m_names->m_names.addObject((void*)type, name);
}

const hkClass* hkDefaultClassNames::findClass(const char* name) const
{
    void* type = 0;
    m_names->m_names.findObject(name, &type);
    return (const hkClass*)type;
}

const char* hkDefaultClassNames::findName(const hkClass* type) const
{
    const char* name = 0;
    m_names->m_names.findName(type, &name);
    return name;
}

void hkDefaultClassNames::getClasses(hkArray<const hkClass*>& classes) const
{
    m_names->m_names.getObjects((hkArray<void*>&)classes);
}

hkDefaultClassNames::~hkDefaultClassNames()
{
    delete m_names;
}

hkDefaultClassNames::hkDefaultClassNames()
{
    m_names = new Names;
}
