// globals.cpp -- the three window lists of the Window package, constructed at startup
#include "../static_mesh/static_mesh_arrays.h"

class WWindow;
class WProperties;

TArray<WWindow *> GWindows;
TArray<WWindow *> GWindowsToDelete;
TArray<WProperties *> PropertyWindows;  // name invented
