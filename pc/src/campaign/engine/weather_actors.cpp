// weather_actors.cpp -- UWeather: the actors the weather changes
#include "../actor/actor.h"
#include "../level/primitive.h"
#include "weather.h"

// UWeather::StartMaterTransit: lets the material of an actor turn to another state within a time, from where it is now.
// The name is invented.
void UWeather::StartMaterTransit(AActor *Actor, BYTE Target, FLOAT Time, FLOAT Delay)
{
    if (Actor) {
        BYTE Previous = Actor->nextMaterState;
        if (Previous != Target) {
            FLOAT Start = 0.0f;
            FLOAT End = 1.0f;
            FLOAT TransitTime = 0.0f;
            FLOAT TransitDelay = 0.0f;
            FLOAT Current = Actor->materStateInterpol.GetValue();
            if (transitionOn) {
                TransitTime = Time;
                TransitDelay = Delay;
                if (Delay < 0.0f) {
                    TransitDelay = 0.0f;
                }
            }
            if (Current < 1.0f) {
                if (Target == Actor->prevMaterState) {
                    Start = 1.0f - Current;
                } else {
                    Start = Current;
                    Previous = Actor->prevMaterState;
                }
            }
            if (Owner && (Target == MS_wet || Target == MS_rain)) {
                Owner->GetRainAttenuation(Actor, &Delay);
                End = 1.0f - Delay;
            }
            Actor->materStateInterpol.Start(Start, End, TransitTime, TransitDelay);
            Actor->prevMaterState = Previous != MS_undefined ? Previous : MS_normal;
            Actor->nextMaterState = Target;
        }
    }
}

// UWeather::RemoveAffectee: the weather no longer changes the actor. The name is invented.
void UWeather::RemoveAffectee(AActor *Actor)
{
    if (Actor) {
        dynamicAffectees.RemoveItem(Actor);
    }
}

// UWeather::AddAffectee: the weather changes the actor from now on. The name is invented.
void UWeather::AddAffectee(AActor *Actor)
{
    if (Actor) {
        dynamicAffectees.AddUniqueItem(Actor);
    }
}
