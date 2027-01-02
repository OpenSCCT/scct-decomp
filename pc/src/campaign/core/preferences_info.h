// preferences_info.h -- one line the configuration files register for the preferences
//
// The layout is the one that the copy constructor 0x1b5d0 shows. The names are those of Versus and unproved.
#ifndef CAMPAIGN_CORE_PREFERENCES_INFO_H
#define CAMPAIGN_CORE_PREFERENCES_INFO_H

#include "containers.h"
#include "../object/name.h"

struct FPreferencesInfo {
    FString Caption;
    FString ParentCaption;
    FString Class;
    FName Category;
    UBOOL Immediate;

    FPreferencesInfo() : Category(NAME_None), Immediate(0) {}
};

#endif // CAMPAIGN_CORE_PREFERENCES_INFO_H
