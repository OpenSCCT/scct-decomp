// versus_player_profile_link.cpp -- the profile's own functions, linked in as context
//
// Never a unit of its own: the body stands for the function at 0x18e400, so that the link chooses
// the convention it has in retail (this in ESI, the text on the stack).
#include "versus_player_profile_natives.h"

// FAKEMATCH: the original is the member FString::Right (0x40310), which the shared header does not
// declare.
FString MapNumberText(const FString &Map, INT Count);

// USPlayerProfile::HasPlayedMap: a map's number is the last two characters of its name.
bool USPlayerProfile::HasPlayedMap(FString Map)
{
    TCHAR Digits[4];
    wcscpy(Digits, *MapNumberText(Map, 2));
    if (Digits[0] >= '0' && Digits[0] <= '9' && Digits[1] >= '0' && Digits[1] <= '9') {
        INT Number = (Digits[0] - '0') * 10 + Digits[1] - '0';
        if (Number >= 0 && Number <= 63) {
            INT *Played = &MapsPlayed[0];
            if (Number >= 32) {
                Played = &MapsPlayed[1];
                Number -= 32;
            }
            if ((*Played | 1 << Number) != *Played)
                return false;
        }
    }
    return true;
}
