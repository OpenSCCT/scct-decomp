// propagation_listener.cpp -- asks the game where its listener and its sounds are
#include "propagation_manager.h"
#include <math.h>

// PropagationManager::UpdateListener
int PropagationManager::UpdateListener()
{
    SoundSectionLock lock(GPropagationSection);
    ZonePosition position;
    SNDZone *zone;

    listener_callback(&position, &listener.height, &zone);
    listener.position.x = position.x;
    listener.zone = zone;
    listener.position.zone = zone;
    listener.position.y = position.y;
    listener.moved = zone != heard_listener.zone
        || fabs(position.x - heard_listener.position.x) > MOVED_DISTANCE
        || fabs(position.y - heard_listener.position.y) > MOVED_DISTANCE;
    if (!zone) {
        SND_fn_vDisplayError(E_uwSndGenericWarning, "An invalid zone was given in micro CallBack\n");
        return 0;
    }
    return 1;
}

// PropagationManager::UpdateSound: says whether the sound needs another path
int PropagationManager::UpdateSound(TravellingSound *sound)
{
    ZoneLocation location;
    SNDZone *zone;

    sound->callbacks->get_location(sound->game_object, &location, &zone);
    if (!zone) {
        SND_fn_vDisplayError(E_uwSndGenericWarning, "An invalid zone was given in Object CallBack\n");
        return 0;
    }
    sound->moved = sound->zone != zone
        || fabs(sound->position.x - location.x) > MOVED_DISTANCE
        || fabs(sound->position.y - location.y) > MOVED_DISTANCE;
    if (!sound->moved && !listener.moved) {
        return 0;
    }
    if (sound->nodes_valid) {
        sound->nodes_valid = !sound->moved;
    }
    if (sound->openings_valid) {
        sound->openings_valid = !sound->moved;
    }
    sound->position.x = location.x;
    sound->zone = zone;
    sound->position.y = location.y;
    sound->height = location.height;
    sound->position.zone = zone;
    sound->unk_90 = 0;
    return 1;
}
