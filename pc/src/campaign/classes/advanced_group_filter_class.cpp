// advanced_group_filter_class.cpp -- the description of hkAdvancedGroupFilter, built at the start
#include "../lib/havok/hk_serializable.h"

extern const char* hkAdvancedGroupFilterClassName;                      // 0x111b2110: "hkAdvancedGroupFilter"
extern const CinfoFunctions hkAdvancedGroupFilterFunctions;             // 0x111b2114
extern const hkClass hkGroupFilterClass;                                // 0x1131b51c

static hkClass hkAdvancedGroupFilterClass(hkAdvancedGroupFilterClassName, &hkGroupFilterClass,
    &hkAdvancedGroupFilterFunctions, 132, 0, 0, 0, 0);                  // 0x111fa804
