// list_tick.cpp -- advances the parts of the Magma list

#include "heap.h"
#include "contents.h"

// MgmList::Tick
void MgmList::Tick(FLOAT Seconds, FLOAT DeltaSeconds)
{
    if (Up.Area)
        Up.Timing->Advance(&UpTime, &bUpPlaying, Up.Area, DeltaSeconds);
    MgmArea *Area = Item.Area;
    if (Area) {
        for (DWORD i = 0; i < Lines.size(); i++) {
            MgmTiming *Timing = Item.Timing;
            Timing->Advance(&Lines[i].Time, &Lines[i].bPlaying, Area, DeltaSeconds);
        }
    }
    if (Down.Area)
        Down.Timing->Advance(&DownTime, &bDownPlaying, Down.Area, DeltaSeconds);
}
