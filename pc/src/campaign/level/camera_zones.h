// camera_zones.h -- the zones in which remote cameras of the player stand
#ifndef CAMPAIGN_LEVEL_CAMERA_ZONES_H
#define CAMPAIGN_LEVEL_CAMERA_ZONES_H

class AActor;

// Retail gives no names for these functions; all are invented.
void MarkCameraZone(AActor *Camera);    // 0x1945f0: sets the bit of the zone in which the camera stands
void ClearCameraZone(AActor *Camera);   // 0x194620: clears it
void RefreshCameraZones();              // 0x193090: asks for the new state

#endif // CAMPAIGN_LEVEL_CAMERA_ZONES_H
