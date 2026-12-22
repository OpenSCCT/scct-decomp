// versus_player_profile_maps.cpp -- which maps a player's profile has played
#include "versus_sbase_hud_layout.h"

extern "C" __declspec(dllimport) TCHAR *__cdecl wcscpy(TCHAR *Dest, const TCHAR *Src);


// USPlayerProfile::HasPlayedMap: a map's number is the last two characters of its name. A map without a
// number counts as played.
bool USPlayerProfile::HasPlayedMap(FString Map)
{
    TCHAR Digits[4];
    wcscpy(Digits, *Map.Right(2));
    if (Digits[0] >= '0' && Digits[0] <= '9' && Digits[1] >= '0' && Digits[1] <= '9') {
        INT Number = (Digits[0] - '0') * 10 + Digits[1] - '0';
        if (Number >= 0 && Number <= 63) {
            INT *Played;
            if (Number < 32) {
                Played = &MapsPlayed[0];
            } else {
                Played = &MapsPlayed[1];
                Number -= 32;
            }
            if ((*Played | 1 << Number) != *Played)
                return false;
            else
                return true;
        }
    }
    return true;
}

// USPlayerProfile::execsetMapAlreadyPlayed
void USPlayerProfile::execsetMapAlreadyPlayed(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(Map);
    P_FINISH;
    SetMapPlayed(Map);
}

// USPlayerProfile::SetMapPlayed: marks the map whose number ends its name.
void USPlayerProfile::SetMapPlayed(FString Map)
{
    TCHAR Digits[4];
    wcscpy(Digits, *Map.Right(2));
    if (Digits[0] >= '0' && Digits[0] <= '9' && Digits[1] >= '0' && Digits[1] <= '9') {
        INT Number = (Digits[0] - '0') * 10 + Digits[1] - '0';
        if (Number >= 0 && Number <= 63 && HasPlayedMap(Map) != true) {
            INT *Played;
            if (Number < 32) {
                Played = &MapsPlayed[0];
            } else {
                Played = &MapsPlayed[1];
                Number -= 32;
            }
            *Played |= 1 << Number;
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
typedef void (USPlayerProfile::*FProfileNative)(FFrame &Stack, RESULT_DECL);
FProfileNative GProfileMapNatives[] = { &USPlayerProfile::execsetMapAlreadyPlayed };

void Driver_player_profile_maps(USPlayerProfile *Profile, const FString &Map)
{
    Escape(GProfileMapNatives);
    Profile->HasPlayedMap(Map);
}
