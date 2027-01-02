// do_class_list.cpp -- the table of all classes of duplicated objects, from DOClassesTable.cpp
#include "do_class_list.h"
#include "id_generator.h"

namespace Quazal {

// DOClassesTable::DOClassesTable -- makes a table without space.
DOClassesTable::DOClassesTable() : m_size(0), m_classes(0)
{
}

// DOClassesTable::Clear -- deletes the descriptions of all classes. The name is invented.
void DOClassesTable::Clear()
{
    if (m_classes == 0) {
        return;
    }
    unsigned int i;
    for (i = 0; i < m_size; i++) {
        if (m_classes[i] != 0) {
            m_classes[i]->RemoveDataSets();
        }
    }
    for (i = 0; i < m_size; i++) {
        delete m_classes[i];
    }
    DOClass **classes = m_classes;
    MemoryManager::Release(MemoryManager::GetDefault(), classes, ALLOC_TABLE);
}

// DOClassesTable::GetCount -- how many classes there are. The name is invented.
unsigned int DOClassesTable::GetCount() const
{
    unsigned int count = 0;
    for (unsigned int i = 0; i < m_size; i++) {
        if (m_classes[i] != 0) {
            count++;
        }
    }
    return count;
}

// DOClassesTable::GetHighest -- the highest number of a class. The name is invented.
unsigned int DOClassesTable::GetHighest() const
{
    unsigned int highest = 0;
    for (unsigned int i = 0; i < m_size; i++) {
        if (m_classes[i] != 0) {
            highest = i;
        }
    }
    return highest;
}

// DOClassesTable::Set -- notes the description of a class. The name is invented.
void DOClassesTable::Set(unsigned int id, DOClass *description)
{
    // A number that equals the size does not make the table grow.
    while (m_size < id) {
        DOClass **classes = (DOClass **)AllocateBlock((m_size + GROWTH) * sizeof(DOClass *), L"DOClassesTable.cpp",
            0x64, ALLOC_TABLE);
        for (unsigned int i = 0; i < m_size + GROWTH; i++) {
            if (i < m_size) {
                classes[i] = m_classes[i];
            } else {
                classes[i] = 0;
            }
        }
        if (m_classes != 0) {
            MemoryManager::Release(MemoryManager::GetDefault(), m_classes, ALLOC_TABLE);
        }
        m_classes = classes;
        m_size += GROWTH;
    }
    m_classes[id] = description;
}

// DOClassesTable::Get -- the description of a class, or 0. The name is invented.
DOClass *DOClassesTable::Get(unsigned int id) const
{
    if (id >= m_size) {
        return 0;
    }
    return m_classes[id];
}

// DOClassesTable::CreateIDGenerators -- makes the generator of each class. The name is invented.
void DOClassesTable::CreateIDGenerators()
{
    for (unsigned int i = 0; i < m_size; i++) {
        if (m_classes[i] != 0) {
            m_classes[i]->CreateIDGenerator();
        }
    }
    DOClass *generators = Get(IDGeneratorClass::s_id);
    generators->ReserveInstances(GetHighest() + 1);
}

} // namespace Quazal
