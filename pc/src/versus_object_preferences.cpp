// versus_object_preferences.cpp -- the preference pages below one caption

#include "versus_object_registry.h"

// UObject::GetPreferences
void GetPreferences(TInfoArray<FPreferencesInfo> &Results, const TCHAR *ParentCaption,
                    UBOOL bForceRefresh)
{
    CacheDrivers(bForceRefresh);
    Results.Empty();
    for (INT i = 0; i < GObjPreferences.Num(); i++)
        if (appStricmp(*GObjPreferences(i).ParentCaption, ParentCaption) == 0)
            new(Results) FPreferencesInfo(GObjPreferences(i));
}

// Scaffolding for the link, not part of the unit.
void Driver_GetPreferences(TInfoArray<FPreferencesInfo> *Results, const TCHAR *ParentCaption)
{
    GetPreferences(Results[0], ParentCaption, 0);
    GetPreferences(Results[1], ParentCaption, 1);
}
