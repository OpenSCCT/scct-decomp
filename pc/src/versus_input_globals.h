// versus_input_globals.h -- the mouse and the focus of the game window
#ifndef VERSUS_INPUT_GLOBALS_H
#define VERSUS_INPUT_GLOBALS_H

#include "unreal_types.h"

class UViewport;

extern UBOOL GMouseReleased;
extern DOUBLE LastMouseReleaseTime;
extern DWORD GFocusTime;    // when the window last got the input focus, until a key
extern unsigned int WindowMessageMouseWheel;
extern UBOOL unk_10c96908;    // cleared with GIsRunning; not identified
extern UViewport *GViewport;
extern void *WindowDefaultFont;

struct FGuid;
class FInputDataFormat;
extern const FGuid GUID_SysMouse;
extern const FGuid IID_IDirectInput8W;
extern const FInputDataFormat c_dfDIMouse;
extern const FInputDataFormat c_dfDIJoystick2;
extern const TCHAR WindowClassFormat[];    // "%sUnreal%s"
extern UBOOL UInput_KeyMapsBuilt;

#endif
