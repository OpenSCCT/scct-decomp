// versus_sbase_presence_detector.cpp -- how the presence detector finds the attackers around it
#include "versus_sbase_defense_layout.h"

// ASPresDetector::DetectPawns: makes the scan heard and remembers up to two attackers within the
// radius that move faster than the detector's threshold and that nothing hides
UBOOL ASPresDetector::DetectPawns()
{
    INT Count = 0;
    if (bChaffed)
        return 0;
    fLastScanTime = Level->TimeSeconds;
    FLOAT MinSpeedSquared = VitesseMin * VitesseMin;
    for (AController *C = Level->ControllerList; C; C = C->nextController)
        if (C->bIsPlayer)
            C->CheckHearSound(this, 1, Snd_ScanPresDec,
                              FVector(1.0f, fDetectionRadius * 2.0f, 1.0f),
                              fDetectionRadius * 2.0f, 1, 0);
    for (INT i = 0; i < GetLevel()->Pawns.Num(); i++) {
        ASBasePawn *Pawn = (ASBasePawn *)GetLevel()->Pawns(i);
        if (!Pawn || !IsKindOf(Pawn, ASPawnAttaque::StaticClass()))
            continue;
        if ((Pawn->Location - Location).SizeSquared() < fDetectionRadius * fDetectionRadius) {
            FLOAT SpeedSquared;
            if (Pawn->Velocity.Z > 0.0f)
                SpeedSquared = Pawn->Velocity.SizeSquared();
            else
                SpeedSquared = Pawn->Velocity.X * Pawn->Velocity.X
                    + Pawn->Velocity.Y * Pawn->Velocity.Y;
            if (SpeedSquared > MinSpeedSquared) {
                FCheckResult Hit = TraceBone(Pawn->Location, Location, false, false);
                if (Hit.Actor == Pawn || (Hit.Time == 1.0f && !Hit.Actor)) {
                    DetectedPawn[Count++] = Pawn;
                    if (Count > 1)
                        return 1;
                }
            }
        }
    }
    return bool(Count > 0);
}

// Scaffolding for the link, not part of the unit.
UBOOL Driver_DetectPawns(ASPresDetector *Detector)
{
    return Detector->ASPresDetector::DetectPawns();
}
