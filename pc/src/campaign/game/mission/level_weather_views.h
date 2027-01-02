// level_weather_views.h -- the methods of UWeather that the level information calls
#ifndef CAMPAIGN_GAME_MISSION_LEVEL_WEATHER_VIEWS_H
#define CAMPAIGN_GAME_MISSION_LEVEL_WEATHER_VIEWS_H

#include "../../engine/weather.h"
#include "../../level/level.h"

// VIEW: part of UWeather, to be joined with engine/weather.h. The names are invented.
class UWeatherMethods : public UWeather {
public:
    UBOOL IsEditorOnly();                               // 0x12c7a0, always 0
    void Tick(FLOAT DeltaTime, ELevelTick TickType);    // 0x12e230
    void Start(AActor *LevelInfo, UBOOL bIsGlobal);     // 0x12e5f0
};

#endif // CAMPAIGN_GAME_MISSION_LEVEL_WEATHER_VIEWS_H
