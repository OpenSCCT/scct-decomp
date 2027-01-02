// log_file_object.cpp -- the global output device that writes the log file, and its clean-up at the exit
//
// The object has a data section of its own, as the byte gate needs it. Its constructor and destructor are in line here.
#include "app_time.h"
#include "output_device_file.h"

// FOutputDeviceFile::FOutputDeviceFile: the file is opened with the first line
inline FOutputDeviceFile::FOutputDeviceFile()
    : LogAr(0), Opened(0), Dead(0)
{
    Filename[0] = 0;
}

// FOutputDeviceFile::~FOutputDeviceFile: writes the last line and closes the file
inline FOutputDeviceFile::~FOutputDeviceFile()
{
    if (LogAr) {
        Logf(NAME_Log, L"Log file closed, %s", appTimestamp());
        delete LogAr;
        LogAr = 0;
    }
}

#pragma data_seg(".data$entry1")
static FOutputDeviceFile s_logFile;             // 0x111b0608
#pragma data_seg()
