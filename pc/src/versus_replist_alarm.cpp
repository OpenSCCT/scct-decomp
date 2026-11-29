// versus_replist_alarm.cpp -- ASAlarm::GetOptimizedRepList
#include "versus_build.h"
#include "versus_replist_alarm.h"

// ASAlarm::GetOptimizedRepList
INT *ASAlarm::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                  UPackageMap *Map, UActorChannel *Channel)
{
    if (Role == ROLE_Authority) {
        if (bNetInitial) {
            DOREP(ASAlarm, Duration);
            DOREP(ASAlarm, MessagePriority);
        }
        DOREP(ASAlarm, bAlarmOn);
        DOREP(ASAlarm, StartTime);
    }
    return Ptr;
}
