// global_temp_objects.cpp -- UGlobalTempObjects: the pool of short-lived script objects

#include "../build.h"
#include "owning_arrays.h"
#include "global_temp_objects.h"
#include "memory_operators.h"
#include "../object/object_destroy.h"

UGlobalTempObjects::~UGlobalTempObjects()
{
    ConditionalDestroy();
}
