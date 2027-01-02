// coop_steps.cpp -- the steps that both stations of the co-op session take together
#include <stdlib.h>

#include "session_object_views.h"

// GetCoopRandomFloat (0x5b9d0): a random number from 0 to 1, the same on both stations. The name is
// invented.
FLOAT GetCoopRandomFloat()
{
    if (GCoopGame && GCoopSteps)
        return GCoopSteps->GetRandomFloat(32767.0f) * (1.0f / RAND_MAX);
    return rand() * (1.0f / RAND_MAX);
}

// GetCoopRandomNumber (0x5ba10): a random number up to 32767, the same on both stations. The name
// is invented.
INT GetCoopRandomNumber()
{
    if (GCoopGame && GCoopSteps)
        return GCoopSteps->GetRandomNumber(RAND_MAX);
    return rand();
}

// GetCoopFrameTime (0x5ba40): the length of a step of the co-op game. The name is invented.
FLOAT GetCoopFrameTime()
{
    if (!GCoopSteps)
        GFrameTimeSource = GetDefaultFrameTime;
    return GFrameTimeSource();
}

// GetStepLength (0x5ced0): the length of a step of the co-op session in seconds. The name is
// invented.
FLOAT GetStepLength()
{
    return 1.0f / GetCoopSteps()->StepsPerSecond;
}

// StartCoopSteps (0x5dee0): starts the steps of the co-op session. The name is invented.
UBOOL StartCoopSteps(INT Stations, INT Rate, INT Unused3, INT Unused4)
{
    GCoopSteps = GetCoopSteps();
    if (!GCoopSteps)
        return 0;
    GUnk_111f5558 = 0;
    FRandomSource Source;
    Source.Frand = GetCoopRandomFloat;
    Source.Rand = GetCoopRandomNumber;
    appSetRandomSource(Source);
    if (GCoopSteps->Start(Stations, Rate))
        GCoopSteps->SetMode(2);
    if (Stations > 1)
        GCoopFlags |= 1;
    return GCoopSteps->State != 0;
}

// EndCoopFrame (0x5df70): ends a step of the co-op game. The name is invented.
void EndCoopFrame()
{
    if (GCoopGame) {
        CoopSteps *Steps = GCoopSteps;
        if (Steps) {
            GUnk_111f5590 = 1;
            Steps->EndStep(Quazal::Clock::GetLocalTime());
        }
    }
}

// GetCoopTime (0x5dfc0): the time of the current step in milliseconds. The name is invented.
DWORD GetCoopTime()
{
    if (GCoopGame && GCoopSteps)
        return (DWORD)(unsigned __int64)GCoopSteps->GetTime();
    return 0;
}
