// player_camera_speed_event.cpp -- AEPlayerController::eventReduceCameraSpeed
// The name is that of the script's event. The body stands in the header of the class.

#include "echelon_player_controller.h"

// AEPlayerController::eventReduceCameraSpeed (0x307970) -- asks the script how fast the camera may turn. The name is that
// of the script's event. This pointer, whose name is invented, makes the compiler put the function out.
void (AEPlayerController::*GReduceCameraSpeed)(FLOAT &Speed) = &AEPlayerController::eventReduceCameraSpeed;
