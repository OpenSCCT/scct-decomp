// synth_player.cpp -- the sounds that the synthesizer makes for impacts, rolling and scraping

#include "synth_player.h"
#include "sound_manager.h"

#include <stdio.h>

// The words "impact", "rolling" and "scraping" are from messages of the program. All names are invented.

#define NO_TIME (-1 << 16)

int LoadSynthHeader(const tdstBlockResourceDisk *disk, tdstBlockResourceMem *resource);
int LoadSynth(const tdstBlockResourceDisk *disk, tdstBlockResourceMem *resource, unsigned char *data);
int IsResourceLooped(tdstBlockResourceMem *resource);
void AddLoadedErrors(tdstBlockResourceMem *resource, long *errors);

// SynthVoice: a sound that begins
SynthVoice::SynthVoice(SoundVoice *new_voice, long new_id, long new_kind,
                       tdstBlockResourceMem *new_resource)
    : is_stopping(0), has_ended(0), kind(new_kind), id(new_id), voice(new_voice), group(0),
      resource(new_resource)
{
}

// SynthVoice::operator new: takes the memory from the sound library
void *SynthVoice::operator new(unsigned int size)
{
    return SND_fn_pvMallocSnd(size);
}

// SynthVoice::operator delete: gives the memory back to the sound library
void SynthVoice::operator delete(void *memory)
{
    SND_fn_vFreeSnd(memory);
}

// SynthGroup::operator new: takes the memory from the sound library
void *SynthGroup::operator new(unsigned int size)
{
    return SND_fn_pvMallocSnd(size);
}

// SynthGroup::operator delete: gives the memory back to the sound library
void SynthGroup::operator delete(void *memory)
{
    SND_fn_vFreeSnd(memory);
}

// SynthGroup::GetId: the id that the sounds of the group share
long SynthGroup::GetId()
{
    return id;
}

// SynthPlayer::PauseImpact: pauses the sound of an impact
void SynthPlayer::PauseImpact(SynthVoice *voice)
{
    if (!voice->has_ended) {
        SndManager::GetInstance()->PauseVoice(voice->voice);
    }
}

// SynthPlayer::PauseRolling: pauses the sound of rolling
void SynthPlayer::PauseRolling(SynthVoice *voice)
{
    if (!voice->has_ended) {
        SndManager::GetInstance()->PauseVoice(voice->voice);
    }
}

// SynthPlayer::PauseScraping: pauses the sound of scraping
void SynthPlayer::PauseScraping(SynthVoice *voice)
{
    if (!voice->has_ended) {
        SndManager::GetInstance()->PauseVoice(voice->voice);
    }
}

// SynthPlayer::ResumeImpact: resumes the sound of an impact
void SynthPlayer::ResumeImpact(SynthVoice *voice)
{
    if (!voice->has_ended) {
        SndManager::GetInstance()->ResumeVoice(voice->voice);
    }
}

// SynthPlayer::ResumeRolling: resumes the sound of rolling
void SynthPlayer::ResumeRolling(SynthVoice *voice)
{
    if (!voice->has_ended) {
        SndManager::GetInstance()->ResumeVoice(voice->voice);
    }
}

// SynthPlayer::ResumeScraping: resumes the sound of scraping
void SynthPlayer::ResumeScraping(SynthVoice *voice)
{
    if (!voice->has_ended) {
        SndManager::GetInstance()->ResumeVoice(voice->voice);
    }
}

// SynthPlayer::GetImpactTime: a time of the sound of an impact
SndReal SynthPlayer::GetImpactTime(SynthVoice *voice)
{
    if (!voice->has_ended) {
        return SndManager::GetInstance()->GetSynthTime(voice->voice, 0);
    }
    return NO_TIME;
}

// SynthPlayer::GetRollingTime: a time of the sound of rolling
SndReal SynthPlayer::GetRollingTime(SynthVoice *voice)
{
    if (!voice->has_ended) {
        return SndManager::GetInstance()->GetSynthTime(voice->voice, 1);
    }
    return NO_TIME;
}

// SynthPlayer::GetScrapingTime: a time of the sound of scraping
SndReal SynthPlayer::GetScrapingTime(SynthVoice *voice)
{
    if (!voice->has_ended) {
        return SndManager::GetInstance()->GetSynthTime(voice->voice, 2);
    }
    return NO_TIME;
}

// SynthPlayer::LoadHeader: loads the description of a resource
int SynthPlayer::LoadHeader(const tdstBlockResourceDisk *disk, tdstBlockResourceMem *resource)
{
    return LoadSynthHeader(disk, resource);
}

// SynthPlayer::Load: loads a resource
int SynthPlayer::Load(const tdstBlockResourceDisk *disk, tdstBlockResourceMem *resource,
                      unsigned char *data)
{
    return LoadSynth(disk, resource, data);
}

// SynthPlayer::GetState: whether a resource plays without an end
int SynthPlayer::GetState(tdstBlockResourceMem *resource)
{
    return IsResourceLooped(resource) ? 2 : 1;
}

// SynthPlayer::AddErrors: adds what a resource lacks
void SynthPlayer::AddErrors(tdstBlockResourceMem *resource, long *errors)
{
    AddLoadedErrors(resource, errors);
}

// SynthPlayer::GetLength: the length of a resource, which nobody knows
long SynthPlayer::GetLength(tdstBlockResourceMem *resource)
{
    return NO_TIME;
}

// GetSynthPlayer: the only player of the synthesizer
SynthPlayer *GetSynthPlayer()
{
    return &GSynthPlayer;
}

// SynthGroup::IsCurrent: whether no newer sound took the place of a sound
int SynthGroup::IsCurrent(SynthVoice *voice)
{
    if (voice->kind != SYNTH_START_IMPACT) {
        return voices.GetAt(voices.GetFirst()) == voice;
    }
    return voices.GetCount() <= 1;
}

// SynthPlayer::FindGroup: the group with an id
SynthGroup *SynthPlayer::FindGroup(long id)
{
    SynthGroupList::Node *position = groups.GetFirst();

    while (position) {
        SynthGroup *group = groups.GetNext(position);

        if (group->GetId() == id) {
            return group;
        }
    }
    return 0;
}

// SynthPlayer::EndVoices: marks the sounds with an id as ended
void SynthPlayer::EndVoices(long id)
{
    SynthVoiceList::Node *position = voices.GetFirst();

    while (position) {
        SynthVoice *voice = voices.GetNext(position);

        if (voice->id == id && !voice->has_ended) {
            voice->has_ended = 1;
            voice->voice = NO_SOUND_VOICE;
        }
    }
}

// SynthPlayer::EndVoices: marks the sounds of one kind with an id as ended
void SynthPlayer::EndVoices(long id, long kind)
{
    SynthVoiceList::Node *position = voices.GetFirst();

    while (position) {
        SynthVoice *voice = voices.GetNext(position);

        if (voice->id == id && voice->kind == kind && !voice->has_ended) {
            voice->has_ended = 1;
            voice->voice = NO_SOUND_VOICE;
        }
    }
}

// SynthPlayer::FindVoice: the playing voice of one kind with an id
SoundVoice *SynthPlayer::FindVoice(long id, long kind)
{
    SynthVoiceList::Node *position = voices.GetFirst();
    SoundVoice *result = NO_SOUND_VOICE;

    while (position) {
        SynthVoice *voice = voices.GetNext(position);

        if (voice->id == id && voice->kind == kind && !voice->has_ended) {
            result = voice->voice;
            break;
        }
    }
    return result;
}

// SynthPlayer::FindVoice: the playing voice with an id
SoundVoice *SynthPlayer::FindVoice(long id)
{
    SynthVoiceList::Node *position = voices.GetFirst();

    while (position) {
        SynthVoice *voice = voices.GetNext(position);

        if (voice->id == id && !voice->has_ended) {
            return voice->voice;
        }
    }
    return NO_SOUND_VOICE;
}

// SynthPlayer::Refresh: works out the factors of the sounds of a changed resource again
void SynthPlayer::Refresh(long resource_id)
{
    SynthVoiceList::Node *position = voices.GetFirst();

    while (position) {
        SynthVoice *voice = voices.GetNext(position);

        if (!voice->has_ended) {
            SndManager::GetInstance()->RefreshSynth(voice->voice, resource_id);
        }
    }
}

// SynthGroup::Add: makes a sound the current one
void SynthGroup::Add(SynthVoice *voice)
{
    if (!voices.Find(voice)) {
        voices.AddFirst(voice);
    }
}

// SynthGroup::Remove: takes a sound out and tells whether others are left
int SynthGroup::Remove(SynthVoice *voice)
{
    SynthVoiceList::Node *node = voices.Find(voice);

    if (node) {
        voices.Remove(node);
    }
    return voices.GetCount() != 0;
}

// SynthGroup: a group without sounds
SynthGroup::SynthGroup(long new_id)
{
    id = new_id;
}

// SynthGroup::Clear: forgets every sound
void SynthGroup::Clear()
{
    voices.Clear();
}

// ~SynthGroup: forgets every sound
SynthGroup::~SynthGroup()
{
    Clear();
}

// SynthPlayer: a player without sounds
SynthPlayer::SynthPlayer()
{
}

// SynthPlayer::AddToGroup: puts a sound into the group with its id
SynthGroup *SynthPlayer::AddToGroup(SynthVoice *voice)
{
    SynthGroup *group = voice->group;

    if (!group) {
        group = FindGroup(voice->id);
        if (!group) {
            group = new SynthGroup(voice->id);
            if (!group) {
                return 0;
            }
            groups.AddLast(group);
        }
    }
    group->Add(voice);
    return group;
}

// SynthPlayer::RemoveFromGroup: takes a sound out of its group and deletes a group without sounds
void SynthPlayer::RemoveFromGroup(SynthVoice *voice)
{
    SynthGroup *group = voice->group;

    if (!group->Remove(voice)) {
        SynthGroupList::Node *node = groups.Find(group);

        if (node) {
            groups.Remove(node);
        }
        delete group;
    }
}

// SynthPlayer::NewVoice: keeps a sound that started
SynthVoice *SynthPlayer::NewVoice(SoundVoice *voice, long id, long kind, tdstBlockResourceMem *resource)
{
    SynthVoice *result = new SynthVoice(voice, id, kind, resource);

    if (!result) {
        return 0;
    }
    result->group = AddToGroup(result);
    voices.AddLast(result);
    return result;
}

// SynthPlayer::DeleteVoice: forgets a sound
void SynthPlayer::DeleteVoice(SynthVoice *voice)
{
    if (voice) {
        SynthVoiceList::Node *node = voices.Find(voice);

        if (node) {
            voices.Remove(node);
        }
        RemoveFromGroup(voice);
        delete voice;
    }
}

// SynthPlayer::Start: starts a sound, which goes on with the voice of an earlier one with its id
SynthVoice *SynthPlayer::Start(long id, tdstBlockResourceMem **resource, const VoiceParam *param,
                               const SynthCommand *command, void *owner, long priority)
{
    long kind = command->kind;
    SoundVoice *voice = FindVoice(id, kind);

    if (voice != NO_SOUND_VOICE) {
        EndVoices(id, kind);
    } else {
        voice = FindVoice(id);
    }
    voice = SndManager::GetInstance()->StartSynth(voice, resource, owner, param, command, priority);
    if (voice != NO_SOUND_VOICE) {
        SynthVoice *result = NewVoice(voice, id, command->kind, *resource);

        if (result) {
            return result;
        }
    }
    return (SynthVoice *)-1;
}

// SynthPlayer::StartImpact: starts the sound of an impact
SynthVoice *SynthPlayer::StartImpact(long id, tdstBlockResourceMem **resource, const VoiceParam *param,
                                  const SynthParam *synth_param, void *owner, long priority)
{
    SynthCommand command;

    command.kind = SYNTH_START_IMPACT;
    command.values[0] = synth_param->values[0];
    command.values[1] = synth_param->values[1];
    command.values[2] = synth_param->values[2];
    command.values[3] = synth_param->values[3];
    return Start(id, resource, param, &command, owner, priority);
}

// SynthPlayer::StartRolling: starts the sound of rolling
SynthVoice *SynthPlayer::StartRolling(long id, tdstBlockResourceMem **resource, const VoiceParam *param,
                                  const SynthParam *synth_param, void *owner, long priority)
{
    SynthCommand command;

    command.kind = SYNTH_START_ROLLING;
    command.values[0] = synth_param->values[0];
    command.values[1] = synth_param->values[1];
    command.values[2] = synth_param->values[2];
    command.values[3] = synth_param->values[3];
    command.values[4] = synth_param->values[4];
    return Start(id, resource, param, &command, owner, priority);
}

// SynthPlayer::StartScraping: starts the sound of scraping
SynthVoice *SynthPlayer::StartScraping(long id, tdstBlockResourceMem **resource, const VoiceParam *param,
                                  const SynthParam *synth_param, void *owner, long priority)
{
    SynthCommand command;

    command.kind = SYNTH_START_SCRAPING;
    command.values[0] = synth_param->values[0];
    command.values[1] = synth_param->values[1];
    command.values[2] = synth_param->values[2];
    command.values[3] = synth_param->values[3];
    return Start(id, resource, param, &command, owner, priority);
}

// SynthPlayer::HasEnded: whether a sound is over
int SynthPlayer::HasEnded(SynthVoice *voice)
{
    if (voice) {
        if (voice->has_ended) {
            DeleteVoice(voice);
            return 1;
        }
        if (!SndManager::GetInstance()->IsVoiceActive(voice->voice)) {
            EndVoices(voice->id);
            DeleteVoice(voice);
            return 1;
        }
        return 0;
    }
    return 1;
}

// SynthPlayer::IsImpactActive: whether the sound of an impact goes on
int SynthPlayer::IsImpactActive(SynthVoice *voice)
{
    if (voice) {
        if (voice->has_ended) {
            DeleteVoice(voice);
            return 0;
        }
        if (!SndManager::GetInstance()->IsSynthImpactPlaying(voice->voice) && !voice->group->IsCurrent(voice)) {
            DeleteVoice(voice);
            return 0;
        }
        return 1;
    }
    return 0;
}

// SynthPlayer::IsRollingActive: whether the sound of rolling goes on
int SynthPlayer::IsRollingActive(SynthVoice *voice)
{
    if (voice) {
        if (voice->has_ended) {
            DeleteVoice(voice);
            return 0;
        }
        if (!SndManager::GetInstance()->IsSynthRollingPlaying(voice->voice) && !voice->group->IsCurrent(voice)) {
            DeleteVoice(voice);
            return 0;
        }
        return 1;
    }
    return 0;
}

// SynthPlayer::IsScrapingActive: whether the sound of scraping goes on
int SynthPlayer::IsScrapingActive(SynthVoice *voice)
{
    if (voice) {
        if (voice->has_ended) {
            DeleteVoice(voice);
            return 0;
        }
        if (!SndManager::GetInstance()->IsSynthScrapingPlaying(voice->voice) && !voice->group->IsCurrent(voice)) {
            DeleteVoice(voice);
            return 0;
        }
        return 1;
    }
    return 0;
}

// SynthPlayer::UpdateParam: gives a sound its parameters; false when it has ended
int SynthPlayer::UpdateParam(SynthVoice *voice, const VoiceParam *param)
{
    if (voice) {
        if (voice->has_ended) {
            DeleteVoice(voice);
            return 0;
        }
        if (!SndManager::GetInstance()->UpdateVoice(voice->voice, param)) {
            EndVoices(voice->id);
            DeleteVoice(voice);
            return 0;
        }
        return 1;
    }
    return 0;
}

// SynthPlayer::UpdateRolling: tells a sound of rolling about the contact; false when it has ended
int SynthPlayer::UpdateRolling(SynthVoice *voice, const SynthParam *synth_param)
{
    if (!IsRollingActive(voice)) {
        return 0;
    }
    if (!SndManager::GetInstance()->UpdateSynthRolling(voice->voice, synth_param)) {
        EndVoices(voice->id);
        DeleteVoice(voice);
        return 0;
    }
    return 1;
}

// SynthPlayer::UpdateScraping: tells a sound of scraping about the contact; false when it has ended
int SynthPlayer::UpdateScraping(SynthVoice *voice, const SynthParam *synth_param)
{
    if (!IsScrapingActive(voice)) {
        return 0;
    }
    if (!SndManager::GetInstance()->UpdateSynthScraping(voice->voice, synth_param)) {
        EndVoices(voice->id);
        DeleteVoice(voice);
        return 0;
    }
    return 1;
}

// SynthPlayer::Stop: ends a sound at once
void SynthPlayer::Stop(SynthVoice *voice)
{
    if (!HasEnded(voice)) {
        SndManager::GetInstance()->StopVoice(voice->voice);
        EndVoices(voice->id);
        DeleteVoice(voice);
    }
}

// SynthPlayer::StopImpact: lets the sound of an impact end; false when it is over
int SynthPlayer::StopImpact(SynthVoice *voice)
{
    if (HasEnded(voice)) {
        return 0;
    }
    voice->is_stopping = 1;
    int is_active = SndManager::GetInstance()->StopSynth(voice->voice, 0);
    if (!is_active) {
        EndVoices(voice->id);
        DeleteVoice(voice);
    }
    return is_active;
}

// SynthPlayer::StopRolling: lets the sound of rolling end; false when it is over
int SynthPlayer::StopRolling(SynthVoice *voice)
{
    if (HasEnded(voice)) {
        return 0;
    }
    voice->is_stopping = 1;
    int is_active = SndManager::GetInstance()->StopSynth(voice->voice, 1);
    if (!is_active) {
        EndVoices(voice->id);
        DeleteVoice(voice);
    }
    return is_active;
}

// SynthPlayer::StopScraping: lets the sound of scraping end; false when it is over
int SynthPlayer::StopScraping(SynthVoice *voice)
{
    if (HasEnded(voice)) {
        return 0;
    }
    voice->is_stopping = 1;
    int is_active = SndManager::GetInstance()->StopSynth(voice->voice, 2);
    if (!is_active) {
        EndVoices(voice->id);
        DeleteVoice(voice);
    }
    return is_active;
}

// SynthPlayer::StopSounds: ends the sounds of a resource that is about to go
void SynthPlayer::StopSounds(tdstBlockResourceMem *resource)
{
    SynthVoiceList::Node *position = voices.GetFirst();

    while (position) {
        SynthVoice *voice = voices.GetNext(position);

        if (voice->resource == resource) {
            char message[0x400] = "";

            sprintf(message,
                    "WARNING: Resource 0x%x needed to be stopped because an unload needs to be done.",
                    voice->resource->Id);
            SND_fn_vDisplayError(E_uwSndGenericWarning, message);
            switch (voice->kind) {
            case SYNTH_START_IMPACT:
            case SYNTH_START_ROLLING:
            case SYNTH_START_SCRAPING:
                Stop(voice);
                break;
            }
            voice->has_ended = 1;
        }
    }
}

// ~SynthPlayer: ends every sound
SynthPlayer::~SynthPlayer()
{
    while (voices.GetCount()) {
        SynthVoice *voice = voices.RemoveFirst();

        Stop(voice);
        DeleteVoice(voice);
    }
    while (groups.GetCount()) {
        SynthGroup *group = groups.RemoveFirst();

        delete group;
    }
}

// The members of the lists of this file.
template class SoundList<SynthVoice *, SynthVoice *const &>;
template class SoundList<SynthGroup *, SynthGroup *const &>;
