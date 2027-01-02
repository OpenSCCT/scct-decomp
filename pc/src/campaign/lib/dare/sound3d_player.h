// sound3d_player.h -- the playing sound events of the game's objects (sound3d.c)
#ifndef CAMPAIGN_LIB_DARE_SOUND3D_PLAYER_H
#define CAMPAIGN_LIB_DARE_SOUND3D_PLAYER_H

#include "linked_list.h"
#include "sound_library.h"
#include "project_info.h"
#include "resource_voice.h"
#include "synth_player.h"
#include "voice_param.h"

extern "C" {
#include "bank_layout.h"
#include "snddata.h"
#include "sndstr.h"

void __stdcall SND_fn_vInitThreadSnd(void);
void __stdcall SND_fn_vDesInitThreadSnd(void);
void __stdcall SND_fn_vInitErrorSnd(unsigned long value);
int __stdcall SND_fn_bInitMallocSnd(void);
void __stdcall SND_fn_vDesInitMallocSnd(void);
}

// No symbol names the types, functions and members of this file: the names are invented. The bytes give the layout.

#define FLOAT_TO_REAL(value) ((SndReal)((value) * 65536.0f))
#define REAL_TO_FLOAT(value) ((float)(value) * (1.0f / 65536.0f))

#define NO_SUB_OBJECT (-1)
#define NO_OBJECT ((void *)-1)
#define DEFAULT_TIME (-1 * 65536)
#define UNKNOWN_TIME (-2 * 65536)
#define SELECTOR_COUNT 10

struct FloatVector {
    float x;
    float y;
    float z;
};

struct FloatRollOff {
    float saturation;
    float background;
    float transition;
    float inaudible;
};

enum SoundEventType {
    EVENT_PLAY = 1,
    EVENT_STOP,
    EVENT_STOP_ALL,
    EVENT_STOP_AND_GO,
    EVENT_PLAY_PITCHED,
    EVENT_PLAY_VOLUME,
    EVENT_PLAY_PANNED,
    EVENT_CHANGE_THEME,
    EVENT_PLAY_ALL_EXTRAS,
    EVENT_CHANGE_VOLUME,
    EVENT_SWITCH
};

struct SoundEvent;

struct EventChoice {
    unsigned long event_id;
    long value;
};

struct SoundEvent {
    unsigned long id;
    long type;
    union {
        struct {
            tdstBlockResourceMem *resource;
            SndReal period;
            SndReal pitch;
            SndReal fade_in;
            SND_tdeFadeType fade_type;
            RollOffParam roll_off;
        } play;
        struct {
            SoundEvent *stopped;
            SndReal fade_out;
            SND_tdeFadeType fade_type;
        } stop;
        struct {
            void *object;
            long object_type;
            SndReal fade_out;
            SND_tdeFadeType fade_type;
        } stop_object;
        struct {
            SndReal fade_out;
            SND_tdeFadeType fade_type;
        } stop_all;
        struct {
            SoundEvent *stopped;
            SoundEvent *started;
            SndReal fade;
            SND_tdeFadeType fade_type;
            int no_wait;
            int stop_all;
        } stop_and_go;
        struct {
            tdstBlockResourceMem *resource;
            SndReal coefficient;
            SndReal offset;
            SndReal period;
            RollOffParam roll_off;
            SndReal fade_in;
            SND_tdeFadeType fade_type;
        } extra;
        struct {
            tdstBlockResourceMem *resource;
            long pitch;
            long volume;
            long pan;
            RollOffParam roll_off;
            SndReal fade_in;
            SND_tdeFadeType fade_type;
        } extras;
        struct {
            void *theme;
        } theme;
        struct {
            int for_type;
            SndReal volume;
            SndReal fade;
            SND_tdeFadeType fade_type;
            long group;
            long group_value;
        } volume;
        struct {
            int follow_switch;
            long switch_id;
            SoundEvent *default_event;
            const EventChoice *choices;
            long choice_count;
        } selection;
    };
    void *owner;
    int can_fade_out;
    int is_loop;
    int has_selectors;
    long priority;
    int has_doppler;
    int loaded;
    int has_position;
    long synth_kind;
    long unk_54;
    unsigned long layers;
    unsigned long layer_switches;
    unsigned long first_selectors;
    unsigned long selectors;
};

typedef void(__stdcall *VectorCallback)(void *object, FloatVector *vector);
typedef void(__stdcall *SynthCallback)(void *object, SynthParam *param);

struct ObjectCallbacks {
    VectorCallback get_position;
    VectorCallback get_speed;
    void(__stdcall *get_extras)(void *object, SoundEvent *event, float *pitch, float *pan, float *volume);
    long(__stdcall *get_switch)(void *object, long id);
    long(__stdcall *get_layer)(void *object, long index, int is_switch);
    int(__stdcall *get_occlusion)(void *object, OcclusionParam *occlusion);
    int(__stdcall *is_heard)(void *object, void *microphone);
    VectorCallback get_axis_x;
    VectorCallback get_axis_y;
    VectorCallback get_axis_z;
};

struct SubObjectCallbacks {
    void(__stdcall *get_position)(void *object, long sub_object, FloatVector *vector);
    void(__stdcall *get_speed)(void *object, long sub_object, FloatVector *vector);
    int(__stdcall *exists)(void *object, long sub_object);
    int in_world;
};

struct SynthCallbacks {
    SynthCallback impact;
    SynthCallback rolling;
    SynthCallback scraping;
};

struct MicrophoneCallbacks {
    VectorCallback get_position;
    VectorCallback get_speed;
    VectorCallback get_normal;
    VectorCallback get_tangent;
};

enum FadeDirection { FADE_NONE, FADE_UP, FADE_DOWN };

struct Fade {
    long state;
    long timer;
    SndReal duration;
    SndReal elapsed;
    SND_tdeFadeType type;
    int paused;
};

struct VolumeFade {
    SndReal from;
    SndReal volume;
    Fade fade;
};

// The volume the game gave one object.
struct ObjectVolume {
    void *object;
    VolumeFade volume;
    ObjectVolume *next;
    ObjectVolume *previous;
    LinkedList<ObjectVolume> *list;
};

typedef int(__stdcall *GetRollOffCallback)(void *object, FloatRollOff *roll_off);

struct ObjectType {
    ObjectCallbacks callbacks;
    SubObjectCallbacks sub_callbacks;
    const SndReal *volume;
    void *unk_3c;
    GetRollOffCallback get_roll_off;
    SynthCallbacks synth;
    const SoundEvent *last_event;
    VolumeFade fade;
    LinkedList<ObjectVolume> object_volumes;
};

struct EventId {
    long id;
    EventId *next;
    EventId *previous;
    LinkedList<EventId> *list;
};

enum PlayingEventKind { PLAYING_RESOURCE = 1, PLAYING_SWITCH, PLAYING_STOP_AND_GO };
enum SynthKind { SYNTH_NONE, SYNTH_IMPACT, SYNTH_ROLLING, SYNTH_SCRAPING, SYNTH_STOP_ROLLING, SYNTH_STOP_SCRAPING };
enum PauseState { PAUSE_NONE, PAUSE_RESUMING, PAUSE_PAUSING };

struct PlayingEvent {
    int forget_volume;
    int active;
    int stopping;
    SoundEvent *event;
    long sub_object;
    void *object;
    long object_type;
    long id;
    long kind;
    union {
        struct {
            long priority;
            ResourceVoice *voice;
            SndReal pitch;
            tdstBlockResourceMem *resource;
            Fade fade_in;
            Fade fade_out;
            long synth_id;
            long synth_kind;
        } sound;
        struct {
            long value;
            PlayingEvent *playing;
        } selection;
        struct {
            LinkedList<EventId> stopped;
            PlayingEvent *playing;
        } stop_and_go;
    };
    PlayingEvent *next;
    PlayingEvent *previous;
    LinkedList<PlayingEvent> *list;
    int selectors_read;
    Fade pause;
    long pause_count;
    int resume_requested;
};

struct Microphone {
    void *id;
    Microphone *next;
    Microphone *previous;
    LinkedList<Microphone> *list;
};

// guess: an item without contents that the game can only create and count
struct SpareItem {
    long value;
    SpareItem *next;
    SpareItem *previous;
    LinkedList<SpareItem> *list;
};

struct EventInfo {
    unsigned long wanted;
    long event_class;
    int loaded;
    long errors;
};

struct SoundParameters {
    float pitch;
    float volume;
    unsigned char pan;
};

#define NO_START 0xfff
#define MAX_MICROPHONES 1
#define NO_MICROPHONE ((Microphone *)-1)

extern MultiLayerControl GLayerParam;
extern LinkedList<SpareItem> GSpareItems;
extern LinkedList<Microphone> GMicrophones;
extern LinkedList<PlayingEvent> GPlayingEvents;
extern int GEventsDisabled;
extern long GNextDisabledEvent;
extern long GMicrophoneCount;
extern long GSpareItemCount;
extern MicrophoneCallbacks GMicrophoneCallbacks;
extern int GSoundInitialized;
extern int GRendererStarted;
extern long GNextSynthId;
extern int GSynchronizing;
extern ObjectCallbacks GDefaultObjectCallbacks;
extern SubObjectCallbacks GDefaultSubObjectCallbacks;
extern int GDopplerForAll;
extern const char *GRollOffErrors[6];

void SetRendererDoppler(SndReal factor);
void SetRendererRollOff(const RollOffParam *roll_off);
int ReadDecimal(const char *text);

void InitBanks(const SoundSettings *settings);
void FreeBanks();
int CloseProject();
int InitFileTables();
void GetEngineVersion(int *major, int *minor, int *build);
void SynchronizeSound();
void InitSynthPlayer();
void StopStreams();
void CloseFiles();

SndReal GetRandomReal(SndReal range);
SndReal InterpolateVolume(SndReal position, long fade_type, SndReal from, SndReal to);

#endif
