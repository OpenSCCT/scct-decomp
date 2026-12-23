#include "versus_mgm_contents.h"

void MgmChild::SetTime(FLOAT Seconds, INT MillisecondsPerFrame, bool bUpdate)
{
    EvaluateTime(Seconds, MillisecondsPerFrame, bUpdate);
    Content->SetTime(Seconds);
}

void MgmChild::Tick(FLOAT Seconds, FLOAT DeltaSeconds, INT MillisecondsPerFrame, bool bUpdate)
{
    EvaluateTime(Seconds, MillisecondsPerFrame, bUpdate);
    Content->Tick(Seconds, DeltaSeconds);
}
