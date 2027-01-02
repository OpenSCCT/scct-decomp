// sound_project.h -- the project file of the sound library
#ifndef CAMPAIGN_LIB_DARE_SOUND_PROJECT_H
#define CAMPAIGN_LIB_DARE_SOUND_PROJECT_H

#include "project_info.h"
#include "sound3d_player.h"
#include "sound_banks.h"
#include "sound_files.h"

// All names are invented unless a message of the program says otherwise.

#define PROJECT_NAME_SIZE 0x24

struct ReverbEffectList {
    ReverbEffect *items;
    long count;
};

struct OcclusionValuesList {
    OcclusionValues *items;
    long count;
};

// The start of the project file. An address in it counts from the start of the data.
struct ProjectFile {
    long version;
    long name_length;
    tdstProjectDesc desc;
    long unk_14;
    long stream_count;
    float obstruction_factor;
    long unk_20;
    long unk_24;
    long unk_28;
    long unk_2c;
    long unk_30;
    long unk_34;
    long data_offset;
    long data_size;
    long stream_buffer_time;
    ReverbEffectList reverbs;
    OcclusionValuesList occlusions;
    TrackChannelNameList track_channels;
    NamedResourceList named_resources;
    BankDescriptorList banks;
    SndTocData toc;
    RendererProjectData renderer;
    DefaultFades fades;
    RollOffParam roll_off;
    unsigned long event_name_support;
};

// The words that g_stProjectDesc names in the older files are the member desc.
extern ProjectFile GProjectFile;
extern char GProjectName[PROJECT_NAME_SIZE];

void SetReverbEffects(const ReverbEffectList *list);
void SetOcclusionMaterials(const OcclusionValuesList *list);
void SetNamedResources(const NamedResourceList *list);
void SetStandardRollOff(const FloatRollOff *roll_off);

int __stdcall LoadProject(const char *name);
int CloseProject();
int __stdcall InitEvent(SoundEvent *event, unsigned char *data);
long GetEventCount();
int __stdcall GetEventIds(unsigned long *ids, unsigned long size);
long GetProjectLoadMode();
int IsProjectLocalised();
long GetEventId(const SoundEvent *event);

#endif
