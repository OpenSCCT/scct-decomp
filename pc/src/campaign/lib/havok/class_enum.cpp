// class_enum.cpp -- hkClassEnum, an enumeration of a construction record. All names are invented.

#include "hk_serializable.h"
#include "text_string.h"

// hkClassEnum::getValueOfName: gives 0 when the enumeration has the name. getNameOfValue lies in
// hk_name_values.cpp.
int hkClassEnum::getValueOfName(const char* name, int* value) const
{
    for (int i = 0; i < m_numItems; ++i) {
        const char* itemName = m_items[i].m_name;
        if (hkString::compare(name, itemName) == 0) {
            int itemValue = m_items[i].m_value;
            *value = itemValue;
            return 0;
        }
    }
    return 1;
}
