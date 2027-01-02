// propagation_settings.cpp -- volumes, rates and the listener's place as the game reads and sets them
#include "propagation_manager.h"

// PropagationManager::NewEventId
long PropagationManager::NewEventId()
{
    if (++last_event_id == -1) {
        last_event_id = 1;
    }
    return last_event_id;
}

// PropagationManager::SetTypeVolume
void PropagationManager::SetTypeVolume(float volume, float fade, SND_tdeFadeType fade_type)
{
    FadeVolumeOfType(object_type, volume, fade, fade_type);
}

// PropagationManager::SetVolume
void PropagationManager::SetVolume(float value)
{
    WriteVolume(volume, value);
}

// PropagationManager::SetDistancePerAngle: returns the value it replaces
float PropagationManager::SetDistancePerAngle(float distance)
{
    float old = distance_per_angle * 180.0f;

    distance_per_angle = distance * (1.0f / 180.0f);
    return old;
}

// PropagationManager::GetListenerPosition
void PropagationManager::GetListenerPosition(ZonePosition *position, SNDZone **zone)
{
    position->x = listener.position.x;
    position->y = listener.position.y;
    *zone = listener.position.zone;
}

// PropagationManager::GetListenerAxes
void PropagationManager::GetListenerAxes(ZonePosition *first, ZonePosition *second)
{
    if (axes_callback) {
        axes_callback(first, second);
        return;
    }
    first->x = 0.0f;
    first->y = 1.0f;
    second->x = 1.0f;
    second->y = 0.0f;
}
