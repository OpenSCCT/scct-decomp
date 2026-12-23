// output_device_file_cleanup.cpp -- the global log file device and its destruction at exit
#include "../build.h"

#include "output_device_file.h"

// The compiler generates the function that destroys the device at exit. The name is invented.
FOutputDeviceFile GLogFile;
