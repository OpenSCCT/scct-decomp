// multi_layer_player.cpp -- plays the layers of a multilayer sound together

#include "multi_layer.h"

// StopMultiLayer: stops every layer and frees the player
void StopMultiLayer(MultiLayerPlayer *player)
{
    if (player) {
        if (player->voices) {
            for (unsigned long i = 0; i < player->resource->voice_count; i++) {
                if (player->voices[i] != NO_VOICE) {
                    StopResourceVoice(player->voices[i]);
                }
            }
            if (player->voices) {
                SND_fn_vFreeSnd(player->voices);
                player->voices = 0;
            }
        }
        SND_fn_vFreeSnd(player);
    }
}

// PauseMultiLayer: pauses every layer
void PauseMultiLayer(MultiLayerPlayer *player)
{
    for (unsigned long i = 0; i < player->resource->voice_count; i++) {
        if (player->voices[i] != NO_VOICE) {
            PauseResourceVoice(player->voices[i]);
        }
    }
}

// ResumeMultiLayer: resumes every layer
void ResumeMultiLayer(MultiLayerPlayer *player)
{
    for (unsigned long i = 0; i < player->resource->voice_count; i++) {
        if (player->voices[i] != NO_VOICE) {
            ResumeResourceVoice(player->voices[i]);
        }
    }
}

// GetMultiLayerTime: the time a sound of one layer has played; other sounds have none
long GetMultiLayerTime(MultiLayerPlayer *player)
{
    if (player->resource->voice_count == 1 && player->voices[0] != NO_VOICE) {
        return GetResourceVoiceTime(player->voices[0]);
    }
    return NO_TIME;
}

// GetMultiLayerLength: the length of a sound of one layer; other sounds have none
long __stdcall GetMultiLayerLength(MultiLayerResource *resource)
{
    if (resource->voice_count == 1) {
        tdstBlockResourceMem *first = resource->layers[0].resource;
        return GetResourceLength(first);
    }
    return NO_TIME;
}

// CopyMultiLayerHeader: fills the plain members from the resource of the file
void CopyMultiLayerHeader(const MultiLayerResourceDisk *disk, MultiLayerResource *resource)
{
    resource->Id = disk->Id;
    resource->eType = disk->eType;
    resource->volume = disk->volume;
    resource->voice_count = disk->layer_count;
}

// LoadLayerCurve: turns the offset of the points into a pointer
void LoadLayerCurve(LayerCurve *curve, unsigned char *data)
{
    curve->points = (LayerPoint *)(data + curve->point_offset);
    curve->loaded_points = curve->point_count;
}

// IsMultiLayer: whether the resource is a multilayer sound
int IsMultiLayer(const tdstBlockResourceMem *resource)
{
    return resource && resource->eType == TYPE_MULTI_LAYER;
}

// SetMultiLayerVolume: sets the volume that is added to that of every layer
int SetMultiLayerVolume(MultiLayerResource *resource, long volume)
{
    resource->volume = volume;
    return 1;
}

// IsLayerSwitchedOn: whether the game's switches let the layer be heard
int IsLayerSwitchedOn(LayerSwitch on_switch, const MultiLayerControl *control)
{
    if (on_switch.index != -1 && control) {
        int on;
        if ((1 << on_switch.index) & control->switches) {
            on = 1;
        } else {
            on = 0;
        }
        if (on_switch.inverted) {
            return !on;
        }
        return on;
    }
    return 1;
}

// LimitToCurve: keeps the game's value inside the range of the curve
void LimitToCurve(LayerCurve *curve, long *value)
{
    unsigned long count = curve->point_count;
    if (count > 0) {
        LayerPoint *points = curve->points;
        if (*value < points[0].value) {
            SND_fn_vDisplayErrorEx(E_uwSndInvalidDynParamForResource,
                                   "MULTILAYER : The parameter value you try to send is lower than the minimum "
                                   "range value setted in the multilayer.\n"
                                   "The sound designer should lower the minimum range in sound editor or a "
                                   "programmer should fix the bug in the game.\n"
                                   "(Note : the current param value will be set to the minimum range value to "
                                   "prevent a crash)",
                                   3);
            *value = points[0].value;
        } else if (*value > points[count - 1].value) {
            SND_fn_vDisplayErrorEx(E_uwSndInvalidDynParamForResource,
                                   "MULTILAYER : The parameter value you try to send is higher than the maximum "
                                   "range value setted in the multilayer.\n"
                                   "The sound designer should higher the maximum range in sound editor or a "
                                   "programmer should fix the bug in the game.\n"
                                   "(Note : the current param value will be set to the maximum range value to "
                                   "prevent a crash)",
                                   3);
            *value = points[count - 1].value;
        }
    }
}

// Interpolate: the result between two points of a curve
long Interpolate(const LayerPoint *from, const LayerPoint *to, long value, long target)
{
    long slope;
    long offset;

    switch (target) {
    case LayerCurve::TARGET_VOLUME:
    case LayerCurve::TARGET_PITCH:
        slope = SND_fn_rDivRealRealSnd(to->result - from->result, (to->value - from->value) << 16);
        offset = from->result - SND_fn_rMulRealRealSnd(slope, from->value << 16);
        return SND_fn_rMulRealRealSnd(slope, value << 16) + offset;
    default:
        slope = SND_fn_rDivRealRealSnd((to->result - from->result) << 16, (to->value - from->value) << 16);
        offset = (from->result << 16) - SND_fn_rMulRealRealSnd(slope, from->value << 16);
        return (SND_fn_rMulRealRealSnd(slope, value << 16) + offset) >> 16;
    }
}

// IsMultiLayerActive: whether a layer still plays; frees the player when none does
int IsMultiLayerActive(MultiLayerPlayer *player)
{
    if (player->voices) {
        for (unsigned long i = 0; i < player->resource->voice_count; i++) {
            if (player->voices[i] != NO_VOICE) {
                if (IsResourceVoiceActive(player->voices[i]) == 1) {
                    return 1;
                }
                player->voices[i] = NO_VOICE;
            }
        }
    }
    StopMultiLayer(player);
    return 0;
}

// LoadLayer: turns the offsets of the curves into pointers
void LoadLayer(SoundLayer *layer, unsigned char *data)
{
    layer->curves = (LayerCurve *)(data + layer->curve_offset);
    layer->loaded_curves = layer->curve_count;
    LayerCurve *curve = layer->curves;
    for (long i = 0; i < layer->loaded_curves; i++, curve++) {
        LoadLayerCurve(curve, data);
    }
}

// ApplyLayerCurves: changes the parameters of a layer with the values of the game
int ApplyLayerCurves(SoundLayer **layers, SoundLayer *layer, VoiceParam *param, const MultiLayerControl *control,
                     LayerChange *change)
{
    LayerCurve *curve = layer->curves;
    LayerPoint *previous = 0;

    for (long i = 0; i < layer->loaded_curves; i++, curve++) {
        if (!control) {
            return 0;
        }
        if (curve->parameter >= MULTI_LAYER_PARAMETERS) {
            SND_fn_vDisplayError(E_uwSndInvalidDynParamForResource,
                                 "fn_bModifyMultiLayerParams: Probleme with multilayer, Parameter id is to big");
            return 0;
        }
        if (curve->point_count < 2) {
            SND_fn_vDisplayError(E_uwSndInvalidStaticParamForResource,
                                 "fn_bModifyMultiLayerParams: Number of coordinate should be 2 or greater");
            return 0;
        }
        long limited = control->values[curve->parameter];
        LimitToCurve(curve, &limited);
        long value = limited;
        LayerPoint *point = curve->points;
        unsigned long index = 0;
        while (value > point->value) {
            previous = point;
            point = &curve->points[++index];
            if (index >= curve->point_count) {
                return 0;
            }
        }
        long result;
        if (value != point->value && previous->result != point->result) {
            result = Interpolate(previous, point, value, curve->target);
        } else {
            result = point->result;
        }
        switch (curve->target) {
        case LayerCurve::TARGET_VOLUME:
            change->volume = result;
            change->volume_set = 1;
            param->rVol_dB += result;
            if (param->rVol_dB < SILENCE_VOLUME) {
                param->rVol_dB = SILENCE_VOLUME;
            }
            break;
        case LayerCurve::TARGET_PITCH:
            change->pitch = result;
            change->pitch_set = 1;
            param->Freq = SND_fn_rMulRealRealSnd(param->Freq, result);
            break;
        case LayerCurve::TARGET_PAN:
            change->pan = (unsigned char)result;
            change->pan_set = 1;
            param->ucPan = (unsigned char)result;
            param->iFlags |= 1;
            break;
        default:
            return 0;
        }
    }
    return 1;
}

// PlayMultiLayer: starts every layer
MultiLayerPlayer *PlayMultiLayer(MultiLayerResource *resource, const VoiceParam *param, void *owner, long priority,
                                 const MultiLayerControl *control)
{
    MultiLayerPlayer *player = 0;
    VoiceParam layer_param;
    LayerChange change;
    SoundLayer *layer;
    long i;

    if (resource->eType != TYPE_MULTI_LAYER || resource->voice_count > MAX_LAYERS) {
        goto failed;
    }
    if (resource->voice_count <= 0UL) {
        SND_fn_vDisplayErrorEx(E_uwSndInvalidStaticParamForResource, "\nMULTILAYER : Trying to play a MultiLayer with no layer.\n)", 3);
        goto failed;
    }
    player = (MultiLayerPlayer *)SND_fn_pvMallocSnd(sizeof(MultiLayerPlayer));
    if (!player) {
        SND_fn_vDisplayErrorEx(E_uwSndMemoryAllocError, "\nMULTILAYER: Cannot allocate memory for multilayer.\n", 3);
        goto failed;
    }
    player->voices = (ResourceVoice **)SND_fn_pvMallocSnd(resource->voice_count * sizeof(ResourceVoice *));
    if (!player->voices) {
        SND_fn_vDisplayErrorEx(E_uwSndMemoryAllocError, "\nMULTILAYER: Cannot allocate memory for multilayer.\n", 3);
        goto failed;
    }
    for (i = 0; i < resource->voice_count; i++) {
        player->voices[i] = NO_VOICE;
    }
    player->resource = resource;
    player->owner = owner;
    SND_fn_vMemCopySnd(&layer_param, param, sizeof(layer_param));
    layer = resource->layers;
    for (i = 0; i < resource->layer_count; i++, layer++) {
        tdstBlockResourceMem *layer_resource = layer->resource;
        if (layer_resource) {
            SND_fn_vMemCopySnd(&layer_param, param, sizeof(layer_param));
            SND_fn_vMemsetSnd(&change, 0, sizeof(change));
            layer_param.rVol_dB += player->resource->volume;
            if (layer_param.rVol_dB < SILENCE_VOLUME) {
                layer_param.rVol_dB = SILENCE_VOLUME;
            }
            if (IsLayerSwitchedOn(layer->on_switch, control)) {
                if (!ApplyLayerCurves(&resource->layers, layer, &layer_param, control, &change)) {
                    goto failed;
                }
            } else {
                layer_param.rVol_dB = SILENCE_VOLUME;
            }
            player->voices[i] = PlayResource(layer_resource, -1, &layer_param, owner, priority, control);
            if (player->voices[i] == NO_VOICE) {
                goto failed;
            }
        }
    }
    return player;

failed:
    StopMultiLayer(player);
    return (MultiLayerPlayer *)-1;
}

// UpdateMultiLayer: gives every layer its new parameters; frees the player when none plays any more
int UpdateMultiLayer(MultiLayerPlayer *player, const VoiceParam *param, const MultiLayerControl *control)
{
    int active = 0;

    if (player->resource->eType == TYPE_MULTI_LAYER) {
        VoiceParam layer_param;
        SND_fn_vMemCopySnd(&layer_param, param, sizeof(layer_param));
        SoundLayer *layer = player->resource->layers;
        for (long i = 0; i < player->resource->layer_count; i++, layer++) {
            if (player->voices[i] != NO_VOICE) {
                LayerChange change;
                SND_fn_vMemCopySnd(&layer_param, param, sizeof(layer_param));
                layer_param.rVol_dB += player->resource->volume;
                if (layer_param.rVol_dB < SILENCE_VOLUME) {
                    layer_param.rVol_dB = SILENCE_VOLUME;
                }
                SND_fn_vMemsetSnd(&change, 0, sizeof(change));
                if (IsLayerSwitchedOn(layer->on_switch, control)) {
                    if (!ApplyLayerCurves(&player->resource->layers, layer, &layer_param, control, &change)) {
                        SND_fn_vMemCopySnd(&layer_param, param, sizeof(layer_param));
                    }
                } else {
                    layer_param.rVol_dB = SILENCE_VOLUME;
                }
                if (!UpdateResourceVoice(player->voices[i], &layer_param, control)) {
                    player->voices[i] = NO_VOICE;
                } else {
                    active = 1;
                }
            }
        }
        if (active) {
            return 1;
        }
    }
    StopMultiLayer(player);
    return 0;
}

// LoadMultiLayer: builds the resource from the data of a bank
int LoadMultiLayer(const MultiLayerResourceDisk *disk, MultiLayerResource *resource, unsigned char *data)
{
    long i;
    SoundLayer *layer;

    resource->layers = (SoundLayer *)(data + disk->layer_offset);
    resource->layer_count = disk->layer_count;
    layer = resource->layers;
    for (i = 0; i < resource->layer_count; i++, layer++) {
        layer->resource = SND_fn_pGetBinRes((unsigned long)layer->resource);
    }
    layer = resource->layers;
    for (i = 0; i < resource->layer_count; i++, layer++) {
        LoadLayer(layer, data);
    }
    CopyMultiLayerHeader(disk, resource);
    return 1;
}
