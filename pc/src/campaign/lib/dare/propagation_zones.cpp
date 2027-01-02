// propagation_zones.cpp -- the library's interface for zones, openings and the listener
#include "propagation_manager.h"

// DPSP_LoadZone: makes a zone from its binary form
SNDZone *DPSP_LoadZone(const ZoneBinary *binary, unsigned long size)
{
    SoundSectionLock lock(GPropagationSection);

    if (GPropagation) {
        return GPropagation->LoadZone(binary, size);
    }
    return 0;
}

// DPSP_ReplaceOpeningId: gives a dynamic opening and its doors another number
int DPSP_ReplaceOpeningId(long id, long new_id)
{
    SoundSectionLock lock(GPropagationSection);

    if (GPropagation) {
        return GPropagation->ReplaceOpeningId(id, new_id);
    }
    return 0;
}

// DPSP_Update
int DPSP_Update()
{
    SoundSectionLock lock(GPropagationSection);

    if (GPropagation) {
        GPropagation->Update();
        return 1;
    }
    return 0;
}

// DPSP_UpdateSounds
void DPSP_UpdateSounds()
{
    SoundSectionLock lock(GPropagationSection);

    if (GPropagation) {
        GPropagation->UpdateSounds();
    }
}

// DPSP_GetPath: the points a sound of an object passes on its way to the listener
unsigned long DPSP_GetPath(void *object, PropagationCallbacks *callbacks, ZonePosition *points,
                 unsigned long count)
{
    SoundSectionLock lock(GPropagationSection);

    if (GPropagation) {
        return GPropagation->GetPath(object, callbacks, points, count);
    }
    return 0;
}

// DPSP_FindPath: how far it is from one position to another along the zones
int DPSP_FindPath(float x, float y, SNDZone *zone, float target_x, float target_y,
                  SNDZone *target_zone, float *distance, float *occlusion, void *openings,
                  unsigned long count)
{
    SoundSectionLock lock(GPropagationSection);

    if (GPropagation) {
        return GPropagation->FindPath(x, y, zone, target_x, target_y, target_zone, distance,
                                      occlusion, openings, count);
    }
    return 0;
}

// DPSP_GetZones: describes every zone
unsigned long DPSP_GetZones(ZoneDescription **zones)
{
    SoundSectionLock lock(GPropagationSection);

    if (GPropagation) {
        return GPropagation->GetZones(zones);
    }
    return 0;
}

// DPSP_FreeZones
void DPSP_FreeZones(ZoneDescription **zones, unsigned long count)
{
    SoundSectionLock lock(GPropagationSection);

    if (GPropagation) {
        GPropagation->FreeZones(zones, count);
    }
}

// DPSP_GetOpenings: describes every dynamic opening
unsigned long DPSP_GetOpenings(OpeningDescription **openings)
{
    SoundSectionLock lock(GPropagationSection);

    if (GPropagation) {
        return GPropagation->GetOpenings(openings);
    }
    return 0;
}

// DPSP_FreeOpenings
void DPSP_FreeOpenings(OpeningDescription **openings, unsigned long count)
{
    SoundSectionLock lock(GPropagationSection);

    if (GPropagation) {
        GPropagation->FreeOpenings(openings, count);
    }
}

// DPSP_GetListenerPosition
void DPSP_GetListenerPosition(ZonePosition *position, SNDZone **zone)
{
    SoundSectionLock lock(GPropagationSection);

    if (GPropagation) {
        GPropagation->GetListenerPosition(position, zone);
    }
}

// DPSP_GetListenerAxes
void DPSP_GetListenerAxes(ZonePosition *first, ZonePosition *second)
{
    SoundSectionLock lock(GPropagationSection);

    if (GPropagation) {
        GPropagation->GetListenerAxes(first, second);
    }
}

// DPSP_GetZoneCount
unsigned long DPSP_GetZoneCount()
{
    SoundSectionLock lock(GPropagationSection);

    if (GPropagation) {
        return GPropagation->GetZoneCount();
    }
    return 0;
}

// DPSP_Unk_10d68750
int DPSP_Unk_10d68750(long first, long second)
{
    SoundSectionLock lock(GPropagationSection);

    if (GPropagation) {
        return GPropagation->Unk_10d6c7e0(first, second);
    }
    return 0;
}

// DPSP_GetZoneBinarySize: the bytes that DPSP_WriteZone needs for a zone
unsigned long DPSP_GetZoneBinarySize(SNDZone *zone)
{
    SoundSectionLock lock(GPropagationSection);

    if (GPropagation) {
        if (zone) {
            return GPropagation->GetZoneBinarySize(zone);
        }
    }
    return 0;
}

// DPSP_WriteZone: writes the binary form of a zone
int DPSP_WriteZone(SNDZone *zone, ZoneBinary *binary, unsigned long size)
{
    SoundSectionLock lock(GPropagationSection);

    if (GPropagation) {
        return GPropagation->WriteZone(zone, binary, size);
    }
    return 0;
}
