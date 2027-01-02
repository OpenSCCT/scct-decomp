// match_settings.h -- the settings of the cooperative match that runs or is being made
//
// The names are invented.
#ifndef CAMPAIGN_MENUS_MATCH_SETTINGS_H
#define CAMPAIGN_MENUS_MATCH_SETTINGS_H

#include "option_values.h"

// VIEW: struct FSessionSettings, to be joined with option_values.h
struct FMatchSettings : public FSessionSettings {
    FMatchSettings();                                           // 0x5c840

    TCHAR *GetUrl() { return (TCHAR *)unk_0; }
    INT GetUnk450() const { return *(const INT *)(unk_448 + 8); }

    BYTE unk_478[0x4b8 - 0x478];
    TCHAR Address[512];                                         // 0x4b8, the one of the host
    INT Port;                                                   // 0x8b8
    UBOOL bOnline;                                              // 0x8bc
    BYTE unk_8c0[0x8cc - 0x8c0];
};

UBOOL GetMatchSettings(FMatchSettings *Settings);               // 0x5d700
void SetMatchSettings(const FMatchSettings *Settings);          // 0x60ca0
UBOOL IsMatchHost();                                            // 0x5b880
void PublishMatchSettings(const FMatchSettings *Settings);      // 0x1a4580: tells the online service

#endif // CAMPAIGN_MENUS_MATCH_SETTINGS_H
