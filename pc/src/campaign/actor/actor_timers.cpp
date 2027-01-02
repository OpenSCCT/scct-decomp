// actor_timers.cpp -- AActor: the timer of the scripts
#include "../engine/event_names.h"
#include "actor.h"

// AActor::UpdateTimers: calls the script's Timer when the time is over. The name is that of Versus.
void AActor::VirtualSlot110(FLOAT DeltaTime)
{
    if (TimerRate > 0.0f) {
        FLOAT Counter = DeltaTime + TimerCounter;
        TimerCounter = Counter;
        if (Counter >= TimerRate) {
            if (TimerRate > 0.0f) {
                INT Count = (INT)(Counter / TimerRate);
                TimerCounter = Counter - Count * TimerRate;
                if (Count && !bTimerLoop)
                    TimerRate = 0.0f;
            }
            eventTimer();
        }
    }
}
