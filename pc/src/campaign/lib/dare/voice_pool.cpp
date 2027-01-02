// voice_pool.cpp -- shares the few voices of a sample between the sounds that want to play it

#include "voice_pool.h"
#include "sound_library.h"

#define MIN_AUDIBLE_VOLUME ((long)0xffd00000)
#define FIRST_AGE 0x8000000
#define LAST_AGE 0x10000000

unsigned long GetSampleCost(Sample *sample);

// VoicePool::VoicePool
VoicePool::VoicePool()
{
    voices.first = 0;
    voices.last = 0;
    voices.count = 0;
    initialized = 0;
    next_age = 0;
    capacity = 0;
    callbacks = 0;
    groups = 0;
    group_count = 0;
}

// VoicePool::Free
void VoicePool::Free(PooledVoice *voice)
{
    LinkedList<PooledVoice>::Unlink(voice);
    SND_fn_vFreeSnd(voice);
}

// VoicePool::Start
void VoicePool::Start(PooledVoice *voice)
{
    voice->voice = callbacks->create(voice->owner, &voice->sample, &voice->param, voice->priority, voice->unk_14);
    voice->state = voice->voice == (Voice *)-1 ? PooledVoice::STATE_DROPPED : PooledVoice::STATE_PLAYING;
}

// VoicePool::Suspend
void VoicePool::Suspend(PooledVoice *voice, int drop)
{
    if (voice->state != PooledVoice::STATE_WAITING) {
        callbacks->stop(voice->voice, voice->owner, drop);
    }
    voice->state = drop ? PooledVoice::STATE_DROPPED : PooledVoice::STATE_WAITING;
}

// VoicePool::Sort: moves the voice to its place: by priority, then by volume, then by age
void VoicePool::Sort(PooledVoice *voice)
{
    LinkedList<PooledVoice>::Unlink(voice);

    PooledVoice *position = voices.first;
    while (position && position->priority > voice->priority) {
        position = position->next;
    }
    if (position && position->priority == voice->priority) {
        while (position && position->volume > voice->volume && position->priority == voice->priority) {
            position = position->next;
        }
        if (position && position->volume == voice->volume && position->priority == voice->priority) {
            while (position && position->age > voice->age && position->priority == voice->priority
                   && position->volume == voice->volume) {
                position = position->next;
            }
        }
    }
    if (position == 0) {
        APPEND_TO_LIST(voices, voice);
    } else {
        LinkedList<PooledVoice>::InsertBefore(position, voice);
    }
}

// VoicePool::Share: gives the real voices to the first sounds of the list
void VoicePool::Share()
{
    unsigned long used = 0;
    unsigned long i;
    PooledVoice *voice;

    for (i = 0; i < group_count; i++) {
        groups[i].used = 0;
    }
    for (voice = voices.first; voice; voice = voice->next) {
        if (voice->state != PooledVoice::STATE_DROPPED) {
            if (voice->cost + used <= capacity
                && groups[voice->group].used + voice->cost <= groups[voice->group].limit
                && (voice->volume > MIN_AUDIBLE_VOLUME || !voice->unk_14)) {
                used += voice->cost;
                groups[voice->group].used += voice->cost;
            } else {
                Suspend(voice, !callbacks->can_wait(voice->owner, &voice->sample));
            }
        }
    }
    used = 0;
    for (i = 0; i < group_count; i++) {
        groups[i].used = 0;
    }
    for (voice = voices.first; voice; voice = voice->next) {
        if (voice->state != PooledVoice::STATE_DROPPED) {
            if (voice->cost + used > capacity) {
                break;
            }
            if (groups[voice->group].used + voice->cost <= groups[voice->group].limit
                && (voice->volume > MIN_AUDIBLE_VOLUME || !voice->unk_14)) {
                if (voice->state != PooledVoice::STATE_PLAYING && !voice->paused) {
                    Start(voice);
                }
                if (voice->state == PooledVoice::STATE_PLAYING) {
                    used += voice->cost;
                    groups[voice->group].used += voice->cost;
                }
            }
        }
    }
}

// VoicePool::CreateVoice
PooledVoice *VoicePool::CreateVoice(Sample *sample, void *owner, const VoiceParam *param, long priority, long unknown)
{
    PooledVoice *voice = (PooledVoice *)SND_fn_pvMallocSnd(sizeof(PooledVoice));

    if (!voice) {
        return (PooledVoice *)-1;
    }
    voice->previous = 0;
    voice->list = 0;
    voice->next = 0;
    APPEND_TO_LIST(voices, voice);
    voice->state = PooledVoice::STATE_NEW;
    voice->voice = (Voice *)-2;
    voice->owner = owner;
    voice->cost = GetSampleCost(sample);
    voice->volume = SND_fn_rGetNormeSxd(*param);
    if (next_age >= LAST_AGE) {
        for (PooledVoice *other = voices.first; other; other = other->next) {
            other->age -= FIRST_AGE;
            if (other->age < 0) {
                other->age = 0;
            }
        }
        next_age = FIRST_AGE;
    }
    voice->age = next_age++;
    voice->priority = priority;
    voice->unk_14 = unknown;
    voice->sample = sample;
    voice->param = *param;
    voice->paused = 0;
    voice->group = !callbacks->get_group ? 0 : callbacks->get_group(&sample, voice->owner);
    Sort(voice);
    Share();
    if (voice->voice == (Voice *)-1) {
        Free(voice);
        return (PooledVoice *)-1;
    }
    return voice;
}

// VoicePool::UpdateVoice
int VoicePool::UpdateVoice(PooledVoice *voice, const VoiceParam *param)
{
    switch (voice->state) {
    case PooledVoice::STATE_PLAYING:
        if (!callbacks->update(voice->voice, voice->owner, param)) {
            voice->state = PooledVoice::STATE_DROPPED;
            Free(voice);
            return 0;
        }
        break;
    case PooledVoice::STATE_WAITING:
        break;
    case PooledVoice::STATE_DROPPED:
        Free(voice);
        return 0;
    default:
        return 0;
    }
    voice->param = *param;
    voice->volume = SND_fn_rGetNormeSxd(*param);
    Sort(voice);
    return 1;
}

// VoicePool::IsVoiceActive
int VoicePool::IsVoiceActive(PooledVoice *voice)
{
    switch (voice->state) {
    case PooledVoice::STATE_PLAYING:
        if (!callbacks->is_active(voice->voice, voice->owner)) {
            voice->state = PooledVoice::STATE_DROPPED;
            Free(voice);
            return 0;
        }
        return 1;
    case PooledVoice::STATE_WAITING:
        return 1;
    case PooledVoice::STATE_DROPPED:
        Free(voice);
        return 0;
    }
    return 0;
}

// VoicePool::StopVoice
void VoicePool::StopVoice(PooledVoice *voice)
{
    if (voice->state == PooledVoice::STATE_PLAYING) {
        callbacks->stop(voice->voice, voice->owner, 1);
        voice->state = PooledVoice::STATE_DROPPED;
    }
    voice->state = PooledVoice::STATE_DROPPED;
    Free(voice);
}

// VoicePool::Update
void VoicePool::Update()
{
    Share();
}

// VoicePool::Init
int VoicePool::Init(const VoicePoolCallbacks *new_callbacks, long count)
{
    long limit = count;

    return Init(new_callbacks, count, &limit, 1);
}
