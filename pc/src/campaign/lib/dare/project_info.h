// project_info.h -- the properties of the loaded sound project
#ifndef CAMPAIGN_LIB_DARE_PROJECT_INFO_H
#define CAMPAIGN_LIB_DARE_PROJECT_INFO_H

#include "ds_buffer_ex.h"
#include "sound_library.h"
#include "sound_manager.h"

// All names are invented unless a message of the program says otherwise.

// What the project sets for the whole library.
struct ProjectInfo {
    long stream_buffer_time;        // 16.16 seconds
    long stream_count;
    long unk_08;
    long unk_0c;
    long unk_10;
    long unk_14;
    float obstruction_factor;
    long unk_1c;
    long unk_20;
    long unk_24;
    long unk_28;
    long unk_2c;
    long unk_30;
    int has_unk_08;
    long unk_38;
    int has_obstruction_factor;
    long unk_40;
    long unk_44;
    long unk_48;
    int has_streams;
    int has_unk_1c;
    int has_unk_20;
    int has_unk_24;
    int ready;
};

// A channel that the game gives the tracks of its multitrack resources to.
struct TrackChannel {
    long id;
    char name[0x100];
    TrackDataList data;
};

struct TrackChannelList {
    TrackChannel *items;
    long count;
};

// The same as the project file holds it.
struct TrackChannelName {
    char name[0x100];
    long id;
};

struct TrackChannelNameList {
    TrackChannelName *items;
    long count;
};

// A resource that the project names by its editor id.
struct NamedResource {
    long id;
    unsigned long resource_id;
    tdstBlockResourceMem *resource;
    float loop_speed;               // for a surface, the speed at which the sample plays at its own pitch
    float contact_time;             // for a surface, how long an impact touches it, in seconds
};

struct NamedResourceList {
    NamedResource *items;
    long count;
};

// The fades of a project whose events do not set their own.
struct DefaultFades {
    SndReal theme_in;
    SndReal theme_out;
    SndReal fade_in;
    SndReal fade_out;
    SndReal cross;
    SndReal volume;
    SND_tdeFadeType theme_in_type;
    SND_tdeFadeType theme_out_type;
    SND_tdeFadeType fade_in_type;
    SND_tdeFadeType fade_out_type;
    SND_tdeFadeType cross_type;
    SND_tdeFadeType volume_type;
};

// guess: what the project tells the renderer
struct RendererProjectData {
    long version;
    struct {
        void *data;
        long size;
    } blocks[2];
};

int SetRendererData(const RendererProjectData *data);
int SetRendererProjectData(const RendererProjectData *data);

extern ProjectInfo GProjectInfo;

#define PLATFORM_COUNT 5

extern OcclusionValues *GOcclusionMaterials;
extern long GOcclusionMaterialCount;
extern ReverbEffect *GReverbEffects;
extern long GReverbEffectCount;
extern DefaultFades GDefaultFades;
extern const char GPlatformNames[PLATFORM_COUNT][10];
extern long GPlatformValues[PLATFORM_COUNT];

int InitProjectInfo();
const char *GetPlatformName(long platform);
long FindPlatform(const char *name);
long GetPlatformValue(long platform);
void SetStreamCount(long count);
long GetStreamCount();
void SetStreamBufferTime(long time);
void SetObstructionFactor(float factor);
float GetObstructionLFRatio();
long GetStreamBufferTime();
void SetTrackChannels(TrackChannelNameList *list);
TrackDataList *FindTrackData(long id);
long FindTrackChannel(const char *name);
OcclusionValues *GetOcclusionMaterial(long id);
ReverbEffect *GetReverbEffect(long id);
void SetProjectUnk08(long value);
NamedResource *GetNamedResource(long id);
void SetProjectUnk1c(long value);
void SetProjectUnk20(long value);
void SetProjectUnk24(long value);
void SetProjectUnk28(long value);
void SetProjectUnk2c(long value);
void SetProjectUnk30(long value);
void ResolveNamedResources();

void __stdcall SetThemeFadeInTime(SndReal time);
void __stdcall SetThemeFadeInShape(SND_tdeFadeType type);
void __stdcall SetThemeFadeOutTime(SndReal time);
void __stdcall SetThemeFadeOutShape(SND_tdeFadeType type);
void __stdcall SetDefaultFadeIn(SndReal time);
void __stdcall SetDefaultFadeInType(SND_tdeFadeType type);
void __stdcall SetDefaultFadeOut(SndReal time);
void __stdcall SetDefaultFadeOutType(SND_tdeFadeType type);
void __stdcall SetDefaultCrossFade(SndReal time);
void __stdcall SetDefaultCrossFadeType(SND_tdeFadeType type);
void __stdcall SetDefaultVolumeFade(SndReal time);
void __stdcall SetDefaultVolumeFadeType(SND_tdeFadeType type);
SndReal GetThemeFadeInTime();
SND_tdeFadeType GetThemeFadeInShape();
SndReal GetThemeFadeOutTime();
SND_tdeFadeType GetThemeFadeOutShape();
SndReal GetDefaultFadeIn();
SND_tdeFadeType GetDefaultFadeInType();
SndReal GetDefaultCrossFade();
SND_tdeFadeType GetDefaultCrossFadeType();
SndReal GetDefaultVolumeFade();
SND_tdeFadeType GetDefaultVolumeFadeType();

#endif
