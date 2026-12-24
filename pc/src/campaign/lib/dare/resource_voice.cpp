// resource_voice.cpp -- plays, loads and unloads a sound resource of any type

#include "resource_players.h"

#include <stdio.h>

#define VOICE_COUNT 256


// What the resource player calls for each type.
struct ResourceCalls {
    void (*pause)(void *player);
    void (*resume)(void *player);
    int (*update)(void *player, const VoiceParam *param, const MultiLayerControl *control);
    void (*stop)(void *player);
    long (*get_time)(void *player);
    int (*is_active)(void *player);
};

// A resource whose data is on its way.
struct ResourceLoad {
    tdstBlockResourceMem *resource;
    long request;
    int finished;
};

#define NO_REQUEST (-1)
#define NO_LOAD ((ResourceLoad *)-1)

enum LoadState { LOAD_INVALID = 0, LOAD_FAILED = 1, LOAD_PENDING = 2, LOAD_FINISHED = 3 };

extern ResourceCalls GResourceCalls[];
extern ResourceVoice GResourceVoices[VOICE_COUNT];
extern int GRendererStarted;
extern int GResourcesReady;

// NewResourceVoice: takes a free voice
ResourceVoice *NewResourceVoice()
{
    long i;

    for (i = 0; i < VOICE_COUNT; i++) {
        if (GResourceVoices[i].finished) {
            break;
        }
    }
    if (i == VOICE_COUNT) {
        SND_fn_vDisplayErrorEx(E_uwSndTooManyVoices, "", 3);
        return NO_VOICE;
    }
    ResourceVoice *voice = &GResourceVoices[i];
    GResourceVoices[i].magic = VOICE_MAGIC;
    GResourceVoices[i].started = 1;
    GResourceVoices[i].finished = 0;
    GResourceVoices[i].unk_08 = 1;
    GResourceVoices[i].player = NO_VOICE;
    return voice;
}

// StartResourceVoice: gives the voice its player or frees it when there is none
ResourceVoice *StartResourceVoice(ResourceVoice *voice, void *player, tdstBlockResourceMem *resource,
                                  int is_transition)
{
    if (player != NO_VOICE) {
        voice->player = player;
        voice->resource = resource;
        voice->started = 1;
        voice->finished = 0;
        voice->unk_08 = 0;
        voice->is_transition = is_transition;
        voice->paused = 0;
        return voice;
    }
    voice->magic = 0;
    voice->finished = 1;
    return NO_VOICE;
}

// LoadResource: builds the resource from the data of a bank
int LoadResource(const tdstBlockResourceDisk *disk, tdstBlockResourceMem *resource, void *file, unsigned char *data)
{
    int loaded;

    resource->eType = disk->eType;
    switch (disk->eType) {
    case TYPE_SWITCH:
        loaded = LoadSwitch((const SwitchResourceDisk *)disk, (SwitchResource *)resource, data);
        break;
    case TYPE_THEME:
        loaded = LoadTheme((const ThemeResourceDisk *)disk, (ThemeResource *)resource, data);
        break;
    case TYPE_RANDOM:
        loaded = LoadRandom((const RandomResourceDisk *)disk, (RandomResource *)resource, data);
        break;
    case TYPE_MULTITRACK:
        loaded = LoadMultiTrack(disk, resource, file, data);
        break;
    case TYPE_MULTI_LAYER:
        loaded = LoadMultiLayer((const MultiLayerResourceDisk *)disk, (MultiLayerResource *)resource, data);
        break;
    case TYPE_SEQUENCE:
        loaded = LoadSequence((const SequenceResourceDisk *)disk, (SequenceResource *)resource, data);
        break;
    case TYPE_SILENCE:
        loaded = LoadSilence(disk, resource, file);
        break;
    case TYPE_SYNTH:
        loaded = GetSynth()->Load(disk, resource, data);
        break;
    default:
        loaded = 0;
        SND_fn_vDisplayError(E_uwSndInvalidTypeOfResource, "");
        break;
    }
    resource->bIsLoaded = loaded;
    return loaded;
}

// StartResourceLoad: begins to load a resource
ResourceLoad *StartResourceLoad(const tdstBlockResourceDisk *disk, tdstBlockResourceMem *resource, void *file,
                                unsigned char *data)
{
    ResourceLoad *load = (ResourceLoad *)SND_fn_pvMallocSnd(sizeof(ResourceLoad));

    if (!load) {
        SND_fn_vDisplayErrorEx(E_uwSndMemoryAllocError, "Problem while Allocating memory.", 3);
        return NO_LOAD;
    }
    load->resource = resource;
    load->finished = 0;
    load->request = NO_REQUEST;
    if (disk->eType == TYPE_SAMPLE) {
        resource->eType = TYPE_SAMPLE;
        load->request = RequestSampleLoad(disk, resource, file, data);
        if (load->request == NO_REQUEST) {
            SND_fn_vFreeSnd(load);
            return NO_LOAD;
        }
    } else {
        if (!LoadResource(disk, resource, file, data)) {
            SND_fn_vFreeSnd(load);
            return NO_LOAD;
        }
        load->finished = 1;
    }
    return load;
}

// UpdateResourceLoad: tells how far the load is and ends it when it is done
int UpdateResourceLoad(ResourceLoad *load)
{
    if (!load || load == NO_LOAD) {
        return LOAD_INVALID;
    }
    if (!load->finished) {
        int state = GetSampleLoadState(load->request);
        if (state != LOAD_PENDING) {
            if (state == LOAD_FINISHED) {
                load->resource->bIsLoaded = 1;
            } else {
                load->resource->bIsLoaded = 0;
            }
            SND_fn_vFreeSnd(load);
        }
        return state;
    }
    SND_fn_vFreeSnd(load);
    return LOAD_FINISHED;
}

// SND_fn_vStopBeforeUnLoadResSnd: stops every voice that plays the resource
extern "C" void __stdcall SND_fn_vStopBeforeUnLoadResSnd(tdstBlockResourceMem *resource)
{
    if (GResourcesReady) {
        for (long i = 0; i < VOICE_COUNT; i++) {
            ResourceVoice *voice = &GResourceVoices[i];
            if (!voice->finished && voice->resource == resource && voice->started && !voice->is_transition) {
                char message[1024] = "";
                sprintf(message, "WARNING: Resource 0x%x needed to be stopped because an unload needs to be done. The "
                                 "gamedata should be modified so that never happens again.",
                        voice->resource->Id);
                SND_fn_vDisplayError(E_uwSndGenericWarning, message);
                GResourceCalls[voice->resource->eType].stop(voice->player);
                voice->started = 0;
            }
        }
        GetSynth()->StopSounds(resource);
    }
}

// ResetResourceVoices: frees every voice
void ResetResourceVoices()
{
    for (long i = 0; i < VOICE_COUNT; i++) {
        GResourceVoices[i].finished = 1;
        GResourceVoices[i].magic = 0;
    }
}

// InitResources: starts the renderer and the players of the resources
int InitResources(void *settings)
{
    RollOffParam rolloff;

    ResetResourceVoices();
    GRendererStarted = StartRenderer(settings);
    SND_fn_vGetDefaultRollOff(&rolloff);
    SetRendererRollOff(&rolloff);
    InitThemes();
    InitMultiTracks();
    InitSequences();
    GResourcesReady = 1;
    return GRendererStarted;
}

// GetResourceState: 0 when it is not loaded, 2 when it repeats without end, else 1
int GetResourceState(tdstBlockResourceMem *resource)
{
    if (resource->bIsLoaded) {
        switch (resource->eType) {
        case TYPE_SAMPLE:
            return GetSampleState(resource);
        case TYPE_SEQUENCE:
            return GetSequenceState((SequenceResource *)resource);
        case TYPE_SWITCH:
            return GetSwitchState((SwitchResource *)resource);
        case TYPE_RANDOM:
            return GetRandomState((RandomResource *)resource);
        case TYPE_THEME:
            return GetThemeState((ThemeResource *)resource);
        case TYPE_MULTITRACK:
            return GetMultiTrackState(resource);
        case TYPE_MULTI_LAYER:
            return GetMultiLayerState((MultiLayerResource *)resource);
        case TYPE_SILENCE:
            return GetSilenceState(resource);
        case TYPE_SYNTH:
            return GetSynth()->GetState(resource);
        }
    }
    return 0;
}

#define ERRORS_NOT_LOADED 0x4c4b400

// AddResourceErrors: collects what is wrong with the resource and those it is made of
void AddResourceErrors(tdstBlockResourceMem *resource, long *errors)
{
    if (!resource->bIsLoaded) {
        *errors |= ERRORS_NOT_LOADED;
    }
    switch (resource->eType) {
    case TYPE_SAMPLE:
        AddSampleErrors(resource, errors);
        break;
    case TYPE_SEQUENCE:
        AddSequenceErrors((SequenceResource *)resource, errors);
        break;
    case TYPE_SWITCH:
        AddSwitchErrors((SwitchResource *)resource, errors);
        break;
    case TYPE_RANDOM:
        AddRandomErrors((RandomResource *)resource, errors);
        break;
    case TYPE_THEME:
        AddThemeErrors((ThemeResource *)resource, errors);
        break;
    case TYPE_MULTITRACK:
        AddMultiTrackErrors(resource, errors);
        break;
    case TYPE_MULTI_LAYER:
        AddMultiLayerErrors((MultiLayerResource *)resource, errors);
        break;
    case TYPE_SILENCE:
        AddSilenceErrors(resource, errors);
        break;
    case TYPE_SYNTH:
        GetSynth()->AddErrors(resource, errors);
        break;
    default:
        *errors |= ERRORS_NOT_LOADED;
        break;
    }
}

// PlayResource: starts a resource of any type
ResourceVoice *PlayResource(tdstBlockResourceMem *resource, long start, const VoiceParam *param, void *owner, long priority,
                            const MultiLayerControl *control)
{
    void *player;

    if (!resource->bIsLoaded) {
        char message[128] = "";
        sprintf(message, "The sound resource 0x%x is not loaded.", resource->Id);
        SND_fn_vDisplayErrorEx(E_uwSndGenericWarning, message, 3);
        return NO_VOICE;
    }
    ResourceVoice *voice = NewResourceVoice();
    if (voice == NO_VOICE) {
        return NO_VOICE;
    }
    switch (resource->eType) {
    case TYPE_SAMPLE:
        player = PlaySample(resource, param, owner, priority);
        break;
    case TYPE_THEME:
        player = PlayTheme(start, (ThemeResource *)resource, param, owner, priority);
        break;
    case TYPE_RANDOM:
        player = PlayRandom(start, (RandomResource *)resource, param, owner, priority, control);
        break;
    case TYPE_SWITCH:
        player = PlaySwitch(start, (SwitchResource *)resource, param, owner, priority, control);
        break;
    case TYPE_MULTITRACK:
        player = PlayMultiTrack(resource, param, owner, priority);
        break;
    case TYPE_MULTI_LAYER:
        player = PlayMultiLayer((MultiLayerResource *)resource, param, owner, priority, control);
        break;
    case TYPE_SEQUENCE:
        player = PlaySequence((SequenceResource *)resource, param, owner, priority, control);
        break;
    case TYPE_SILENCE:
        player = PlaySilence(resource, param, owner, priority);
        break;
    case TYPE_SYNTH:
        SND_fn_vDisplayError(E_uwSndInvalidDynParamForResource,
                             "Synth resource must receive excitation type at launch of request.");
        player = NO_VOICE;
        break;
    default:
        SND_fn_vDisplayError(E_uwSndInvalidTypeOfResource, "Invalid type of ressource in SND_fn_vPlaySnd");
        player = NO_VOICE;
        break;
    }
    return StartResourceVoice(voice, player, resource, 0);
}

// UpdateResourceVoice: gives the voice its new parameters and tells whether it still plays
int __stdcall UpdateResourceVoice(ResourceVoice *voice, const VoiceParam *param, const MultiLayerControl *control)
{
    if (voice->finished) {
        return 0;
    }
    if (!voice->started) {
        voice->magic = 0;
        voice->finished = 1;
        return 0;
    }
    int active = GResourceCalls[voice->resource->eType].update(voice->player, param, control);
    if (!active) {
        voice->magic = 0;
        voice->finished = 1;
    }
    return active;
}

// IsResourceVoiceActive: whether the voice still plays
int IsResourceVoiceActive(ResourceVoice *voice)
{
    if (voice->finished) {
        return 0;
    }
    if (!voice->started) {
        voice->magic = 0;
        voice->finished = 1;
        return 0;
    }
    int active = GResourceCalls[voice->resource->eType].is_active(voice->player);
    if (!active) {
        voice->magic = 0;
        voice->finished = 1;
    }
    return active;
}

// StopResourceVoice: stops the player of the voice and frees the voice
void __stdcall StopResourceVoice(ResourceVoice *voice)
{
    if (!voice->finished) {
        if (voice->started) {
            GResourceCalls[voice->resource->eType].stop(voice->player);
        }
        voice->magic = 0;
        voice->finished = 1;
    }
}

// PauseResourceVoice: pauses the player of the voice
void __stdcall PauseResourceVoice(ResourceVoice *voice)
{
    if (!voice->finished && voice->started) {
        voice->paused = 1;
        GResourceCalls[voice->resource->eType].pause(voice->player);
    }
}

// ResumeResourceVoice: lets the player of the voice go on
void __stdcall ResumeResourceVoice(ResourceVoice *voice)
{
    if (!voice->finished && voice->started) {
        voice->paused = 0;
        GResourceCalls[voice->resource->eType].resume(voice->player);
    }
}

// EndResources: ends the players of the resources and the renderer
void EndResources()
{
    EndSequences();
    EndMultiTracks();
    EndThemes();
    if (GRendererStarted == 1) {
        StopRenderer();
    }
}

// PlayTransition: starts the voice that plays the parts of a theme one after the other
ResourceVoice *PlayTransition(ThemeResource *theme, tdstBlockResourceMem *first, tdstBlockResourceMem *following,
                              const VoiceParam *param, void *owner, long priority, ThemeVoice *user)
{
    void *player;

    if (!first->bIsLoaded) {
        char message[128] = "";
        sprintf(message, "Play fails, first resource 0x%x of transition voice is not loaded.", first->Id);
        SND_fn_vDisplayError(E_uwSndGenericWarning, message);
        return NO_VOICE;
    }
    if (following && !following->bIsLoaded) {
        char message[128] = "";
        sprintf(message, "Play fails, next resource 0x%x of transition voice is not loaded.", following->Id);
        SND_fn_vDisplayError(E_uwSndGenericWarning, message);
        return NO_VOICE;
    }
    ResourceVoice *voice = NewResourceVoice();
    if (voice == NO_VOICE) {
        return NO_VOICE;
    }
    if (first->eType == TYPE_SAMPLE || first->eType == TYPE_MULTITRACK || first->eType == TYPE_SILENCE) {
        player = PlayTransitionTracks(theme, first, following, param, owner, priority, user);
    } else {
        SND_fn_vDisplayError(E_uwSndInvalidTypeOfResource, "");
        player = NO_VOICE;
    }
    return StartResourceVoice(voice, player, first, 1);
}

// UpdateTransition: gives the voice its new parameters and tells whether it still plays
int UpdateTransition(ResourceVoice *voice, const VoiceParam *param)
{
    if (voice->finished) {
        return 0;
    }
    if (!voice->started) {
        voice->magic = 0;
        voice->finished = 1;
        return 0;
    }
    int active = UpdateTransitionTracks(voice->player, param);
    if (!active) {
        voice->magic = 0;
        voice->finished = 1;
    }
    return active;
}

// IsTransitionActive: whether the voice still plays
int IsTransitionActive(ResourceVoice *voice)
{
    if (voice->finished) {
        return 0;
    }
    if (!voice->started) {
        voice->magic = 0;
        voice->finished = 1;
        return 0;
    }
    int active = AreTransitionTracksActive(voice->player);
    if (!active) {
        voice->magic = 0;
        voice->finished = 1;
    }
    return active;
}

// SetNextTransition: names the resource that follows the one that plays
int SetNextTransition(ResourceVoice *voice, tdstBlockResourceMem *resource)
{
    int accepted;

    if (voice->resource->eType == TYPE_SAMPLE || voice->resource->eType == TYPE_MULTITRACK
        || voice->resource->eType == TYPE_SILENCE) {
        if (voice->resource->eType == TYPE_MULTITRACK && resource->eType == TYPE_MULTITRACK
            && voice->resource->uRes.stMultiTrack.bBalance != resource->uRes.stMultiTrack.bBalance) {
            char message[1024] = "";
            sprintf(message, "SetNextTransition fails, next resource 0x%x does not have the same Multitrack Channel "
                             "than the current one.",
                    resource->Id);
            SND_fn_vDisplayError(E_uwSndGenericWarning, message);
        }
        if (resource->bIsLoaded) {
            accepted = SetNextTransitionTracks(voice->player, resource);
        } else {
            char message[1024] = "";
            sprintf(message, "SetNextTransition fails, next resource 0x%x is not loaded.", resource->Id);
            SND_fn_vDisplayError(E_uwSndGenericWarning, message);
            accepted = 0;
        }
    } else {
        SND_fn_vDisplayError(E_uwSndInvalidTypeOfResource, "");
        accepted = 0;
    }
    voice->resource = resource;
    return accepted;
}

// ResumeTransition: lets the voice go on
void ResumeTransition(ResourceVoice *voice)
{
    if (!voice->finished && voice->started) {
        voice->paused = 0;
        ResumeTransitionTracks(voice->player);
    }
}

// PauseTransition: pauses the voice
void PauseTransition(ResourceVoice *voice)
{
    if (!voice->finished && voice->started) {
        voice->paused = 1;
        PauseTransitionTracks(voice->player);
    }
}

// GetTransitionTime: the time the present part has played
long GetTransitionTime(ResourceVoice *voice)
{
    long time = NO_TIME;

    if (voice->finished) {
        return time;
    }
    if (voice->started) {
        time = GetTransitionTracksTime(voice->player);
    }
    return time;
}

// GetResourceVoiceTime: the time the voice has played
long __stdcall GetResourceVoiceTime(ResourceVoice *voice)
{
    long time = NO_TIME;

    if (voice->finished) {
        return time;
    }
    if (voice->started) {
        time = GResourceCalls[voice->resource->eType].get_time(voice->player);
    }
    return time;
}

// SetResourceVoicePitch: guess: sets a value only samples have
void __stdcall SetResourceVoicePitch(ResourceVoice *voice, long pitch)
{
    if (!voice->finished) {
        switch (voice->resource->eType) {
        case TYPE_SAMPLE:
            SetSamplePitch(voice->player, pitch);
            break;
        }
    }
}

// IsValidResourceType: whether the resource player knows the type
int IsValidResourceType(tdeTypeResource type)
{
    if (type == TYPE_SAMPLE || type == TYPE_THEME || type == TYPE_RANDOM || type == TYPE_SWITCH
        || type == TYPE_MULTITRACK || type == TYPE_MULTI_LAYER || type == TYPE_SEQUENCE || type == TYPE_SILENCE) {
        return 1;
    }
    return type == TYPE_SYNTH;
}

// GetResourceLength: the length of a resource or NO_TIME
long __stdcall GetResourceLength(tdstBlockResourceMem *resource)
{
    tdeTypeResource type = resource->eType;

    if (type != TYPE_SAMPLE && type != TYPE_THEME && type != TYPE_RANDOM && type != TYPE_SWITCH
        && type != TYPE_MULTITRACK && type != TYPE_MULTI_LAYER && type != TYPE_SEQUENCE && type != TYPE_SILENCE
        && type != TYPE_SYNTH) {
        SND_fn_vDisplayError(E_uwSndInvalidTypeOfResource, "");
        return NO_TIME;
    }
    switch (type) {
    case TYPE_SAMPLE:
        return GetSampleLength(resource);
    case TYPE_SEQUENCE:
        return GetSequenceLength((SequenceResource *)resource);
    case TYPE_SWITCH:
        return GetSwitchLength((SwitchResource *)resource);
    case TYPE_RANDOM:
        return GetRandomLength((RandomResource *)resource);
    case TYPE_THEME:
        return GetThemeLength((ThemeResource *)resource);
    case TYPE_MULTITRACK:
        return GetMultiTrackLength(resource);
    case TYPE_MULTI_LAYER:
        return GetMultiLayerLength((MultiLayerResource *)resource);
    case TYPE_SILENCE:
        return GetSilenceLength(resource);
    case TYPE_SYNTH:
        return GetSynth()->GetLength(resource);
    }
    return NO_TIME;
}

// LoadResourceNow: loads a resource and waits until it is ready
int LoadResourceNow(const tdstBlockResourceDisk *disk, tdstBlockResourceMem *resource, void *file, unsigned char *data)
{
    ResourceLoad *load = StartResourceLoad(disk, resource, file, data);

    if (load != NO_LOAD) {
        int state;
        do {
            state = UpdateResourceLoad(load);
        } while (state == LOAD_PENDING);
        if (state == LOAD_FINISHED) {
            return 1;
        }
    }
    return 0;
}
