// actor_rain.cpp -- how the material of an actor changes while rain falls on it, and after it
#include "../engine/weather.h"
#include "../level/level.h"
#include "actor.h"

// AActor::TouchRain: the actor enters one more area of rain. Without weather of its own the level lets the material
// turn wet within ten seconds.
void AActor::TouchRain(UWeather *Weather)
{
    nInRainCount++;
    if (!bIsInRain) {
        bIsInRain = 1;
        if (Weather) {
            Weather->StartMaterTransit(this);
        } else {
            if (nextMaterState != MS_rain) {
                materStateInterpol.Start(1.0f - materStateInterpol.GetValue(), 1.0f, 10.0f, 0.0f);
                prevMaterState = nextMaterState != MS_undefined ? nextMaterState : MS_normal;
                nextMaterState = MS_rain;
            }
            return;
        }
    }
    if (Weather) {
        Weather->AddAffectee(this);
    }
}

// AActor::UnTouchRain: the actor leaves an area of rain. When it was the last one the material dries.
void AActor::UnTouchRain(UWeather *Weather)
{
    if (--nInRainCount == 0) {
        bIsInRain = 0;
        FLOAT DryOffTime;
        if (Weather) {
            DryOffTime = Weather->DynObjectsDryOffTime;
        } else {
            DryOffTime = 10.0f;
        }
        if (nextMaterState == MS_rain) {
            if (Weather) {
                Weather->StartMaterTransit(this, MS_wet, 2.0f, 0.0f);
            } else {
                materStateInterpol.Start(1.0f - materStateInterpol.GetValue(), 1.0f, 2.0f, 0.0f);
                prevMaterState = nextMaterState;
                nextMaterState = MS_normal;
            }
            FMaterTransit Transit;
            Transit.materStateTarget = MS_normal;
            Transit.Time = DryOffTime;
            TArrayNoInit<FMaterTransit> &Pending = pendingMaterTransits;
            Pending.ArrayNum = 0;
            Pending.AddItem(Transit);
        } else if (nextMaterState != MS_normal) {
            if (Weather) {
                Weather->StartMaterTransit(this, MS_normal, DryOffTime, 0.0f);
            } else {
                materStateInterpol.Start(1.0f - materStateInterpol.GetValue(), 1.0f, DryOffTime, 0.0f);
                prevMaterState = nextMaterState;
                nextMaterState = MS_normal;
            }
        }
    }
    if (Weather) {
        Weather->RemoveAffectee(this);
    }
}

// AActor::TickWeather: lets the change of the material go on. When it is done the next one of those that wait begins.
void AActor::TickWeather(FLOAT DeltaTime, FWeatherState *State)
{
    if (nextMaterState != MS_undefined) {
        ALevelInfo *Info = GetLevel()->GetLevelInfo();
        if (Info && !Info->bForceMaterialState) {
            materStateInterpol.Advance(DeltaTime);
            if (pendingMaterTransits.Num() && materStateInterpol.m_elapsed >= materStateInterpol.m_time) {
                FMaterTransit &Next = pendingMaterTransits(0);
                prevMaterState = nextMaterState;
                nextMaterState = Next.materStateTarget;
                materStateInterpol.Start(0.0f, 1.0f, Next.Time, 0.0f);
                pendingMaterTransits.Remove(0);
            }
        }
    }
}
