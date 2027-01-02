// propagation_callbacks.cpp -- what the sound engine asks about a travelling sound, asked of the game
#include "propagation_manager.h"

// GetTravellingSpeed
void __stdcall GetTravellingSpeed(void *object, FloatVector *speed)
{
    TravellingSound *sound = (TravellingSound *)object;

    sound->callbacks->get_speed(sound->game_object, speed);
}

// GetTravellingExtras
void __stdcall GetTravellingExtras(void *object, SoundEvent *event, float *pitch, float *pan,
                                   float *volume)
{
    TravellingSound *sound = (TravellingSound *)object;

    sound->callbacks->get_extras(sound->game_object, event, pitch, pan, volume);
}

// GetTravellingSwitch
long __stdcall GetTravellingSwitch(void *object, long id)
{
    TravellingSound *sound = (TravellingSound *)object;

    return sound->callbacks->get_switch(sound->game_object, id);
}

// GetTravellingLayer
long __stdcall GetTravellingLayer(void *object, long index, int is_switch)
{
    TravellingSound *sound = (TravellingSound *)object;

    return sound->callbacks->get_layer(sound->game_object, index, is_switch);
}

// IsTravellingSoundHeard
int __stdcall IsTravellingSoundHeard(void *object, void *microphone)
{
    TravellingSound *sound = (TravellingSound *)object;

    return sound->callbacks->is_heard(sound->game_object, microphone);
}

// GetTravellingRollOff
int __stdcall GetTravellingRollOff(void *object, FloatRollOff *roll_off)
{
    TravellingSound *sound = (TravellingSound *)object;

    if (sound->callbacks->get_roll_off) {
        return sound->callbacks->get_roll_off(sound->game_object, roll_off);
    }
    return 0;
}
