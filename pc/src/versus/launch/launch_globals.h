// launch_globals.h -- the devices that the program starts with (Versus)
#ifndef VERSUS_LAUNCH_LAUNCH_GLOBALS_H
#define VERSUS_LAUNCH_LAUNCH_GLOBALS_H

#include "../../unreal_types.h"

class FMalloc;
class FOutputDeviceFile;
class FOutputDevice;
class FFileManager;

extern FMalloc Malloc;
extern FOutputDeviceFile GLogFile;
extern FOutputDevice Error;
extern FOutputDevice Warn;
extern FFileManager FileManager;
extern BYTE *unk_10c9775c;

#endif
