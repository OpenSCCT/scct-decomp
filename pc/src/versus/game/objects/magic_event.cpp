// magic_event.cpp -- SMagicEvent: groups of events sent at once or after a delay

#include "../gadgets/items_helpers.h"

struct AActor_eventTriggerEvent_Parms {
    FName   EventName;
    AActor *Other;
    APawn  *EventInstigator;
};

// TriggerEvent
inline void AActor::eventTriggerEvent(FName EventName, AActor *Other, APawn *EventInstigator)
{
    AActor_eventTriggerEvent_Parms Parms;
    Parms.EventName = EventName;
    Parms.Other = Other;
    Parms.EventInstigator = EventInstigator;
    ProcessEvent(FindFunctionChecked(NAME_TriggerEvent, 0), &Parms, 0);
}

// Whether an event of a group answers to a trigger or to its end. Name invented.
inline UBOOL AnswersTo(const FSuperEvent &Item, UBOOL bTrigger)
{
    return Item.ValidOn > EVT_Untrigger || (Item.ValidOn == EVT_Trigger && bTrigger)
        || (Item.ValidOn == EVT_Untrigger && !bTrigger);
}

// NativeTrigger: sends the events of every group, or puts them in the queue.
void ASMagicEvent::execNativeTrigger(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(AActor, Other);
    P_GET_OBJECT(APawn, EventInstigator);
    P_GET_UBOOL(bTrigger);
    P_FINISH;

    if (Other == StopActor) {
        EventQueue.Empty();
        return;
    }
    for (INT i = 0; i < Groups.Num(); i++) {
        if (Groups(i).Repeat > -1) {
            if (Groups(i).Sequence) {
                FSuperEvent &Item = Groups(i).EventGroup(Groups(i).SequenceIndex);
                if (AnswersTo(Item, bTrigger)) {
                    if (Item.Delay == 0.0f) {
                        SendEvent(Item, Other, EventInstigator);
                    } else {
                        EventQueue.Insert(0, 1);
                        EventQueue(0).Event = Groups(i).EventGroup(Groups(i).SequenceIndex);
                        EventQueue(0).Other = Other;
                        EventQueue(0).EventInstigator = EventInstigator;
                        EventQueue(0).Time = EventQueue(0).Event.Delay + XLevel->TimeSeconds;
                    }
                    Groups(i).SequenceIndex++;
                    if (Groups(i).SequenceIndex >= Groups(i).EventGroup.Num()) {
                        Groups(i).SequenceIndex = 0;
                        if (Groups(i).Repeat > 0) {
                            Groups(i).Repeat--;
                            if (Groups(i).Repeat == 0)
                                Groups(i).Repeat = -1;
                        }
                    }
                }
            } else {
                for (INT j = 0; j < Groups(i).EventGroup.Num(); j++) {
                    if (AnswersTo(Groups(i).EventGroup(j), bTrigger)) {
                        if (Groups(i).EventGroup(j).Delay == 0.0f) {
                            SendEvent(Groups(i).EventGroup(j), Other, EventInstigator);
                        } else {
                            EventQueue.Insert(0, 1);
                            EventQueue(0).Event = Groups(i).EventGroup(j);
                            EventQueue(0).Other = Other;
                            EventQueue(0).EventInstigator = EventInstigator;
                            EventQueue(0).Time = EventQueue(0).Event.Delay + XLevel->TimeSeconds;
                        }
                    }
                }
                if (Groups(i).Repeat > 0) {
                    Groups(i).Repeat--;
                    if (Groups(i).Repeat == 0)
                        Groups(i).Repeat = -1;
                }
            }
        }
    }
}

// ASMagicEvent::SendEvent: an event of the last two types changes sides each time it is sent.
void ASMagicEvent::SendEvent(FSuperEvent &Item, AActor *Other, APawn *EventInstigator)
{
    if (Item.Type == EVT_Trigger) {
        eventTriggerEvent(Item.Event, Other, EventInstigator);
    } else if (Item.Type == EVT_Untrigger) {
        eventUntriggerEvent(Item.Event, Other, EventInstigator);
    } else if (Item.Type == EVT_TriggerUntrigger) {
        eventTriggerEvent(Item.Event, Other, EventInstigator);
        Item.Type = EVT_UntriggerTrigger;
    } else if (Item.Type == EVT_UntriggerTrigger) {
        eventUntriggerEvent(Item.Event, Other, EventInstigator);
        Item.Type = EVT_TriggerUntrigger;
    }
}

// ASMagicEvent::UpdateTimer: advances the actor's timer; each time it fires the queue is checked.
void ASMagicEvent::UpdateTimer(FLOAT DeltaTime)
{
    if (TimerRate > 0.0f && (TimerCounter += DeltaTime) >= TimerRate) {
        if (TimerRate > 0.0f) {
            INT Count = (INT)(TimerCounter / TimerRate);
            TimerCounter -= Count * TimerRate;
            if (Count && !bTimerLoop)
                TimerRate = 0.0f;
        }
        UpdateEventQueue();
    }
}

// ASMagicEvent::Tick: only the timer of the actor runs.
UBOOL ASMagicEvent::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    if (bStasis && (Physics == PHYS_None || Physics == PHYS_Rotating)
        && XLevel->TimeSeconds - LastRenderTime > 5.0 && Level->NetMode == NM_Standalone) {
        bTicked = XLevel->Ticked;
        return 1;
    }
    if (!VirtualSlot52())
        return 0;
    bTicked = XLevel->Ticked;
    if (TickType != LEVELTICK_ViewportsOnly || VirtualSlot56())
        UpdateTimer(DeltaTime);
    return 1;
}

// ASMagicEvent::UpdateEventQueue: sends the queued events whose time has come. Name invented.
void ASMagicEvent::UpdateEventQueue()
{
    for (INT i = 0; i < EventQueue.Num();) {
        TArray<FWaitingEvent> &Queue = EventQueue;
        if (XLevel->TimeSeconds >= Queue(i).Time) {
            SendEvent(Queue(i).Event, Queue(i).Other, Queue(i).EventInstigator);
            EventQueue.Remove(i);
        } else {
            i++;
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_MagicEvent(Native *Table)
{
    Table[0] = (Native)&ASMagicEvent::execNativeTrigger;
}

// UntriggerEvent
__declspec(noinline) void AActor::eventUntriggerEvent(FName EventName, AActor *Other,
                                                      APawn *EventInstigator)
{
    AActor_eventTriggerEvent_Parms Parms;
    Parms.EventName = EventName;
    Parms.Other = Other;
    Parms.EventInstigator = EventInstigator;
    ProcessEvent(FindFunctionChecked(NAME_UntriggerEvent, 0), &Parms, 0);
}
