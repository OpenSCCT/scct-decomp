// sequence_player.cpp -- plays several resources one after the other

#include "sequence_player.h"

// The part of a voice's extra parameters that lasts from one update to the next.
#define SWITCH_VALUES_SIZE (11 * sizeof(long))

extern LinkedList<SequencePlayer> GSequencePlayers;

// FreeSequencePlayer: takes the player from the list and frees it
static __forceinline void FreeSequencePlayer(SequencePlayer *player)
{
    LinkedList<SequencePlayer>::Unlink(player);
    SND_fn_vFreeSnd(player);
}

// PlayNextElement: starts the element that follows, or the start of the loop
void __stdcall PlayNextElement(SequencePlayer *player)
{
    player->index++;
    if (player->resource->looped && !player->loops_done) {
        if (player->index != player->resource->loop_end + 1) {
            goto play;
        }
        if (player->resource->loop_count) {
            player->loops++;
        }
        if (player->loops == player->resource->loop_count + 1) {
            player->loops_done = 1;
        } else {
            player->index = player->resource->loop_start;
            player->time = player->resource->loop_time;
            goto play;
        }
    }
    if (player->index < player->resource->element_limit) {
    play:
        tdstBlockResourceMem **element = &player->resource->elements[player->index];
        player->voice = PlayResource(*element, -1, &player->param, player->owner, player->priority,
                                     player->has_control ? &player->control : 0);
        if (player->voice == NO_VOICE) {
            player->playing = 0;
        }
    } else {
        player->voice = NO_VOICE;
        player->playing = 0;
    }
}

// InitSequences: empties the list of players
void InitSequences()
{
    GSequencePlayers.first = 0;
    GSequencePlayers.last = 0;
    GSequencePlayers.count = 0;
}

// GetSequenceState: 2 when the sequence repeats, else 1
int GetSequenceState(SequenceResource *resource)
{
    return resource->looped ? 2 : 1;
}

// AddSequenceErrors: collects what is wrong with the resources of the sequence
void AddSequenceErrors(SequenceResource *resource, long *errors)
{
    tdstBlockResourceMem **element = resource->elements;

    for (long i = 0; i < resource->element_count; i++, element++) {
        AddResourceErrors(*element, errors);
    }
}

// PlaySequence: starts the first element
SequencePlayer *PlaySequence(SequenceResource *resource, const VoiceParam *param, void *owner, long priority,
                             const MultiLayerControl *control)
{
    SequencePlayer *player = (SequencePlayer *)SND_fn_pvMallocSnd(sizeof(SequencePlayer));

    if (!player) {
        return (SequencePlayer *)-1;
    }
    player->previous = 0;
    player->list = 0;
    player->next = 0;
    APPEND_TO_LIST(GSequencePlayers, player);
    player->resource = resource;
    player->owner = owner;
    player->priority = priority;
    player->index = 0;
    player->loops = 0;
    player->loops_done = 0;
    player->voice = NO_VOICE;
    player->time = 0;
    tdstBlockResourceMem **element = resource->elements;
    VoiceParam element_param;
    SND_fn_vMemCopySnd(&element_param, param, sizeof(element_param));
    element_param.rVol_dB += player->resource->volume;
    if (element_param.rVol_dB < SILENCE_VOLUME) {
        element_param.rVol_dB = SILENCE_VOLUME;
    }
    SND_fn_vMemCopySnd(&player->param, &element_param, sizeof(player->param));
    player->has_control = control != 0;
    if (player->has_control) {
        SND_fn_vMemCopySnd(&player->control, control, sizeof(player->control));
    }
    player->voice = PlayResource(*element, -1, &element_param, owner, priority, control);
    if (player->voice == NO_VOICE) {
        FreeSequencePlayer(player);
        return (SequencePlayer *)-1;
    }
    player->playing = 1;
    return player;
}

// UpdateSequence: gives the element its new parameters and starts the next one when it is over
int UpdateSequence(SequencePlayer *player, const VoiceParam *param, const MultiLayerControl *control)
{
    VoiceParam element_param;

    if (player->playing) {
        SND_fn_vMemCopySnd(&element_param, param, sizeof(element_param));
        element_param.rVol_dB += player->resource->volume;
        if (element_param.rVol_dB < SILENCE_VOLUME) {
            element_param.rVol_dB = SILENCE_VOLUME;
        }
        if (player->param.unk_ac[0] && !param->unk_ac[0]) {
            SND_fn_vMemCopySnd(&element_param.unk_ac, &player->param.unk_ac, SWITCH_VALUES_SIZE);
        }
        SND_fn_vMemCopySnd(&player->param, &element_param, sizeof(player->param));
        player->has_control = control != 0;
        if (player->has_control) {
            SND_fn_vMemCopySnd(&player->control, control, sizeof(player->control));
        }
    }
    if (!player->playing) {
        FreeSequencePlayer(player);
        return 0;
    }
    if (!UpdateResourceVoice(player->voice, &element_param, control)) {
        PlayNextElement(player);
        if (!player->playing) {
            FreeSequencePlayer(player);
            return 0;
        }
    }
    return 1;
}

// IsSequenceActive: whether an element plays; starts the next one when it is over
int IsSequenceActive(SequencePlayer *player)
{
    if (!player->playing) {
        FreeSequencePlayer(player);
        return 0;
    }
    if (!IsResourceVoiceActive(player->voice)) {
        PlayNextElement(player);
        if (!player->playing) {
            FreeSequencePlayer(player);
            return 0;
        }
    }
    return 1;
}

// StopSequence: stops the element and frees the player
void StopSequence(SequencePlayer *player)
{
    player->playing = 0;
    StopResourceVoice(player->voice);
    FreeSequencePlayer(player);
}

// PauseSequence: pauses the element
void PauseSequence(SequencePlayer *player)
{
    PauseResourceVoice(player->voice);
}

// ResumeSequence: resumes the element
void ResumeSequence(SequencePlayer *player)
{
    ResumeResourceVoice(player->voice);
}

// GetSequenceTime: a sequence does not know how long it has played
long GetSequenceTime(SequencePlayer *player)
{
    return NO_TIME;
}

// GetSequenceLength: the length the sound editor computed
long __stdcall GetSequenceLength(SequenceResource *resource)
{
    return resource->length;
}

// CopySequenceHeader: fills the plain members from the resource of the file
void CopySequenceHeader(const SequenceResourceDisk *disk, SequenceResource *resource)
{
    resource->Id = disk->Id;
    resource->eType = disk->eType;
    resource->volume = disk->volume;
    resource->looped = disk->looped;
    resource->loop_start = disk->loop_start;
    resource->loop_end = disk->loop_end;
    resource->loop_count = disk->loop_count;
    resource->element_limit = disk->element_count;
    resource->length = disk->length;
    resource->loop_time = disk->loop_time;
}

// LoadSequence: builds the resource from the data of a bank
int LoadSequence(const SequenceResourceDisk *disk, SequenceResource *resource, unsigned char *data)
{
    resource->elements = (tdstBlockResourceMem **)(data + disk->element_offset);
    resource->element_count = disk->element_count;
    tdstBlockResourceMem **element = resource->elements;
    for (long i = 0; i < resource->element_count; i++, element++) {
        *element = SND_fn_pGetBinRes((unsigned long)*element);
    }
    CopySequenceHeader(disk, resource);
    return 1;
}

// SetSequenceVolume: sets the volume that is added to that of every element
int __stdcall SetSequenceVolume(SequenceResource *resource, long volume)
{
    resource->volume = volume;
    return 1;
}
