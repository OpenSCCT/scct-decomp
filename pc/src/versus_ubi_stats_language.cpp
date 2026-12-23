// versus_ubi_stats_language.cpp -- the language the ubi.com services are asked to use
//
// Class and method names are ours.
#include "versus_build.h"
#include "versus_ubi_arrays.h"
#include "versus_ubi_client.h"
#include "versus_localize_globals.h"

// FUbiStats::GetLanguage: the service's code for the game's language, English for any other.
FString FUbiStats::GetLanguage()
{
    FString GameLanguage(LocalizeDefaultLanguage);
    FString Language("en");
    if (appStricmp(LocalizeDefaultLanguage, L"int") == 0) {
        FString Code("en");
        Language = Code;
    } else if (appStricmp(LocalizeDefaultLanguage, L"fra") == 0) {
        FString Code("fr");
        Language = Code;
    } else if (appStricmp(LocalizeDefaultLanguage, L"deu") == 0) {
        FString Code("de");
        Language = Code;
    } else if (appStricmp(LocalizeDefaultLanguage, L"esp") == 0) {
        FString Code("es");
        Language = Code;
    } else if (appStricmp(LocalizeDefaultLanguage, L"ita") == 0) {
        FString Code("it");
        Language = Code;
    }
    return Language;
}

// Scaffolding for the link, not part of the unit.
void Driver_GetLanguage(FUbiStats *Stats, FString *Text)
{
    *Text = Stats[0].GetLanguage();
    *Text = Stats[1].GetLanguage();
}
