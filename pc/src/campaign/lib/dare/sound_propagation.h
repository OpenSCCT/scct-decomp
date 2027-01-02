// sound_propagation.h -- the sounds, openings and zones between which sound is made to travel
#ifndef CAMPAIGN_LIB_DARE_SOUND_PROPAGATION_H
#define CAMPAIGN_LIB_DARE_SOUND_PROPAGATION_H

#include "sound3d_player.h"
#include "sound_lock.h"
#include "zone_geometry.h"

// The prefix DPSP comes from the library's messages. The other names of this file are invented.

long AddObjectType(const ObjectCallbacks *callbacks, const SndReal *volume);
void SetRollOffCallback(long object_type, GetRollOffCallback get_roll_off);
long PlayEventWithFade(void *object, long object_type, SoundEvent *event, long unused,
                       float fade_in, SND_tdeFadeType fade_type, long start);
void StopEventWithFade(long id, float time, SND_tdeFadeType fade_type);
void StopObjectWithFade(void *object, long object_type, float time, SND_tdeFadeType fade_type);
void PauseObjectWithFade(void *object, long object_type, float time, SND_tdeFadeType fade_type);
void ResumeObjectWithFade(void *object, long object_type, float time, SND_tdeFadeType fade_type);
int IsObjectPlaying(void *object, long object_type);
int IsEventPlaying(long id);
float GetPlayingTime(long id);
float ReadVolume(const SndReal *volume);
void WriteVolume(SndReal *volume, float value);
float ReadObjectVolume(void *object, long object_type);
void FadeVolumeOfObject(void *object, long object_type, float volume, float time,
                        SND_tdeFadeType fade_type);
void FadeVolumeOfType(long object_type, float volume, float time, SND_tdeFadeType fade_type);

struct ZoneBinary;
struct ZoneDescription;
struct OpeningDescription;

struct ZonePosition {
    float x;
    float y;
};

struct ZoneLocation {
    float x;
    float y;
    float height;
};

struct DynamicOcclusion {
    long count;
    struct {
        long id;
        float value;
    } openings[2];
};

// How the library asks the game for what it knows about an object.
struct PropagationCallbacks {
    void(__stdcall *get_location)(void *object, ZoneLocation *location, SNDZone **zone);
    VectorCallback get_speed;
    void(__stdcall *get_extras)(void *object, SoundEvent *event, float *pitch, float *pan,
                                float *volume);
    long(__stdcall *get_switch)(void *object, long id);
    long(__stdcall *get_layer)(void *object, long index, int is_switch);
    int(__stdcall *is_heard)(void *object, void *microphone);
    GetRollOffCallback get_roll_off;
    void(__stdcall *get_position)(void *object, ZoneLocation location, SNDZone *zone,
                                  FloatVector *position);
    void(__stdcall *get_openings)(void *object, DynamicOcclusion *occlusion);
};

typedef void(__stdcall *ListenerCallback)(ZonePosition *position, float *height, SNDZone **zone);
typedef void(__stdcall *AxesCallback)(ZonePosition *first, ZonePosition *second);

struct ListenerCallbacks {
    ListenerCallback get_location;
};

struct AxesCallbacks {
    AxesCallback get_axes;
};

// A place whose surroundings are looked up once and kept until it moves.
class SoundPoint {
public:
    SoundPoint()
        : nodes_valid(0), openings_valid(0), has_openings(0), has_nodes(0), node_zone(0)
    {
    }

    virtual void GetNodes(SNDZone *zone, NodeDistanceList *found);
    void GetOpenings(OpeningList *found);
    int IsVisible(SoundPoint *other);

    int nodes_valid;
    int openings_valid;
    int has_openings;
    int has_nodes;
    NodeDistanceList nodes;
    SNDZone *node_zone;
    OpeningList openings;
    PathNode position;
};

class SoundListener : public SoundPoint {
public:
    SoundListener()
    {
        moved = 0;
        zone = 0;
    }

    int moved;
    float height;
    SNDZone *zone;
};

// What waits for a sound's first path to be found.
enum WaitingEventType {
    WAITING_PLAY,
    WAITING_STOP,
    WAITING_STOP_OBJECT,
    WAITING_PAUSE,
    WAITING_RESUME
};

struct WaitingEvent {
    WaitingEventType type;
    long id;
    long handle;
    void *object;
    long object_type;
    SoundEvent *event;
    float fade;
    SND_tdeFadeType fade_type;
};

struct StartedEvent {
    long id;
    long handle;
};

// A growing array of pointers.
template <class T> class SoundArray {
public:
    SoundArray()
    {
        items = (T *)SND_fn_pvMallocSnd(0x20 * sizeof(T));
        capacity = 0x20;
        count = 0;
    }
    ~SoundArray()
    {
        SND_fn_vFreeSnd(items);
        capacity = 0;
        count = 0;
    }

    T &operator[](unsigned long index)
    {
        if (index < capacity) {
            if (index >= count) {
                count = index + 1;
            }
            return items[index];
        }
        capacity = index + 0x21;
        items = (T *)SND_fn_pvReAllocSnd(items, capacity * sizeof(T));
        count = index + 1;
        return items[index];
    }
    void Set(const T *source, unsigned long size)
    {
        if (size > capacity) {
            SND_fn_vFreeSnd(items);
            capacity = size + 0x20;
            count = size;
            items = (T *)SND_fn_pvMallocSnd(capacity * sizeof(T));
            SND_fn_vMemCopySnd(items, source, count * sizeof(T));
        } else {
            count = size;
            SND_fn_vMemCopySnd(items, source, size * sizeof(T));
        }
    }
    void Append(const SoundArray &other)
    {
        unsigned long size = other.count;

        if (capacity > count + size) {
            SND_fn_vMemCopySnd(items + count, other.items, size * sizeof(T));
            count += size;
        } else {
            capacity = count + size + 0x20;
            items = (T *)SND_fn_pvReAllocSnd(items, capacity * sizeof(T));
            SND_fn_vMemCopySnd(items + count, other.items, size * sizeof(T));
            count += size;
        }
    }
    SoundArray &operator=(const SoundArray &other);
    void Clear() { count = 0; }

    unsigned long count;
    unsigned long capacity;
    T *items;
};

// One of the game's objects, as far as its sounds travel through zones.
class TravellingSound : public SoundPoint {
public:
    TravellingSound();
    ~TravellingSound();
    void FlushEvents();
    void ForgetEndedEvents();
    void DeletePath();

    PathList<StartedEvent, const StartedEvent &> started;
    PathList<WaitingEvent> waiting;
    PropagationCallbacks *callbacks;
    void *game_object;
    float height;
    SNDZone *zone;
    float blend;
    int done;
    int moved;
    int unk_90;
    float obstruction;
    float distance;
    SoundArray<PathNode *> path;
    NodeList path_nodes;
    PathList<DynamicOpening *> path_openings;
    PathNode bend;
    float path_height;
    PathNode unk_0ec;
    float heard_x;
    float heard_y;
    float second_obstruction;
    float second_distance;
    SoundArray<PathNode *> second_path;
    PathList<DynamicOpening *> second_openings;
    PathNode second_bend;
    float second_height;
    float second_heard_x;
    float second_heard_y;
    int has_path;
    DynamicOpening *last_opening;
};

#endif
