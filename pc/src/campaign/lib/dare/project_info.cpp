// project_info.cpp -- the properties of the loaded sound project

#include "project_info.h"

extern "C" {
#include "sndstr.h"
}

// The names of the functions and members are invented unless a message says otherwise.

#define NO_CHANNEL (-2)

static TrackChannelList GTrackChannels;

void InitTrackDataList(TrackDataList *list);
void FreeTrackDataList(TrackDataList *list);

// InitProjectInfo: clears the properties once
int InitProjectInfo()
{
    if (!GProjectInfo.ready) {
        GProjectInfo.unk_08 = 0;
        GProjectInfo.stream_count = 0;
        GProjectInfo.unk_0c = 0;
        GProjectInfo.unk_10 = 0;
        GProjectInfo.unk_14 = 0;
        GProjectInfo.stream_buffer_time = 0;
        GProjectInfo.unk_1c = 0;
        GProjectInfo.unk_24 = 0;
        GProjectInfo.has_unk_08 = 0;
        GProjectInfo.unk_38 = 0;
        GProjectInfo.unk_40 = 0;
        GProjectInfo.unk_44 = 0;
        GProjectInfo.unk_48 = 0;
        GProjectInfo.has_streams = 0;
        GProjectInfo.has_unk_1c = 0;
        GProjectInfo.has_unk_20 = 0;
        GProjectInfo.has_unk_24 = 0;
        GProjectInfo.ready = 1;
    }
    return 1;
}

// GetPlatformName: the name of the platform a project was made for
const char *GetPlatformName(long platform)
{
    if (platform < PLATFORM_COUNT) {
        return GPlatformNames[platform];
    }
    return "";
}

// FindPlatform: the number of a platform by its name; 7 when there is none
long FindPlatform(const char *name)
{
    if (SND_fn_lStriCmp(name, GPlatformNames[0]) == 0) {
        return 0;
    }
    if (SND_fn_lStriCmp(name, GPlatformNames[1]) == 0) {
        return 1;
    }
    if (SND_fn_lStriCmp(name, GPlatformNames[2]) == 0) {
        return 2;
    }
    if (SND_fn_lStriCmp(name, GPlatformNames[3]) == 0) {
        return 3;
    }
    if (SND_fn_lStriCmp(name, GPlatformNames[4]) == 0) {
        return 4;
    }
    return 7;
}

// GetPlatformValue: guess: a number that belongs to a platform
long GetPlatformValue(long platform)
{
    if (platform < PLATFORM_COUNT) {
        return GPlatformValues[platform];
    }
    return 0;
}

// SetStreamCount: sets how many streams may play at once
void SetStreamCount(long count)
{
    if (GProjectInfo.ready) {
        GProjectInfo.stream_count = count;
        GProjectInfo.has_streams = 1;
    }
}

// GetStreamCount: how many streams may play at once
long GetStreamCount()
{
    if (GProjectInfo.ready && GProjectInfo.has_streams) {
        return GProjectInfo.stream_count;
    }
    return 0;
}

// SetStreamBufferTime: sets the length of the buffer of a stream
void SetStreamBufferTime(long time)
{
    if (GProjectInfo.ready) {
        GProjectInfo.stream_buffer_time = time;
    }
}

// SetObstructionFactor: sets the obstruction factor of the project
void SetObstructionFactor(float factor)
{
    if (GProjectInfo.ready) {
        GProjectInfo.obstruction_factor = factor;
        GProjectInfo.has_obstruction_factor = 1;
    }
}

// GetObstructionLFRatio: the obstruction factor of the project
float GetObstructionLFRatio()
{
    if (!GProjectInfo.has_obstruction_factor) {
        SND_fn_vDisplayError(E_uwSndScriptLoadError, "Project is too old, cannot retrieve Obstruction factor");
    }
    return GProjectInfo.obstruction_factor;
}

// GetStreamBufferTime: the length of the buffer of a stream
long GetStreamBufferTime()
{
    if (GProjectInfo.ready && GProjectInfo.has_streams) {
        return GProjectInfo.stream_buffer_time;
    }
    return 0;
}

// CopyTrackChannels: replaces the channels of the tracks by those of the project
void CopyTrackChannels(TrackChannelNameList *list)
{
    TrackChannelName *source;
    long i;

    if (!GProjectInfo.ready) {
        return;
    }
    if (GTrackChannels.items) {
        for (i = 0; i < GTrackChannels.count; i++) {
            FreeTrackDataList(&GTrackChannels.items[i].data);
        }
        SND_fn_vFreeSnd(GTrackChannels.items);
        GTrackChannels.items = 0;
    }
    GTrackChannels.count = list->count;
    if (GTrackChannels.count > 0) {
        GTrackChannels.items = (TrackChannel *)SND_fn_pvMallocSnd(GTrackChannels.count * sizeof(TrackChannel));
        if (!GTrackChannels.items) {
            SND_fn_vDisplayError(E_uwSndMemoryAllocError, "Cannot allocate memory for MTT Channel ID List.");
            return;
        }
    }
    source = list->items;
    for (i = 0; i < list->count; i++, source++) {
        GTrackChannels.items[i].id = source->id;
        SND_fn_vStrncpy(GTrackChannels.items[i].name, source->name, sizeof(source->name));
        InitTrackDataList(&GTrackChannels.items[i].data);
    }
}

// SetTrackChannels: replaces the channels of the tracks by those of the project
void SetTrackChannels(TrackChannelNameList *list)
{
    CopyTrackChannels(list);
}

// GetTrackChannels: the channels of the tracks
TrackChannel *GetTrackChannels()
{
    return GTrackChannels.items;
}

// FindTrackData: the data that the game gave a channel
TrackDataList *FindTrackData(long id)
{
    if (GTrackChannels.items == 0) {
        return 0;
    }
    for (long i = 0; i < GTrackChannels.count; i++) {
        if (GTrackChannels.items[i].id == id) {
            return &GTrackChannels.items[i].data;
        }
    }
    return 0;
}

// GetTrackChannelCount: the number of channels of the tracks
long GetTrackChannelCount()
{
    return GTrackChannels.count;
}

// FindTrackChannel: the identifier of a channel by its name
long FindTrackChannel(const char *name)
{
    if (GProjectInfo.ready) {
        for (long i = 0; i < GTrackChannels.count; i++) {
            if (strcmp(name, GTrackChannels.items[i].name) == 0) {
                return GTrackChannels.items[i].id;
            }
        }
    }
    return NO_CHANNEL;
}

// GetOcclusionMaterial: an occlusion material of the project by its identifier
OcclusionValues *GetOcclusionMaterial(long id)
{
    OcclusionValues *item = GOcclusionMaterials;

    for (long i = 0; i < GOcclusionMaterialCount; i++, item++) {
        if (item->id == id) {
            return item;
        }
    }
    return 0;
}

// GetOcclusionMaterialList: where the occlusion materials of the project are kept
OcclusionValues **GetOcclusionMaterialList()
{
    return &GOcclusionMaterials;
}

// GetReverbEffect: a reverberation of the project by its identifier
ReverbEffect *GetReverbEffect(long id)
{
    ReverbEffect *item = GReverbEffects;

    for (long i = 0; i < GReverbEffectCount; i++, item++) {
        if (item->id == id) {
            return item;
        }
    }
    return 0;
}

// GetReverbEffectList: where the reverberations of the project are kept
ReverbEffect **GetReverbEffectList()
{
    return &GReverbEffects;
}

// SetProjectUnk08: keeps a property whose meaning is unknown
void SetProjectUnk08(long value)
{
    if (GProjectInfo.ready) {
        GProjectInfo.unk_08 = value;
        GProjectInfo.has_unk_08 = 1;
    }
}

// GetProjectUnk08: a property whose meaning is unknown
long GetProjectUnk08()
{
    if (GProjectInfo.ready && GProjectInfo.has_unk_08) {
        return GProjectInfo.unk_08;
    }
    return 0;
}

// SetRendererProjectData: hands the renderer its part of the project
int SetRendererProjectData(const RendererProjectData *data)
{
    return SetRendererData(data);
}

// SetThemeFadeInTime: sets the time of the fade-in of a theme that names none
void __stdcall SetThemeFadeInTime(SndReal time)
{
    GDefaultFades.theme_in = time;
}

// SetThemeFadeInShape: sets the shape of the fade-in of a theme that names none
void __stdcall SetThemeFadeInShape(SND_tdeFadeType type)
{
    GDefaultFades.theme_in_type = type;
}

// GetThemeFadeInTime: the time of the fade-in of a theme that names none
SndReal GetThemeFadeInTime()
{
    return GDefaultFades.theme_in;
}

// GetThemeFadeInShape: the shape of the fade-in of a theme that names none
SND_tdeFadeType GetThemeFadeInShape()
{
    return GDefaultFades.theme_in_type;
}

// SetThemeFadeOutTime: sets the time of the fade-out of a theme that names none
void __stdcall SetThemeFadeOutTime(SndReal time)
{
    GDefaultFades.theme_out = time;
}

// SetThemeFadeOutShape: sets the shape of the fade-out of a theme that names none
void __stdcall SetThemeFadeOutShape(SND_tdeFadeType type)
{
    GDefaultFades.theme_out_type = type;
}

// GetThemeFadeOutTime: the time of the fade-out of a theme that names none
SndReal GetThemeFadeOutTime()
{
    return GDefaultFades.theme_out;
}

// GetThemeFadeOutShape: the shape of the fade-out of a theme that names none
SND_tdeFadeType GetThemeFadeOutShape()
{
    return GDefaultFades.theme_out_type;
}

// SetDefaultFadeIn: sets the time of a fade-in that names none
void __stdcall SetDefaultFadeIn(SndReal time)
{
    GDefaultFades.fade_in = time;
}

// SetDefaultFadeInType: sets the shape of a fade-in that names none
void __stdcall SetDefaultFadeInType(SND_tdeFadeType type)
{
    GDefaultFades.fade_in_type = type;
}

// GetDefaultFadeIn: the time of a fade-in that names none
SndReal GetDefaultFadeIn()
{
    return GDefaultFades.fade_in;
}

// GetDefaultFadeInType: the shape of a fade-in that names none
SND_tdeFadeType GetDefaultFadeInType()
{
    return GDefaultFades.fade_in_type;
}

// SetDefaultFadeOut: sets the time of a fade-out that names none
void __stdcall SetDefaultFadeOut(SndReal time)
{
    GDefaultFades.fade_out = time;
}

// SetDefaultFadeOutType: sets the shape of a fade-out that names none
void __stdcall SetDefaultFadeOutType(SND_tdeFadeType type)
{
    GDefaultFades.fade_out_type = type;
}

// GetDefaultFadeOut: the time of a fade-out that names none
SndReal GetDefaultFadeOut()
{
    return GDefaultFades.fade_out;
}

// GetDefaultFadeOutType: the shape of a fade-out that names none
SND_tdeFadeType GetDefaultFadeOutType()
{
    return GDefaultFades.fade_out_type;
}

// SetDefaultCrossFade: sets the time of a cross-fade that names none
void __stdcall SetDefaultCrossFade(SndReal time)
{
    GDefaultFades.cross = time;
}

// SetDefaultCrossFadeType: sets the shape of a cross-fade that names none
void __stdcall SetDefaultCrossFadeType(SND_tdeFadeType type)
{
    GDefaultFades.cross_type = type;
}

// GetDefaultCrossFade: the time of a cross-fade that names none
SndReal GetDefaultCrossFade()
{
    return GDefaultFades.cross;
}

// GetDefaultCrossFadeType: the shape of a cross-fade that names none
SND_tdeFadeType GetDefaultCrossFadeType()
{
    return GDefaultFades.cross_type;
}

// SetDefaultVolumeFade: sets the time of a change of volume that names none
void __stdcall SetDefaultVolumeFade(SndReal time)
{
    GDefaultFades.volume = time;
}

// SetDefaultVolumeFadeType: sets the shape of a change of volume that names none
void __stdcall SetDefaultVolumeFadeType(SND_tdeFadeType type)
{
    GDefaultFades.volume_type = type;
}

// GetDefaultVolumeFade: the time of a change of volume that names none
SndReal GetDefaultVolumeFade()
{
    return GDefaultFades.volume;
}

// GetDefaultVolumeFadeType: the shape of a change of volume that names none
SND_tdeFadeType GetDefaultVolumeFadeType()
{
    return GDefaultFades.volume_type;
}

// SetProjectUnk1c: keeps a property whose meaning is unknown
void SetProjectUnk1c(long value)
{
    if (GProjectInfo.ready) {
        GProjectInfo.unk_1c = value;
        GProjectInfo.has_unk_1c = 1;
    }
}

// GetProjectUnk1c: a property whose meaning is unknown
long GetProjectUnk1c()
{
    if (GProjectInfo.ready && GProjectInfo.has_unk_1c) {
        return GProjectInfo.unk_1c;
    }
    return 0;
}

// SetProjectUnk20: keeps a property whose meaning is unknown
void SetProjectUnk20(long value)
{
    if (GProjectInfo.ready) {
        GProjectInfo.unk_20 = value;
        GProjectInfo.has_unk_20 = 1;
    }
}

// GetProjectUnk20: a property whose meaning is unknown
long GetProjectUnk20()
{
    if (GProjectInfo.ready && GProjectInfo.has_unk_20) {
        return GProjectInfo.unk_20;
    }
    return 0;
}

// SetProjectUnk24: keeps a property whose meaning is unknown
void SetProjectUnk24(long value)
{
    if (GProjectInfo.ready) {
        GProjectInfo.unk_24 = value;
        GProjectInfo.has_unk_24 = 1;
    }
}

// GetProjectUnk24: a property whose meaning is unknown
long GetProjectUnk24()
{
    if (GProjectInfo.ready && GProjectInfo.has_unk_24) {
        return GProjectInfo.unk_24;
    }
    return 0;
}

// SetProjectUnk28: keeps a property whose meaning is unknown
void SetProjectUnk28(long value)
{
    if (GProjectInfo.ready) {
        GProjectInfo.unk_28 = value;
    }
}

// GetProjectUnk28: a property whose meaning is unknown
long GetProjectUnk28()
{
    return GProjectInfo.ready ? GProjectInfo.unk_28 : 0;
}

// SetProjectUnk2c: keeps a property whose meaning is unknown
void SetProjectUnk2c(long value)
{
    if (GProjectInfo.ready) {
        GProjectInfo.unk_2c = value;
    }
}

// SetProjectUnk30: keeps a property whose meaning is unknown
void SetProjectUnk30(long value)
{
    if (GProjectInfo.ready) {
        GProjectInfo.unk_30 = value;
    }
}

// GetProjectUnk2c: a property whose meaning is unknown
long GetProjectUnk2c()
{
    return GProjectInfo.ready ? GProjectInfo.unk_2c : 0;
}

// GetProjectUnk30: a property whose meaning is unknown
long GetProjectUnk30()
{
    return GProjectInfo.ready ? GProjectInfo.unk_30 : 0;
}
