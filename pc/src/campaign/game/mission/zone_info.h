// zone_info.h -- AEZoneInfo
#ifndef CAMPAIGN_GAME_MISSION_ZONE_INFO_H
#define CAMPAIGN_GAME_MISSION_ZONE_INFO_H

#include "../../actor/level_infos.h"

class USound;
struct FWeatherState;

// Echelon.EZoneInfo.ZoneInfoWeatherProp: 0x2c bytes
struct FZoneInfoWeatherProp {
    FName zoneInfoWeatherName;
    USound *sounds[4];
    INT ambianceStartupTime;
    FstPatternEvent PatternEvent;
};

// Echelon.EZoneInfo: 0x3d8 bytes, 167 virtual functions
class AEZoneInfo : public AZoneInfo {
public:
    TArrayNoInit<FZoneInfoWeatherProp> weatherPropArray;
    INT currentPropIdx;
    INT ambianceSwitchTime;
    DWORD StartExploMusicWhenEntering : 1;
    DWORD StopExploMusicWhenEntering : 1;
    DWORD PlayStress : 1;
    DWORD PlayStressHigh : 1;
    DWORD PlayFight : 1;
    DWORD PlayFisherFight : 1;
    DWORD SwitchExplorationMusics : 1;
    FLOAT MusicDelay;
    FLOAT FadeInExplo;
    BYTE FadeInType;  // ESoundFadeType

    virtual ~AEZoneInfo() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void ApplyWeather(FWeatherState *_ws);
    virtual void TickWeather(FLOAT _dt, FWeatherState *_ws);
    virtual void PostEditChange();

    INT GetIndexWithOcclusion();
    FZoneInfoWeatherProp *CurrentProp();
    FZoneInfoWeatherProp *Prop(INT i);

    DECLARE_LAZY_CLASS_IN(AEZoneInfo, L"Echelon")
};

#endif // CAMPAIGN_GAME_MISSION_ZONE_INFO_H
