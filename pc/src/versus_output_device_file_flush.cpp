// versus_output_device_file_flush.cpp -- flushing the log file
#include "versus_build.h"
#include "unreal_types.h"

#include "versus_core_output_device_file.h"

// FOutputDeviceFile::Flush
void FOutputDeviceFile::Flush()
{
    if (LogAr)
        LogAr->Flush();
}
