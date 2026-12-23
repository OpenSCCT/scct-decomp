// output_device_file_flush.cpp -- flushing the log file
#include "../build.h"
#include "../../unreal_types.h"

#include "output_device_file.h"

// FOutputDeviceFile::Flush
void FOutputDeviceFile::Flush()
{
    if (LogAr)
        LogAr->Flush();
}
