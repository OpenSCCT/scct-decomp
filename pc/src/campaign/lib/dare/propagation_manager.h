// propagation_manager.h -- the state of the library that has sounds travel through zones
#ifndef CAMPAIGN_LIB_DARE_PROPAGATION_MANAGER_H
#define CAMPAIGN_LIB_DARE_PROPAGATION_MANAGER_H

#include "sound_propagation.h"

// All names of this file are invented.

// How far apart two places have to be to count as different.
#define MOVED_DISTANCE 0.5f

#define CREATE_SUSPENDED 4
#define WAIT_TIMEOUT 0x102

extern "C" __declspec(dllimport) HANDLE __stdcall CreateThread(
    void *lpThreadAttributes, unsigned long dwStackSize,
    unsigned long(__stdcall *lpStartAddress)(void *), void *lpParameter,
    unsigned long dwCreationFlags, unsigned long *lpThreadId);
extern "C" __declspec(dllimport) unsigned long __stdcall ResumeThread(HANDLE hThread);

// A Win32 thread.
class SoundThread {
public:
    SoundThread() { handle = 0; }
    ~SoundThread()
    {
        if (handle) {
            CloseHandle(handle);
        }
    }

    int Start(unsigned long stack_size, unsigned long(__stdcall *function)(void *), void *argument)
    {
        unsigned long id;

        handle = CreateThread(0, stack_size, function, argument, CREATE_SUSPENDED, &id);
        return handle != 0;
    }
    void Resume() { ResumeThread(handle); }
    int Wait(unsigned long milliseconds)
    {
        if (WaitForSingleObject(handle, milliseconds) == WAIT_TIMEOUT) {
            return -1;
        }
        CloseHandle(handle);
        handle = 0;
        return 0;
    }

    HANDLE handle;
};

// The way from one dynamic opening to another.
struct OpeningRoute {
    OpeningRoute() {}

    float distance;
    int unk_04;
    PathList<DynamicOpening *> openings;
    NodeList nodes;
    NodeList unk_24;
    NodeList unk_34;
    OpeningList unk_44;
    int unk_54;
};

class PropagationManager {
public:
    PropagationManager();
    ~PropagationManager();

    void Update();
    void UpdateSounds();
    void StopAll();
    int UpdateListener();
    int UpdateSound(TravellingSound *sound);
    long NewEventId();
    SNDZone *LoadZone(const ZoneBinary *binary, unsigned long size);
    int ReplaceOpeningId(long id, long new_id);
    unsigned long GetPath(void *object, PropagationCallbacks *callbacks, ZonePosition *points,
                          unsigned long count);
    int FindPath(float x, float y, SNDZone *zone, float target_x, float target_y,
                 SNDZone *target_zone, float *distance, float *occlusion, void *openings,
                 unsigned long count);
    unsigned long GetZones(ZoneDescription **zones);
    void FreeZones(ZoneDescription **zones, unsigned long count);
    unsigned long GetOpenings(OpeningDescription **openings);
    void FreeOpenings(OpeningDescription **openings, unsigned long count);
    void GetListenerPosition(ZonePosition *position, SNDZone **zone);
    void GetListenerAxes(ZonePosition *first, ZonePosition *second);
    unsigned long GetZoneCount();
    int Unk_10d6c7e0(long first, long second);
    void Enable(int enabled);
    float GetLoad(unsigned long *count);
    long PlayEvent(void *object, PropagationCallbacks *callbacks, SoundEvent *event, float fade,
                   SND_tdeFadeType fade_type);
    void StopEvent(long id, float fade, SND_tdeFadeType fade_type);
    int IsPlaying(long id);
    int IsObjectActive(void *object, PropagationCallbacks *callbacks);
    float GetEventTime(long id);
    void PauseObject(void *object, PropagationCallbacks *callbacks, float fade,
                     SND_tdeFadeType fade_type);
    void ResumeObject(void *object, PropagationCallbacks *callbacks, float fade,
                      SND_tdeFadeType fade_type);
    void PauseType(PropagationCallbacks *callbacks, float fade, SND_tdeFadeType fade_type);
    void ResumeType(PropagationCallbacks *callbacks, float fade, SND_tdeFadeType fade_type);
    void StopObject(void *object, PropagationCallbacks *callbacks, float fade,
                    SND_tdeFadeType fade_type);
    void StopType(PropagationCallbacks *callbacks, float fade, SND_tdeFadeType fade_type);
    void SetObjectVolume(void *object, PropagationCallbacks *callbacks, float volume, float fade,
                         SND_tdeFadeType fade_type);
    float GetObjectVolume(void *object, PropagationCallbacks *callbacks);
    void SetTypeVolume(float volume, float fade, SND_tdeFadeType fade_type);
    void SetVolume(float value);
    float GetVolume();
    float SetDistancePerAngle(float distance);
    float SetUpdateRate(float rate);
    unsigned long GetZoneBinarySize(SNDZone *zone);
    int WriteZone(SNDZone *zone, ZoneBinary *binary, unsigned long size);

    TravellingSound *FindSound(void *object, PropagationCallbacks *callbacks) const;
    TravellingSound *AddSound(void *object, PropagationCallbacks *callbacks);
    int FindWaitingEvent(long id, TravellingSound **sound,
                         PathList<WaitingEvent>::Node **position);
    long FindStartedEvent(long id, TravellingSound **sound,
                          PathList<StartedEvent, const StartedEvent &>::Node **position);
    void AddOpening(DynamicOpening *opening);
    int FindDoor(long opening_id, SNDZone **zone) const;
    int CopySound(TravellingSound *sound, int direction, PathList<TravellingSound *>::Node *node);
    int GetNextSound(TravellingSound *sound);
    void FindWay(TravellingSound *sound);
    void FindLongWay(TravellingSound *sound);
    void UpdateObstruction(TravellingSound *sound);
    int IsInSight(TravellingSound *sound);
    void AddDoor(ZoneDoor *door, PathList<ZoneDoor *> *doors);
    float GetPathOcclusion(SoundArray<PathNode *> *path, PathList<ZoneDoor *> *doors);
    float GetHeightAt(DynamicOpening *opening, SoundArray<PathNode *> *path, unsigned long index,
                      float height, float distance);
    void Work();

    SoundListener listener;
    SoundListener heard_listener;
    int unk_0d0;
    int unk_0d4;
    long object_type;
    SndReal *volume;
    int unk_0e0;
    int enabled;
    float distance_per_angle;
    SndReal period;
    long timer;
    int stopping;
    SoundThread thread;
    float cycle_time;
    float work_time;
    ObjectCallbacks callbacks;
    GetRollOffCallback get_roll_off;
    ListenerCallback listener_callback;
    AxesCallback axes_callback;
    PathList<TravellingSound *> sounds;
    PathList<PropagationCallbacks *> types;
    PathList<SNDZone *> zones;
    OpeningList openings;
    unsigned long route_count;
    OpeningRoute **routes;
    SoundSection *work_section;
    long last_event_id;
};

extern PropagationManager *GPropagation;
extern SoundSection *GPropagationSection;

#endif
