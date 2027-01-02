// propagation_volume.cpp -- the library's interface for volumes, rates and callbacks
#include "propagation_manager.h"

// DPSP_SetObjectVolume
void DPSP_SetObjectVolume(void *object, PropagationCallbacks *callbacks, float volume, float fade,
                          SND_tdeFadeType fade_type)
{
    SoundSectionLock lock(GPropagationSection);

    if (GPropagation) {
        GPropagation->SetObjectVolume(object, callbacks, volume, fade, fade_type);
    }
}

// DPSP_SetTypeVolume
void DPSP_SetTypeVolume(float volume, float fade, SND_tdeFadeType fade_type)
{
    SoundSectionLock lock(GPropagationSection);

    if (GPropagation) {
        GPropagation->SetTypeVolume(volume, fade, fade_type);
    }
}

// DPSP_GetObjectVolume
float DPSP_GetObjectVolume(void *object, PropagationCallbacks *callbacks)
{
    SoundSectionLock lock(GPropagationSection);

    if (GPropagation) {
        return GPropagation->GetObjectVolume(object, callbacks);
    }
    return 0.0f;
}

// DPSP_SetVolume
void DPSP_SetVolume(float volume)
{
    SoundSectionLock lock(GPropagationSection);

    if (GPropagation) {
        GPropagation->SetVolume(volume);
    }
}

// DPSP_GetVolume
float DPSP_GetVolume()
{
    SoundSectionLock lock(GPropagationSection);

    if (GPropagation) {
        return GPropagation->GetVolume();
    }
    return 0.0f;
}

// DPSP_Init: makes the library's state and its type of sound objects
int DPSP_Init(SndReal *volume)
{
    if (GPropagation) {
        return 0;
    }
    GPropagationSection = new SoundSection;
    SoundSectionLock lock(GPropagationSection);

    GPropagation = new PropagationManager;
    if (GPropagation) {
        GPropagation->volume = volume;
        GPropagation->object_type = AddObjectType(&GPropagation->callbacks, volume);
        SetRollOffCallback(GPropagation->object_type, GPropagation->get_roll_off);
        return 1;
    }
    return 0;
}

// DPSP_SetListenerCallback: how the library asks the game for the listener's position
void DPSP_SetListenerCallback(const ListenerCallbacks *callbacks)
{
    SoundSectionLock lock(GPropagationSection);

    if (GPropagation) {
        GPropagation->listener_callback = callbacks->get_location;
    }
}

// DPSP_SetAxesCallback: how the library asks the game for the listener's axes
void DPSP_SetAxesCallback(const AxesCallbacks *callbacks)
{
    SoundSectionLock lock(GPropagationSection);

    if (GPropagation) {
        GPropagation->axes_callback = callbacks->get_axes;
    }
}

// DPSP_SetDistancePerAngle
float DPSP_SetDistancePerAngle(float distance)
{
    SoundSectionLock lock(GPropagationSection);

    if (GPropagation) {
        return GPropagation->SetDistancePerAngle(distance);
    }
    return 0.0f;
}

// DPSP_SetUpdateRate
float DPSP_SetUpdateRate(float rate)
{
    SoundSectionLock lock(GPropagationSection);

    if (GPropagation) {
        return GPropagation->SetUpdateRate(rate);
    }
    return 0.0f;
}
