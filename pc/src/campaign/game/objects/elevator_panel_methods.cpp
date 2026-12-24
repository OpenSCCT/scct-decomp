// elevator_panel_methods.cpp -- AEElevatorPanel: sends the elevator
#include "../../script/script_frame.h"
#include "../../actor/movers.h"
#include "elevator_button.h"
#include "elevator_panel.h"

// AEElevatorPanel::execRequestElevator: script native. Somebody pushed the button on a floor:
// sends the elevator there.
void AEElevatorPanel::execRequestElevator(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(AEElevatorButton, Button);
    P_FINISH;
    if (HasPower()) {
        for (INT i = 0; i < Floors.Num(); i++) {
            if (Floors(i).FloorButton && Floors(i).FloorButton == Button) {
                SendElevator(i, 0, 1);
                return;
            }
        }
    }
}
