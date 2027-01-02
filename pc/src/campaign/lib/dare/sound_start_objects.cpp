// sound_start_objects.cpp -- the two global objects of the sound library that are set up at the start
//
// Both have a data section of their own, which the byte gate needs to tell them apart.
#include "rdsound3d.h"
#include "sound_manager.h"

Voice *PlaySampleVoice(void *owner, Sample **sample, const VoiceParam *param, long priority, long unknown);
void StopSampleVoice(Voice *voice, void *owner, int drop);
int UpdateSampleVoice(Voice *voice, void *owner, const VoiceParam *param);
void PauseSampleVoice(Voice *voice, void *owner);
void ResumeSampleVoice(Voice *voice, void *owner);
long GetSampleVoiceTime(Voice *voice, void *owner);
int IsSampleVoiceActive(Voice *voice, void *owner);
int CanSampleVoiceWait(void *owner, Sample **sample);
long GetSampleVoiceGroup(Sample **sample, void *owner);

// SndManager::SndManager: nothing plays yet
inline SndManager::SndManager()
{
    initialized = 0;
    m_pRenderer = 0;
    output = 0;
    mixer = 0;
    next_stream_id = 0;
    rate = 0;
    position_format = 0;
    mixer_pitch = 0x10000;
    unk_94 = 1;
    output_mode = 1;
    calls.create = PlaySampleVoice;
    calls.stop = StopSampleVoice;
    calls.update = UpdateSampleVoice;
    calls.pause = PauseSampleVoice;
    calls.resume = ResumeSampleVoice;
    calls.get_time = GetSampleVoiceTime;
    calls.is_active = IsSampleVoiceActive;
    calls.can_wait = CanSampleVoiceWait;
    calls.get_group = GetSampleVoiceGroup;
}

// SndManager::~SndManager: ends its members
inline SndManager::~SndManager()
{
}

#pragma bss_seg(".bss$01")
static GUID s_algorithm = DS3DALG_NO_VIRTUALIZATION;    // G3DAlgorithm, 0x1132e9d0
#pragma bss_seg(".bss$02")
static SndManager s_manager;                            // GSndManager, 0x1132ea08
#pragma bss_seg()
