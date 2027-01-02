// propagation_sounds.cpp -- the library's interface for the sounds that travel through zones
#include "propagation_manager.h"

// DPSP_Disable: sounds are heard at their own position again
void DPSP_Disable()
{
    SoundSectionLock lock(GPropagationSection);

    if (GPropagation) {
        GPropagation->Enable(0);
    }
}

// DPSP_Enable
void DPSP_Enable()
{
    SoundSectionLock lock(GPropagationSection);

    if (GPropagation) {
        GPropagation->Enable(1);
    }
}

// DPSP_GetLoad: the share of its time the library's thread works, in percent
float DPSP_GetLoad(unsigned long *count)
{
    SoundSectionLock lock(GPropagationSection);

    if (GPropagation) {
        return GPropagation->GetLoad(count);
    }
    return -1.0f;
}

// DPSP_PlayEvent
long DPSP_PlayEvent(void *object, PropagationCallbacks *callbacks, SoundEvent *event,
                    long unused, float fade, SND_tdeFadeType fade_type)
{
    SoundSectionLock lock(GPropagationSection);

    if (GPropagation) {
        return GPropagation->PlayEvent(object, callbacks, event, fade, fade_type);
    }
    return -1;
}

// DPSP_IsEventPlaying
int DPSP_IsEventPlaying(long id)
{
    SoundSectionLock lock(GPropagationSection);

    if (GPropagation) {
        return GPropagation->IsPlaying(id);
    }
    return 0;
}

// DPSP_IsObjectPlaying
int DPSP_IsObjectPlaying(void *object, PropagationCallbacks *callbacks)
{
    SoundSectionLock lock(GPropagationSection);

    if (GPropagation) {
        return GPropagation->IsObjectActive(object, callbacks);
    }
    return -1;
}

// DPSP_GetPlayingTime
float DPSP_GetPlayingTime(long id)
{
    if (GPropagation) {
        return GPropagation->GetEventTime(id);
    }
    return -1.0f;
}

// DPSP_PauseObject
void DPSP_PauseObject(void *object, PropagationCallbacks *callbacks, float fade,
                      SND_tdeFadeType fade_type)
{
    SoundSectionLock lock(GPropagationSection);

    if (GPropagation) {
        GPropagation->PauseObject(object, callbacks, fade, fade_type);
    }
}

// DPSP_ResumeObject
void DPSP_ResumeObject(void *object, PropagationCallbacks *callbacks, float fade,
                       SND_tdeFadeType fade_type)
{
    SoundSectionLock lock(GPropagationSection);

    if (GPropagation) {
        GPropagation->ResumeObject(object, callbacks, fade, fade_type);
    }
}

// DPSP_PauseType: pauses every object that has these callbacks
void DPSP_PauseType(PropagationCallbacks *callbacks, float fade, SND_tdeFadeType fade_type)
{
    SoundSectionLock lock(GPropagationSection);

    if (GPropagation) {
        GPropagation->PauseType(callbacks, fade, fade_type);
    }
}

// DPSP_ResumeType
void DPSP_ResumeType(PropagationCallbacks *callbacks, float fade, SND_tdeFadeType fade_type)
{
    SoundSectionLock lock(GPropagationSection);

    if (GPropagation) {
        GPropagation->ResumeType(callbacks, fade, fade_type);
    }
}

// DPSP_StopObject
void DPSP_StopObject(void *object, PropagationCallbacks *callbacks, float fade,
                     SND_tdeFadeType fade_type)
{
    SoundSectionLock lock(GPropagationSection);

    if (GPropagation) {
        GPropagation->StopObject(object, callbacks, fade, fade_type);
    }
}

// DPSP_StopType
void DPSP_StopType(PropagationCallbacks *callbacks, float fade, SND_tdeFadeType fade_type)
{
    SoundSectionLock lock(GPropagationSection);

    if (GPropagation) {
        GPropagation->StopType(callbacks, fade, fade_type);
    }
}
