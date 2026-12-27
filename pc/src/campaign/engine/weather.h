// weather.h -- UWeather, the weather of a level or of a part of it
#ifndef CAMPAIGN_ENGINE_WEATHER_H
#define CAMPAIGN_ENGINE_WEATHER_H

#include "../math/lin_interpol.h"
#include "../object/class.h"

class AActor;
class ALevelInfo;
class URainDropShader;
class USound;

// Engine.Weather.WeatherMaterTransit: 0xc bytes
struct FWeatherMaterTransit {
    BYTE weatherMater;  // EMaterialState
    FLOAT transitTime;
    FLOAT startupTime;
};

// Engine.Weather.RainDropTransit: 0xc bytes
struct FRainDropTransit {
    FLOAT rainDropFactor;
    FLOAT transitTime;
    FLOAT startupTime;
};

// Engine.Weather.RainVolumeTransit: 0x8 bytes
struct FRainVolumeTransit {
    FLOAT transitTime;
    FLOAT startupTime;
};

// Engine.Weather.RainAccumObject: 0xc bytes
struct FRainAccumObject {
    AActor *Actor;
    FLOAT maxZDisplacement;
    FLOAT oriZ;
};

// Engine.Weather.WeatherInfo: 0x40 bytes
struct FWeatherInfo {
    FName weatherName;
    FLOAT duration;
    USound *sounds[4];
    FLOAT rainAccumFactor;
    FLOAT humidFactor;
    FWeatherMaterTransit WeatherMaterTransit;
    FRainDropTransit RainDropTransit;
    FRainVolumeTransit rainVolumesTransit;
};

// Engine.Weather.WeatherState: 0x58 bytes
struct FWeatherState {
    FName prevWeatherName;
    FWeatherInfo Info;
    BYTE previousWeatherMater;  // EMaterialState
    FLOAT humidity;
    FLOAT windAmbient;
    FLOAT rainAccum;
    FLOAT elapsed;
};

// Engine.Weather: 0x124 bytes
class UWeather : public UObject {
public:
    INT currentWeatherIdx;  // 0x28
    DWORD RunSequence : 1;  // 0x2c
    DWORD transitionOn : 1;
    DWORD weatherSequenceRandom : 1;
    FLOAT DynObjectsDryOffTime;  // 0x30
    TArrayNoInit<AActor *> weatherActors;  // 0x34
    TArrayNoInit<AActor *> staticAffectees;  // 0x40
    TArrayNoInit<FRainAccumObject> rainAccumObjects;  // 0x4c
    DWORD affectAllRainDropShaders : 1;  // 0x58
    TArrayNoInit<URainDropShader *> rainDropShaders;  // 0x5c
    TArrayNoInit<FWeatherInfo> weatherSequence;  // 0x68
    DWORD bGlobal : 1;  // 0x74
    FWeatherState curWeather;  // 0x78
    TArrayNoInit<URainDropShader *> visibleRainDropShaders;  // 0xd0
    INT lastWeatherIdx;  // 0xdc
    ALevelInfo *m_levelInfo;  // 0xe0
    FLOAT curRainDropNum;  // 0xe4
    FLinInterpol rainDropNumInterpol;  // 0xe8
    FLinInterpol weatherMaterInterpol;  // 0xf8
    TArrayNoInit<AActor *> dynamicAffectees;  // 0x108
    AActor *Owner;  // 0x114
    TArrayNoInit<FRainAccumObject> ed_lastRainAccumObjects;  // 0x118

    // The names of the functions are invented.
    void StartMaterTransit(AActor *Actor, BYTE Target, FLOAT Time, FLOAT Delay);    // 0x12ce10
    void StartMaterTransit(AActor *Actor);                                          // 0x12d270
    void RemoveAffectee(AActor *Actor);                                             // 0x12dbd0
    void SetWeatherFromIdx(INT Index, FLOAT Time);                                  // 0x12dbf0, as its script native
    void AddAffectee(AActor *Actor);                                                // 0x12e210

    DECLARE_LAZY_CLASS_IN(UWeather, L"Engine")
};

#endif // CAMPAIGN_ENGINE_WEATHER_H
