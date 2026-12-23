// versus_core_preferences_info.h -- one line the configuration files register for the preferences
//
// The includer brings FName and FString. The member names are guesses.
#ifndef VERSUS_CORE_PREFERENCES_INFO_H
#define VERSUS_CORE_PREFERENCES_INFO_H

#include "unreal_types.h"

struct FPreferencesInfo {
    FString Caption;
    FString ParentCaption;
    FString Class;
    FName Category;
    UBOOL Immediate;

    FPreferencesInfo();
    FPreferencesInfo(const FPreferencesInfo &Other);
    ~FPreferencesInfo();
};

#endif // VERSUS_CORE_PREFERENCES_INFO_H
