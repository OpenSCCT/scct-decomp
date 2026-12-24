// switch_player.cpp -- plays the resource a switch of the game selects

#include "switch_player.h"

// SelectElement: finds the resource for the value of the switch, or that of the default value
tdstBlockResourceMem *SelectElement(SwitchResource *resource, const VoiceParam *param, long *volume)
{
    long new_volume = resource->volume;

    if (new_volume < SILENCE_VOLUME) {
        new_volume = SILENCE_VOLUME;
    }
    long value = param->unk_ac[1 + resource->switch_index];
    long i;
    SwitchElement *element;
    tdstBlockResourceMem *selected;
    for (i = 0, element = resource->elements; i < resource->element_count; i++, element++) {
        if (element->value == value) {
            selected = element->resource;
            *volume = new_volume;
            return selected;
        }
    }
    if (resource->default_value != NO_SWITCH_VALUE) {
        for (i = 0, element = resource->elements; i < resource->element_count; i++, element++) {
            if (element->value == resource->default_value) {
                selected = element->resource;
                *volume = new_volume;
                return selected;
            }
        }
        *volume = new_volume;
        return 0;
    }
    *volume = new_volume;
    return 0;
}

// PlaySwitch: starts the selected resource
SwitchPlayer *PlaySwitch(long start, SwitchResource *resource, const VoiceParam *param, void *owner, long priority,
                         const MultiLayerControl *control)
{
    SwitchPlayer *player = (SwitchPlayer *)SND_fn_pvMallocSnd(sizeof(SwitchPlayer));
    long volume;
    tdstBlockResourceMem *selected = SelectElement(resource, param, &volume);

    player->volume = volume;
    player->selected = selected;
    player->resource = resource;
    player->owner = owner;
    player->priority = priority;
    player->silent = 0;
    if (selected) {
        VoiceParam selected_param;
        SND_fn_vMemCopySnd(&selected_param, param, sizeof(selected_param));
        selected_param.rVol_dB += volume;
        if (selected_param.rVol_dB < SILENCE_VOLUME) {
            selected_param.rVol_dB = SILENCE_VOLUME;
        }
        player->voice = PlayResource(selected, start, &selected_param, owner, priority, control);
        if (player->voice == NO_VOICE) {
            SND_fn_vFreeSnd(player);
            return (SwitchPlayer *)-1;
        }
    } else {
        player->voice = NO_VOICE;
        player->silent = 1;
    }
    return player;
}

// AddSwitchErrors: collects what is wrong with the resources of the switch
void AddSwitchErrors(SwitchResource *resource, long *errors)
{
    SwitchElement *element = resource->elements;

    for (long i = 0; i < resource->element_count; i++, element++) {
        AddResourceErrors(element->resource, errors);
    }
}

// UpdateSwitch: gives the sound its new parameters and changes it with the switch
int UpdateSwitch(SwitchPlayer *player, const VoiceParam *param, const MultiLayerControl *control)
{
    long volume = 0;
    tdstBlockResourceMem *selected;
    VoiceParam selected_param;

    if (player->silent) {
        SND_fn_vFreeSnd(player);
        return 0;
    }
    if (player->resource->follow_switch) {
        selected = SelectElement(player->resource, param, &volume);
    } else {
        selected = player->selected;
    }
    SND_fn_vMemCopySnd(&selected_param, param, sizeof(selected_param));
    if (selected == player->selected) {
        selected_param.rVol_dB += player->volume;
        if (selected_param.rVol_dB < SILENCE_VOLUME) {
            selected_param.rVol_dB = SILENCE_VOLUME;
        }
        if (UpdateResourceVoice(player->voice, &selected_param, control)) {
            return 1;
        }
    } else {
        StopResourceVoice(player->voice);
        if (selected) {
            selected_param.rVol_dB += volume;
            if (selected_param.rVol_dB < SILENCE_VOLUME) {
                selected_param.rVol_dB = SILENCE_VOLUME;
            }
            player->voice = PlayResource(selected, -1, &selected_param, player->owner, player->priority, control);
            player->selected = selected;
            player->volume = volume;
            if (player->voice != NO_VOICE) {
                return 1;
            }
        } else {
            player->voice = NO_VOICE;
            player->selected = selected;
            player->volume = volume;
            if (player->voice != NO_VOICE) {
                return 1;
            }
        }
    }
    SND_fn_vFreeSnd(player);
    return 0;
}

// PauseSwitch: pauses the selected sound
void PauseSwitch(SwitchPlayer *player)
{
    if (!player->silent) {
        PauseResourceVoice(player->voice);
    }
}

// ResumeSwitch: resumes the selected sound
void ResumeSwitch(SwitchPlayer *player)
{
    if (!player->silent) {
        ResumeResourceVoice(player->voice);
    }
}

// GetSwitchTime: the time the selected sound has played
long GetSwitchTime(SwitchPlayer *player)
{
    if (!player->silent) {
        return GetResourceVoiceTime(player->voice);
    }
    return NO_TIME;
}

// GetSwitchLength: a switch has no length of its own
long __stdcall GetSwitchLength(SwitchResource *resource)
{
    return NO_TIME;
}

// CopySwitchHeader: fills the plain members from the resource of the file
void CopySwitchHeader(const SwitchResourceDisk *disk, SwitchResource *resource)
{
    resource->Id = disk->Id;
    resource->eType = disk->eType;
    resource->volume = disk->volume;
    resource->unk_18 = disk->element_count;
    resource->switch_index = disk->switch_index;
    resource->default_value = disk->default_value;
    resource->follow_switch = disk->follow_switch;
}

// LoadSwitch: builds the resource from the data of a bank
int LoadSwitch(const SwitchResourceDisk *disk, SwitchResource *resource, unsigned char *data)
{
    resource->elements = (SwitchElement *)(data + disk->element_offset);
    resource->element_count = disk->element_count;
    SwitchElement *element = resource->elements;
    for (long i = 0; i < resource->element_count; i++, element++) {
        element->resource = SND_fn_pGetBinRes((unsigned long)element->resource);
    }
    CopySwitchHeader(disk, resource);
    return 1;
}

// IsSwitch: whether the resource is a switch
int IsSwitch(const tdstBlockResourceMem *resource)
{
    return resource && resource->eType == TYPE_SWITCH;
}

// SetSwitchVolume: sets the volume that is added to that of the selected sound
int SetSwitchVolume(SwitchResource *resource, long volume)
{
    resource->volume = volume;
    return 1;
}
