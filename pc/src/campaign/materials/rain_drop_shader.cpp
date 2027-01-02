// rain_drop_shader.cpp -- URainDropShader, rain drops that hit a surface and fade
#include "procedural_shaders.h"
#include "../actor/controllers.h"
#include "../engine/weather.h"
#include "../level/level.h"
#include "../math/app_math.h"
#include <float.h>
#include <math.h>
#include <stdlib.h>

// VIEW: part of UWeather, to be joined with engine/weather.h
class CWeatherShaders : public UWeather {
public:
    void AddVisibleShader(URainDropShader *Shader);         // 0x12e360, name invented
};

// URainDropShader::SpawnRainDrop: a new drop at a place of its own
void URainDropShader::SpawnRainDrop(INT Index)
{
    if (Index >= RainDrops.Num())
        RainDrops.AddZeroed(Index - RainDrops.Num() + 1);
    FRainDrop &Drop = RainDrops(Index);
    Drop.Age = rand() * (Lifetime.Max - Lifetime.Min) * (1.0f / RAND_MAX);
    Drop.Size = rand() * (RainDropSize.Max - RainDropSize.Min) * (1.0f / RAND_MAX) + RainDropSize.Min;
    Drop.PosX = rand() * (1.0f / RAND_MAX);
    Drop.PosY = rand() * (1.0f / RAND_MAX);
    Drop.Type = (INT)floor((FLOAT)rand() * FramesV * (1.0f / RAND_MAX));
    Drop.Type = Drop.Type == FramesV ? 0 : Drop.Type;
}

// URainDropShader::Prepare: lets the drops age and replaces those that are gone. Each weather of the level may change
// how many there are.
UBOOL URainDropShader::Prepare(UViewport *Viewport, FLOAT Time)
{
    FLOAT MaxAge = Max(Lifetime.Max, 0.0001f);
    FLOAT DeltaTime = Max(0.0f, Time - lastUpdateTime);
    lastUpdateTime = Time;
    if (Viewport && Viewport->Actor && Viewport->Actor->XLevel) {
        INT Count = Viewport->Actor->XLevel->Weathers.Num();
        for (INT i = 0; i < Count; i++)
            ((CWeatherShaders *)Viewport->Actor->XLevel->Weathers(i))->AddVisibleShader(this);
        TargetRainDropCount = Max(Min(TargetRainDropCount, MaxRainDropCount), 0);
    } else {
        TargetRainDropCount = Max(MaxRainDropCount, 0);
    }

    for (INT i = 0; i < ActiveRainDropCount;) {
        FRainDrop &Drop = RainDrops(i);
        Drop.Age += DeltaTime;
        if (Drop.Age >= MaxAge || Drop.Age < -FLT_EPSILON) {
            if (ActiveRainDropCount > TargetRainDropCount) {
                ActiveRainDropCount--;
                Drop = RainDrops(ActiveRainDropCount);
            } else {
                SpawnRainDrop(i);
                i++;
            }
        } else {
            i++;
        }
    }

    INT Missing = TargetRainDropCount - ActiveRainDropCount;
    if (Missing > 0) {
        INT First = ActiveRainDropCount;
        ActiveRainDropCount += Missing;
        if (ActiveRainDropCount > RainDrops.Num())
            RainDrops.AddZeroed(ActiveRainDropCount - RainDrops.Num());
        for (INT j = First; j < ActiveRainDropCount; j++)
            SpawnRainDrop(j);
    }
    return 1;
}

// URainDropShader::Draw: one picture of the drop's life for each drop
UBOOL URainDropShader::Draw(FRenderInterface *RI, UProceduralTexture *Texture)
{
    if (Texture && BaseTexture && RainDrops.Num()) {
        INT NumU = Max(FramesU, 1);
        INT NumV = Max(FramesV, 1);
        FLOAT MaxAge = Max(Lifetime.Max, 0.0001f);
        TArray<FProceduralLineVertex> Vertices(ActiveRainDropCount * 2);
        for (INT i = 0; i < ActiveRainDropCount; i++) {
            FRainDrop &Drop = RainDrops(i);
            INT Frame = (INT)floor(NumU * Drop.Age * (1.0f / MaxAge));
            Vertices(i * 2).Set(Drop.PosX - Drop.Size * 0.5f, Drop.PosY - Drop.Size * 0.5f, Frame / (FLOAT)NumU,
                                Drop.Type / (FLOAT)NumV);
            Vertices(i * 2 + 1).Set(Drop.PosX + Drop.Size * 0.5f, Drop.PosY + Drop.Size * 0.5f,
                                    (Frame + 1) / (FLOAT)NumU, (Drop.Type + 1) / (FLOAT)NumV);
        }
        Texture->BeginDraw(RI);
        Texture->ClearTarget(RI);
        Texture->DrawLines(RI, Vertices, (INT)BaseTexture, 1, 1);
        ((CProceduralTarget *)Texture)->FinishDraw(RI);
        return 1;
    }
    return 0;
}
