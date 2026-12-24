// random_player.cpp -- plays one of several resources, chosen at random

#include "random_player.h"

// PickUnused: chooses one of the elements that were not played yet
tdstBlockResourceMem *PickUnused(RandomChoice *choice)
{
    long skipped = 0;
    float part = GetRandomReal(1 << 16) / 65536.0f;
    long index = (long)(part * choice->remaining);

    if (part == 1.0f) {
        index--;
    }
    if (choice->remaining == choice->element_count && choice->last_choice != NO_ELEMENT && index == choice->last_choice) {
        if (index >= (long)choice->remaining - 1) {
            index = 0;
        } else {
            index++;
        }
    }
    RandomElement *element = choice->elements;
    for (long i = 0; i < choice->element_count; i++, element++) {
        if (!element->used) {
            if (skipped == index) {
                element->used = 1;
                choice->remaining--;
                if (choice->remaining == 0) {
                    choice->last_choice = i;
                    choice->start_again = 1;
                }
                return element->resource;
            }
            skipped++;
        }
    }
    return 0;
}

// PickByProbability: chooses an element or silence; repeats only what may be repeated
static __forceinline tdstBlockResourceMem *PickByProbability(RandomChoice *choice, long not_element, long not_choice,
                                                             long *index)
{
    long random = GetRandomReal(1 << 16);

    if (random < choice->silence_probability && not_choice != CHOSE_SILENCE) {
        *index = CHOSE_SILENCE;
        return 0;
    }
    RandomElement *element = choice->elements;
    random -= choice->silence_probability;
    for (long i = 0; i < choice->element_count; i++, element++) {
        if (random <= element->probability && not_element != i) {
            *index = i;
            return element->resource;
        }
        random -= element->probability;
    }
    if (not_choice != 0) {
        *index = 0;
        return choice->elements[0].resource;
    }
    *index = CHOSE_SILENCE;
    return 0;
}

// PickElement: chooses the resource to play; none stands for silence
tdstBlockResourceMem *PickElement(RandomResource *resource)
{
    RandomChoice *choice = &resource->choice;
    tdstBlockResourceMem *chosen;

    if (!resource->choice.play_all) {
        long not_element = NO_ELEMENT;
        long not_choice = NO_ELEMENT;
        long index;

        if (resource->choice.last_element >= 0 && !choice->elements[resource->choice.last_element].can_repeat) {
            not_element = resource->choice.last_element;
        }
        if (resource->choice.last_choice >= 0) {
            if (!choice->elements[resource->choice.last_choice].can_repeat) {
                not_choice = resource->choice.last_choice;
            }
        } else if (resource->choice.last_choice == CHOSE_SILENCE && !resource->choice.silence_can_repeat) {
            not_choice = CHOSE_SILENCE;
        }
        chosen = PickByProbability(choice, not_element, not_choice, &index);
        resource->choice.last_choice = index;
        if (index != CHOSE_SILENCE) {
            resource->choice.last_element = index;
        }
        return chosen;
    }
    if (choice->start_again) {
        RandomElement *element = choice->elements;
        for (long i = 0; i < choice->element_count; i++, element++) {
            element->used = 0;
        }
        choice->start_again = 0;
        choice->remaining = choice->element_count;
    }
    return PickUnused(choice);
}

// PlayRandom: starts the chosen resource
RandomPlayer *PlayRandom(long start, RandomResource *resource, const VoiceParam *param, void *owner, long priority,
                         const MultiLayerControl *control)
{
    RandomPlayer *player = (RandomPlayer *)SND_fn_pvMallocSnd(sizeof(RandomPlayer));

    if (!player) {
        return (RandomPlayer *)-1;
    }
    player->resource = resource;
    player->silent = 0;
    tdstBlockResourceMem *chosen = PickElement(resource);
    if (chosen) {
        VoiceParam chosen_param;
        SND_fn_vMemCopySnd(&chosen_param, param, sizeof(chosen_param));
        chosen_param.rVol_dB += player->resource->volume;
        if (chosen_param.rVol_dB < SILENCE_VOLUME) {
            chosen_param.rVol_dB = SILENCE_VOLUME;
        }
        player->voice = PlayResource(chosen, start, &chosen_param, owner, priority, control);
        if (player->voice == NO_VOICE) {
            SND_fn_vFreeSnd(player);
            return (RandomPlayer *)-1;
        }
    } else {
        player->voice = NO_VOICE;
        player->silent = 1;
    }
    return player;
}

// UpdateRandom: gives the sound its new parameters; frees the player when it is over
int UpdateRandom(RandomPlayer *player, const VoiceParam *param, const MultiLayerControl *control)
{
    if (!player->silent) {
        VoiceParam chosen_param;
        SND_fn_vMemCopySnd(&chosen_param, param, sizeof(chosen_param));
        chosen_param.rVol_dB += player->resource->volume;
        if (chosen_param.rVol_dB < SILENCE_VOLUME) {
            chosen_param.rVol_dB = SILENCE_VOLUME;
        }
        if (UpdateResourceVoice(player->voice, &chosen_param, control)) {
            return 1;
        }
    }
    SND_fn_vFreeSnd(player);
    return 0;
}

// PauseRandom: pauses the chosen sound
void PauseRandom(RandomPlayer *player)
{
    if (!player->silent) {
        PauseResourceVoice(player->voice);
    }
}

// ResumeRandom: resumes the chosen sound
void ResumeRandom(RandomPlayer *player)
{
    if (!player->silent) {
        ResumeResourceVoice(player->voice);
    }
}

// GetRandomTime: the time the chosen sound has played
long GetRandomTime(RandomPlayer *player)
{
    if (!player->silent) {
        return GetResourceVoiceTime(player->voice);
    }
    return NO_TIME;
}

// GetRandomLength: a random sound has no length of its own
long __stdcall GetRandomLength(RandomResource *resource)
{
    return NO_TIME;
}

// CopyRandomHeader: fills the plain members from the resource of the file
void CopyRandomHeader(const RandomResourceDisk *disk, RandomResource *resource)
{
    resource->Id = disk->Id;
    resource->eType = disk->eType;
    resource->volume = disk->volume;
    resource->choice.unk_00 = disk->element_count;
    resource->choice.silence_probability = disk->silence_probability;
    resource->choice.play_all = disk->play_all;
    resource->choice.silence_can_repeat = disk->silence_can_repeat;
    resource->choice.last_choice = NO_ELEMENT;
    resource->choice.last_element = NO_ELEMENT;
    resource->choice.start_again = 1;
    resource->choice.remaining = resource->choice.element_count;
}

// LoadRandom: builds the resource from the data of a bank
int LoadRandom(const RandomResourceDisk *disk, RandomResource *resource, unsigned char *data)
{
    resource->choice.elements = (RandomElement *)(data + disk->element_offset);
    resource->choice.element_count = disk->element_count;
    RandomElement *element = resource->choice.elements;
    for (long i = 0; i < resource->choice.element_count; i++, element++) {
        element->resource = SND_fn_pGetBinRes((unsigned long)element->resource);
    }
    CopyRandomHeader(disk, resource);
    return 1;
}

// SetRandomVolume: sets the volume that is added to that of the chosen sound
int __stdcall SetRandomVolume(RandomResource *resource, long volume)
{
    resource->volume = volume;
    return 1;
}
