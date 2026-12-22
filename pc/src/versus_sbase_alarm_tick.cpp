// versus_sbase_alarm_tick.cpp -- an alarm tells its script when it goes on or off

#include "versus_sbase_hud_layout.h"

inline void ASAlarm::eventAlarmStateChange()
{
    ProcessEvent(FindFunctionChecked(NAME_AlarmStateChange, 0), 0, 0);
}

// ASAlarm::Tick
UBOOL ASAlarm::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    if (!AActor::Tick(DeltaTime, TickType))
        return 0;
    if (bAlarmOn != bLocalAlarmOn)
        eventAlarmStateChange();
    return 1;
}
