// controller_hearing.cpp -- AController::CanHearSound: how loud a sound still is where the
// controller stands

extern "C" double __cdecl pow(double Base, double Power);
#pragma intrinsic(pow)

#include "controller_hearing.h"
#include "../sound/sound_radius.h"

// AController::CanHearSound: whether a sound made by SoundMaker reaches HearSource. Without a clear
// line the radius shrinks with the number of zones between the two.
UBOOL AController::CanHearSound(const FVector &HearSource, AActor *SoundMaker, FLOAT Radius)
{
    if (!GetLevel()->CheckSoundOcclusion(SoundMaker->SoundOcclusion, SoundMaker->Location,
                                         HearSource, SoundMaker)) {
        FPointRegion HearRegion = GetLevel()->Model->PointRegion((AZoneInfo *)Level, HearSource);
        FPointRegion SoundRegion =
            GetLevel()->Model->PointRegion((AZoneInfo *)Level, SoundMaker->Location);
        AMover *Mover = Cast<AMover>(SoundMaker);
        if (SoundRegion.ZoneNumber == 0 && Mover)
            SoundRegion = GetLevel()->Model->PointRegion(
                (AZoneInfo *)Level, Mover->BasePos + Mover->KeyPos[Mover->KeyNum]);
        Radius *= GetLevel()->ZoneAttenuation(HearRegion.ZoneNumber, SoundRegion.ZoneNumber, 0.8f);
    }
    return (HearSource - SoundMaker->Location).SizeSquared() < Square(GSoundRadiusScale * Radius);
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);

void Driver_CanHearSound(AController *Controller, AActor *Viewer, AActor *SoundMaker, FLOAT Radius)
{
    Escape((void *)Controller->CanHearSound(Viewer->Location, SoundMaker, Radius));
    Escape((void *)Controller->CanHearSound(SoundMaker->Location, Viewer, Radius + 1.f));
}
