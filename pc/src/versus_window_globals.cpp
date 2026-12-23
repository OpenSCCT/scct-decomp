// versus_window_globals.cpp -- the three window lists of the Window package, constructed at startup
//
// The C runtime reaches the initializer of each list through its table at RVA 0x334024.
#include "versus_static_mesh_arrays.h"

class WWindow;
class WProperties;

TArray<WWindow *> GWindows;             // RVA 0x39776c
TArray<WWindow *> GWindowsToDelete;     // RVA 0x397778
TArray<WProperties *> PropertyWindows;  // RVA 0x397784, name invented
