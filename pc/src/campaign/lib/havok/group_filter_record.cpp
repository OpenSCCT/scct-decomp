// group_filter_record.cpp -- the construction record of hkGroupFilter
#include "cinfo_functions.h"
#include "system_group_filter.h"
#include "text_string.h"

// The layers that collide when nobody says otherwise. Invented name.
extern const unsigned int hkDefaultLayerTable[32]; // 0x1114a640

// Takes the default table. No system group is in use.
inline hkGroupFilter::Cinfo::Cinfo()
{
    m_nextFreeSystemGroup = 0;
    hkString::copyMemory(m_collisionLookupTable, hkDefaultLayerTable, sizeof(m_collisionLookupTable));
}

// The function that makes a record at a place given. Keeping its address makes the compiler give it out. This function
// is not part of the image.
void (*hkKeepGroupFilterInit())(void*)
{
    return &hkCinfoFunctionsOf<hkGroupFilter>::initCinfoFunc;
}

#pragma inline_depth(0)
// Makes the compiler give out the constructor. This function is not part of the image.
void hkKeepGroupFilterRecord(hkGroupFilter::Cinfo* cinfo)
{
    new (cinfo) hkGroupFilter::Cinfo;
}
#pragma inline_depth()
