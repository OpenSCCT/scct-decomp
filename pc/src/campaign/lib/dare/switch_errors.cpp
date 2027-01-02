// switch_errors.cpp -- what is wrong with the events that a switch chooses from (sound3d.c)
#include "sound3d_player.h"

// VIEW: functions of sound3d.c that stand in other files, to be joined with sound3d_player.h
void AddEventErrors(SoundEvent *event, long *errors);

// AddSwitchEventErrors: collects the faults of all events a switch can play (name invented)
void AddSwitchEventErrors(SoundEvent *event, long *errors)
{
    const EventChoice *choice = event->selection.choices;

    for (int i = 0; i < event->selection.choice_count; i++, choice++) {
        SoundEvent *chosen = (SoundEvent *)SND_fn_hGetSoundEventHandleFromEditorId(choice->event_id);

        if (chosen) {
            AddEventErrors(chosen, errors);
        } else {
            *errors |= ERRORS_NOT_LOADED;
        }
    }
    if (event->selection.default_event) {
        AddEventErrors(event->selection.default_event, errors);
    }
}
