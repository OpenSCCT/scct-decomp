// versus_sbase_presence_tick.cpp -- what the presence detector does in every frame
#include "versus_sbase_presence_tick.h"

enum { HUDMSG_Detected = 1, GAMEMSG_PresenceDetected = 254, TEAM_Defense = 1 };  // names invented

// ASPresDetector::Tick: scans at every DetectionPeriod, tells the detected players and the guards of
// a new detection, and forgets it after fWarningDuration
UBOOL ASPresDetector::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    if (!AActor::Tick(DeltaTime, TickType))
        return 0;
    bDamageable = !bDetected;
    if (InteractionObj) {
        if (bDetected) {
            if (!InteractionObj->bPresenceDetected && fDetectionTime > 0.0f
                && fWarningDuration + fDetectionTime >= GetLevel()->TimeSeconds)
                InteractionObj->eventChangePresenceDetected(1);
        } else if (InteractionObj->bPresenceDetected
                   && fDetectionTime + fWarningDuration < GetLevel()->TimeSeconds) {
            InteractionObj->eventChangePresenceDetected(0);
        }
    }
    if (Role == ROLE_Authority) {
        ASBasePawn *First = DetectedPawn[0];
        ASBasePawn *Second = DetectedPawn[1];
        if ((DetectionPeriod == 0.0f || fLastScanTime + DetectionPeriod < Level->TimeSeconds)
            && DetectPawns()) {
            bool bNewPawn = false;
            if (First != DetectedPawn[0] && DetectedPawn[0]) {
                bNewPawn = true;
                ((ASPlayerController *)DetectedPawn[0]->Controller)
                    ->eventAddMessageOnHud(HUDMSG_Detected);
            }
            if (Second != DetectedPawn[1] && DetectedPawn[1]) {
                bNewPawn = true;
                ((ASPlayerController *)DetectedPawn[1]->Controller)
                    ->eventAddMessageOnHud(HUDMSG_Detected);
            }
            if (bNewPawn) {
                eventAddOnHud();
                ((ASGameInfo *)Level->Game)
                    ->eventBroadcastTeamLocalizedMessage(TEAM_Defense, ASGameMessages::StaticClass(),
                                                         GAMEMSG_PresenceDetected, 0, 0, 0);
            }
            fDetectionTime = GetLevel()->TimeSeconds;
            bDetected = 1;
        } else if ((DetectedPawn[0] || DetectedPawn[1])
                   && GetLevel()->TimeSeconds - fDetectionTime > fWarningDuration) {
            DetectedPawn[0] = 0;
            DetectedPawn[1] = 0;
            eventRemoveFromHud();
            bDetected = 0;
        }
    }
    return 1;
}
