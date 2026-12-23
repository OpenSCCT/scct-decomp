/* sndtimer.c -- timers. */

#include "sndtimer.h"
#include "sound_win32.h"
#include "../../../sound_memory.h"

/* Reads a timer */

/* SND_fn_fGetCurrentTime: the seconds since the timer was reset, pauses left out */
float __stdcall SND_fn_fGetCurrentTime(long lTimerId)
{
    const tdstSndTimer *pSndTimer = (const tdstSndTimer *)lTimerId;
    __int64 currentTick, frequency;
    __int64 deltaTick;
    if (!pSndTimer || pSndTimer == (const tdstSndTimer *)SND_TIMER_NONE
        || !QueryPerformanceFrequency(&frequency))
        return 0.0f;

    if (pSndTimer->bPaused) {
        deltaTick = pSndTimer->pauseTick - pSndTimer->initTick;
    } else {
        if (!QueryPerformanceCounter(&currentTick))
            return 0.0f;
        deltaTick = currentTick - pSndTimer->initTick;
    }
    return (float)deltaTick / (float)frequency;
}

/* Creates a sound timer */

/* SND_fn_lCreateTimer */
long __stdcall SND_fn_lCreateTimer(void)
{
    tdstSndTimer *pSndTimer = (tdstSndTimer *)SND_fn_pvMallocSnd(sizeof(tdstSndTimer));
    if (!pSndTimer) {
        return SND_TIMER_NONE;
    } else {
        if (!QueryPerformanceCounter(&pSndTimer->initTick)) {
            return SND_TIMER_NONE;
        } else {
            pSndTimer->bPaused = 0;
            return (long)pSndTimer;
        }
    }
}

/* Sound timer synchronization export */

/* SND_fn_vSynchroTimer */
void __stdcall SND_fn_vSynchroTimer(void)
{
}

/* Resumes a paused timer */

/* SND_fn_vResumeTimer: moves the timer's start forward by the time it was paused */
void __stdcall SND_fn_vResumeTimer(long lTimerId)
{
    tdstSndTimer *pSndTimer = (tdstSndTimer *)lTimerId;
    __int64 Current_tick;
    if (pSndTimer && pSndTimer != (tdstSndTimer *)SND_TIMER_NONE && pSndTimer->bPaused) {
        pSndTimer->bPaused = 0;
        if (QueryPerformanceCounter(&Current_tick))
            pSndTimer->initTick += Current_tick - pSndTimer->pauseTick;
    }
}

/* Destroys a timer */

/* SND_fn_vDestroyTimer */
void __stdcall SND_fn_vDestroyTimer(long lTimerId)
{
    tdstSndTimer *pSndTimer = (tdstSndTimer *)lTimerId;
    if (pSndTimer && pSndTimer != (tdstSndTimer *)SND_TIMER_NONE)
        SND_fn_vFreeSnd(pSndTimer);
}
