// base_class_objects.cpp -- the descriptions of hkSerializable and hkAdvancedGroupFilter, built at the start
//
// Both have a data section of their own, which the byte gate needs to tell them apart.
#include "object_name_table.h"

// hkSerializable::setName -- keeps the name in the table of names and notes whether there is one. Invented name.
inline void hkSerializable::setName(const char* name)
{
    hkObjectNameTable::getInstance()->setName(this, name);
    if (name) {
        m_memorySize |= HAS_NAME;
    } else {
        m_memorySize &= ~HAS_NAME;
    }
}

extern const char* hkSerializableClassName;     // 0x111cf370: "hkSerializable"

#pragma bss_seg(".bss$01")
static hkClass hkSerializableClass(hkSerializableClassName, 0, 0, 0, 0, 0, 0, 0);       // 0x1131b3f4
#pragma bss_seg()
