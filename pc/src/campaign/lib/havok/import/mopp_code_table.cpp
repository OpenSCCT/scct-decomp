// mopp_code_table.cpp -- the box trees that a program has ready for the geometries of a Havok 1
// .hke file
//
// The names of the functions are invented.
#include "mopp_code_table.h"
#include "../text_string.h"

// The tree of an entry, or null when there is no such entry.
hkMoppCode* hkMoppCodeTable::getCode(int index) const
{
    if (index >= 0 && index < m_codes.getSize()) {
        return m_codes[index];
    }
    return 0;
}

// The name of an entry, or null when there is no such entry.
const char* hkMoppCodeTable::getName(int index) const
{
    if (index >= 0 && index < m_codes.getSize()) {
        return m_names[index];
    }
    return 0;
}

// The number of the entry with this name, or -1.
int hkMoppCodeTable::findIndex(const char* name) const
{
    for (int i = 0; i < m_names.getSize(); i++) {
        if (hkString::compare(m_names[i], name) == 0) {
            return i;
        }
    }
    return -1;
}

// Adds an entry unless there is one with this name.
hkBool hkMoppCodeTable::add(hkMoppCode* code, const char* name)
{
    if (findIndex(name) != -1) {
        return false;
    }
    m_names.pushBack(hkString::duplicate(name));
    m_codes.pushBack(code);
    code->addReference();
    return true;
}

// The tree of this name, or null.
hkMoppCode* hkMoppCodeTable::find(const char* name) const
{
    int index = findIndex(name);
    if (index == -1) {
        return 0;
    }
    return m_codes[index];
}

// Takes the entry of this name out. The last one takes its place.
hkBool hkMoppCodeTable::remove(const char* name)
{
    int index = findIndex(name);
    if (index == -1) {
        return false;
    }
    hkMemoryInstance->deallocate(m_names[index]);
    m_codes[index]->removeReference();
    m_names.removeAt(index);
    m_codes.removeAt(index);
    return true;
}

// Takes all entries out.
void hkMoppCodeTable::removeAll()
{
    int numCodes = m_codes.getSize();
    for (int i = 0; i < numCodes; i++) {
        hkMemoryInstance->deallocate(m_names[i]);
        m_codes[i]->removeReference();
    }
    m_names.clearAndRelease();
    m_codes.clearAndRelease();
}

// Destructor.
hkMoppCodeTable::~hkMoppCodeTable()
{
    removeAll();
}
