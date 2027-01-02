// zone_weather.cpp -- AEZoneInfo: the sounds that the weather brings to a zone
#include "../../actor/level_infos.h"
#include "../../core/compiled_out_check.h"
#include "../../engine/editor_globals.h"
#include "../../engine/engine_clock.h"
#include "../../engine/weather.h"
#include "../../level/level.h"
#include "../../materials/texture_object.h"
#include "../../object/class.h"
#include "echelon_level_info.h"
#include "occlusion_zone.h"
#include "zone_info.h"

// AEZoneInfo::ApplyWeather: takes the sounds of a kind of weather and sends its event. The C++ block of the script
// class declares it.
void AEZoneInfo::ApplyWeather(FWeatherState *_ws)
{
    if (!_ws)
        return;
    for (INT i = 0; i < weatherPropArray.Num(); i++) {
        if (weatherPropArray(i).zoneInfoWeatherName == _ws->Info.weatherName) {
            currentPropIdx = i;
            FZoneInfoWeatherProp *Prop = &weatherPropArray(i);
            if (!GIsEditor) {
                ambianceSwitchTime = (INT)(EngineSeconds() + Prop->ambianceStartupTime);
                Prop->sounds[0] = _ws->Info.sounds[0] ? _ws->Info.sounds[0] : AmbianceSounds[0];
                Prop->sounds[1] = _ws->Info.sounds[1] ? _ws->Info.sounds[1] : AmbianceSounds[1];
                Prop->sounds[2] = _ws->Info.sounds[2] ? _ws->Info.sounds[2] : AmbianceSounds[2];
                Prop->sounds[3] = _ws->Info.sounds[3] ? _ws->Info.sounds[3] : AmbianceSounds[3];
                FstPatternEvent &Event = Prop->PatternEvent;
                if (Event.PatternID != NAME_None && Event.PatternLabel != NAME_None)
                    ((AEchelonLevelInfo *)Level)->sendPatternEvent(Event.PatternID, Event.PatternLabel);
            }
            return;
        }
    }
}

// AEZoneInfo::PostEditChange: gives the zone the picture of its job in the editor. The C++ block of the script
// class declares it.
void AEZoneInfo::PostEditChange()
{
    AZoneInfo::PostEditChange();
    if (StartExploMusicWhenEntering)
        Texture = FindObject<UTexture>(ANY_PACKAGE, L"Engine.S_ZoneInfoStart");
    else if (StopExploMusicWhenEntering)
        Texture = FindObject<UTexture>(ANY_PACKAGE, L"Engine.S_ZoneInfoStop");
    else
        Texture = FindObject<UTexture>(ANY_PACKAGE, L"Engine.S_ZoneInfo");
}

// AEZoneInfo::Prop: what a kind of weather brings. The C++ block of the script class declares it.
FZoneInfoWeatherProp *AEZoneInfo::Prop(INT i)
{
    if (i >= 0 && i < weatherPropArray.Num())
        return &weatherPropArray(i);
    return 0;
}

// AEZoneInfo::GetIndexWithOcclusion: the number of the zone, or of the zone that it shares its occlusion with. The
// C++ block of the script class declares it.
INT AEZoneInfo::GetIndexWithOcclusion()
{
    for (INT i = 0; i < XLevel->Actors.Num(); i++) {
        AActor *Actor = XLevel->Actors(i);
        check(Actor);
        AEOcclusionZone *Occlusion = Cast<AEOcclusionZone>(Actor);
        if (Occlusion) {
            for (INT j = 0; j < Occlusion->IncludedZones.Num(); j++) {
                if (Occlusion->IncludedZones(j) == this)
                    return Occlusion->IncludedZones(0)->Region.ZoneNumber;
            }
        }
    }
    return Region.ZoneNumber;
}

// AEZoneInfo::CurrentProp: what the weather of now brings. The C++ block of the script class declares it.
FZoneInfoWeatherProp *AEZoneInfo::CurrentProp()
{
    return Prop(currentPropIdx);
}

// AEZoneInfo::TickWeather: changes the sounds when their time has come. The C++ block of the script class
// declares it.
void AEZoneInfo::TickWeather(FLOAT _dt, FWeatherState *_ws)
{
    AActor::TickWeather(_dt, _ws);
    FZoneInfoWeatherProp *Current = CurrentProp();
    if (Current && ambianceSwitchTime != 0x7fffffff && EngineSeconds() > ambianceSwitchTime) {
        ambianceSwitchTime = 0x7fffffff;
        AmbianceSounds[0] = Current->sounds[0] ? Current->sounds[0] : AmbianceSounds[0];
        AmbianceSounds[1] = Current->sounds[1] ? Current->sounds[1] : AmbianceSounds[1];
        AmbianceSounds[2] = Current->sounds[2] ? Current->sounds[2] : AmbianceSounds[2];
        AmbianceSounds[3] = Current->sounds[3] ? Current->sounds[3] : AmbianceSounds[3];
    }
}
